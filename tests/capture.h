// Captures what a function prints with printf, for checking it in a test.
// It points stdout's file descriptor at a temporary file and back: dup and
// dup2 on Linux and macOS, their underscored names on Windows.
#pragma once
#include <cstdio>
#include <string>
#ifdef _WIN32
#include <io.h>
#else
#include <unistd.h>
#endif

namespace capture_detail {
#ifdef _WIN32
inline int fileNumber(std::FILE* file) { return _fileno(file); }
inline int duplicate(int fd) { return _dup(fd); }
inline int duplicateTo(int fd, int target) { return _dup2(fd, target); }
inline int closeFile(int fd) { return _close(fd); }
#else
inline int fileNumber(std::FILE* file) { return fileno(file); }
inline int duplicate(int fd) { return dup(fd); }
inline int duplicateTo(int fd, int target) { return dup2(fd, target); }
inline int closeFile(int fd) { return close(fd); }
#endif
} // namespace capture_detail

template <typename F>
std::string capturePrintf(F f) {
	using namespace capture_detail;
	std::fflush(stdout);
	std::FILE* file = std::tmpfile();
	int saved = duplicate(fileNumber(stdout));
	duplicateTo(fileNumber(file), fileNumber(stdout));
	f();
	std::fflush(stdout);
	duplicateTo(saved, fileNumber(stdout));
	closeFile(saved);
	std::string text;
	std::rewind(file);
	int c;
	while ((c = std::fgetc(file)) != EOF)
		text += (char)c;
	std::fclose(file);
	return text;
}
