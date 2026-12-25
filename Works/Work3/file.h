#pragma once
#include "dictionary.h"

enum LoadResult
{
    LOAD_OK,
    LOAD_NO_FILE,
    LOAD_NO_MEMORY,
    LOAD_READ_ERROR
};

void toLowerWord(char* text);
int isLatinLetter(int symbol);
enum LoadResult loadText(const char* path, struct Dictionary* dict);
int saveStatistics(const char* path, const struct Dictionary* dict);
