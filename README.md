# github-zip

Minimal C++ command-line tool that downloads any **public** GitHub repository as a ZIP archive.

## Features

- Single source file, easy to build
- Uses system `curl` (no libcurl development headers required)
- Supports branches and tags
- Automatic fallback between branch / tag / legacy archive URLs
- Clean progress output and error messages
- Safe filename sanitization

## Requirements

- A C++17 compiler (`g++` or `clang++`)
- `curl` available in `PATH`

## Build

```bash
make
```

Or manually:

```bash
g++ -std=c++17 -Wall -Wextra -O2 -o github-zip github-zip.cpp
```

## Usage

```bash
./github-zip <owner/repo> [branch|tag]
```

### Examples

```bash
# Download default branch (tries "main")
./github-zip torvalds/linux

# Specific branch
./github-zip microsoft/vscode main

# Specific tag
./github-zip facebook/react v18.2.0

# Help
./github-zip --help
```

The resulting file is written to the current directory as:

```
<repo>-<ref>.zip
```

## License

MIT
