/*
 * github-zip - Download a public GitHub repository as a ZIP archive
 *
 * Usage:
 *   github-zip <owner/repo> [branch|tag]
 *   github-zip --help
 *
 * Examples:
 *   github-zip torvalds/linux
 *   github-zip microsoft/vscode main
 *   github-zip facebook/react v18.2.0
 *
 * Requires: curl (and optionally zip for packaging, but not needed for download)
 * License: MIT
 */

#include <cstdlib>
#include <cstring>
#include <iostream>
#include <string>
#include <vector>
#include <sys/stat.h>
#include <unistd.h>

namespace {

void print_usage(const char* prog) {
    std::cout
        << "github-zip - Download a public GitHub repository as ZIP\n\n"
        << "Usage:\n"
        << "  " << prog << " <owner/repo> [branch|tag]\n"
        << "  " << prog << " --help\n\n"
        << "Arguments:\n"
        << "  owner/repo    Repository in the form owner/name (required)\n"
        << "  branch|tag    Branch name or tag (default: main)\n\n"
        << "Examples:\n"
        << "  " << prog << " torvalds/linux\n"
        << "  " << prog << " microsoft/vscode main\n"
        << "  " << prog << " facebook/react v18.2.0\n\n"
        << "The ZIP is saved in the current directory as:\n"
        << "  <repo>-<branch>.zip\n";
}

bool file_exists(const std::string& path) {
    struct stat st;
    return stat(path.c_str(), &st) == 0;
}

int run_command(const std::string& cmd) {
    std::cout << "→ " << cmd << std::endl;
    int rc = std::system(cmd.c_str());
    if (rc == -1) {
        std::cerr << "Error: failed to execute command\n";
        return 1;
    }
    // system() returns wait status; extract exit code
    if (WIFEXITED(rc)) {
        return WEXITSTATUS(rc);
    }
    return 1;
}

std::string sanitize_filename(const std::string& s) {
    std::string out;
    out.reserve(s.size());
    for (char c : s) {
        if (c == '/' || c == '\\' || c == ':' || c == '*' || c == '?' ||
            c == '"' || c == '<' || c == '>' || c == '|') {
            out.push_back('_');
        } else {
            out.push_back(c);
        }
    }
    return out;
}

} // namespace

int main(int argc, char* argv[]) {
    if (argc < 2 || std::strcmp(argv[1], "--help") == 0 ||
        std::strcmp(argv[1], "-h") == 0) {
        print_usage(argv[0]);
        return argc < 2 ? 1 : 0;
    }

    std::string repo = argv[1];
    std::string ref  = (argc >= 3) ? argv[2] : "main";

    // Basic validation
    if (repo.find('/') == std::string::npos) {
        std::cerr << "Error: repository must be in the form owner/repo\n";
        print_usage(argv[0]);
        return 1;
    }

    // Extract repo name for the output filename
    std::string repo_name = repo.substr(repo.find('/') + 1);
    std::string out_name  = sanitize_filename(repo_name + "-" + ref) + ".zip";

    // Prefer the modern archive URL (works for both branches and tags)
    // Fallback form is also accepted by GitHub
    std::string url = "https://github.com/" + repo + "/archive/refs/heads/" + ref + ".zip";

    // For tags the heads/ path fails; try tags/ automatically on failure
    // We try heads first, then tags if needed.

    std::cout << "Downloading " << repo << " @ " << ref << " ...\n";

    // First attempt: treat as branch
    std::string cmd = "curl -fL --progress-bar -o \"" + out_name + "\" \"" + url + "\"";
    int rc = run_command(cmd);

    if (rc != 0) {
        // Retry treating the ref as a tag
        std::cout << "Branch not found, trying as tag...\n";
        url = "https://github.com/" + repo + "/archive/refs/tags/" + ref + ".zip";
        cmd = "curl -fL --progress-bar -o \"" + out_name + "\" \"" + url + "\"";
        rc = run_command(cmd);
    }

    if (rc != 0) {
        // Final fallback: the older /archive/REF.zip form
        std::cout << "Trying legacy archive URL...\n";
        url = "https://github.com/" + repo + "/archive/" + ref + ".zip";
        cmd = "curl -fL --progress-bar -o \"" + out_name + "\" \"" + url + "\"";
        rc = run_command(cmd);
    }

    if (rc != 0) {
        std::cerr << "\nFailed to download. Possible reasons:\n"
                  << "  - Repository does not exist or is private\n"
                  << "  - Branch/tag \"" << ref << "\" does not exist\n"
                  << "  - Network / curl error\n";
        // Clean up partial file if any
        if (file_exists(out_name)) {
            std::remove(out_name.c_str());
        }
        return 1;
    }

    if (!file_exists(out_name)) {
        std::cerr << "Error: download appeared to succeed but file is missing\n";
        return 1;
    }

    // Show result
    struct stat st;
    if (stat(out_name.c_str(), &st) == 0) {
        double mb = static_cast<double>(st.st_size) / (1024.0 * 1024.0);
        std::cout << "\n✓ Saved: " << out_name
                  << " (" << std::fixed << mb << " MB)\n";
    } else {
        std::cout << "\n✓ Saved: " << out_name << "\n";
    }

    return 0;
}
