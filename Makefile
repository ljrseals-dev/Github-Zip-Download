# github-zip Makefile
# Simple, portable build

CXX      ?= g++
CXXFLAGS ?= -std=c++17 -Wall -Wextra -O2
TARGET   = github-zip
SRC      = github-zip.cpp

.PHONY: all clean install test

all: $(TARGET)

$(TARGET): $(SRC)
	$(CXX) $(CXXFLAGS) -o $@ $<

clean:
	rm -f $(TARGET)

install: $(TARGET)
	install -m 755 $(TARGET) /usr/local/bin/

# Quick smoke test (downloads a tiny public repo)
test: $(TARGET)
	./$(TARGET) octocat/Hello-World master
	@echo "Test ZIP created:"
	@ls -lh Hello-World-master.zip
	@rm -f Hello-World-master.zip
