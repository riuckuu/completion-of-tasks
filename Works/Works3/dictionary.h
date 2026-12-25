#pragma once
#include <stddef.h>

struct Word
{
    char* text;
    size_t count;
};

struct Dictionary
{
    struct Word* words;
    size_t size;
    size_t capacity;
    size_t totalWords;
    size_t totalChars;
};

void initDictionary(struct Dictionary* dict);
void freeDictionary(struct Dictionary* dict);
int addWord(struct Dictionary* dict, const char* text);
const struct Word* findWord(const struct Dictionary* dict, const char* text);
void sortByAlphabet(struct Dictionary* dict);
void sortByFrequency(struct Dictionary* dict);
