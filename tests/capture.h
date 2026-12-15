// Captures what a function prints with printf, for checking it in a test (POSIX).
#pragma once
#include <cstdio>
#include <string>
#include <unistd.h>

template <typename F>
std::string capturePrintf(F f) {
	std::fflush(stdout);
	std::FILE* file = std::tmpfile();
	int saved = dup(fileno(stdout));
	dup2(fileno(file), fileno(stdout));
	f();
	std::fflush(stdout);
	dup2(saved, fileno(stdout));
	close(saved);
	std::string text;
	std::rewind(file);
	int c;
	while ((c = std::fgetc(file)) != EOF)
		text += (char)c;
	std::fclose(file);
	return text;
}
