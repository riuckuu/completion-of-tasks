#define _CRT_SECURE_NO_WARNINGS
#include <stdlib.h>
#include <string.h>
#include "dictionary.h"

void initDictionary(struct Dictionary* dict)
{
    dict->words = NULL;
    dict->size = 0;
    dict->capacity = 0;
    dict->totalWords = 0;
    dict->totalChars = 0;
}

void freeDictionary(struct Dictionary* dict)
{
    for (size_t i = 0; i < dict->size; i++)
        free((dict->words + i)->text);
    free(dict->words);
    initDictionary(dict);
}

const struct Word* findWord(const struct Dictionary* dict, const char* text)
{
    for (size_t i = 0; i < dict->size; i++)
    {
        if (strcmp((dict->words + i)->text, text) == 0)
            return dict->words + i;
    }
    return NULL;
}

int addWord(struct Dictionary* dict, const char* text)
{
    for (size_t i = 0; i < dict->size; i++)
    {
        if (strcmp((dict->words + i)->text, text) == 0)
        {
            (dict->words + i)->count++;
            dict->totalWords++;
            return 1;
        }
    }

    if (dict->size == dict->capacity)
    {
        size_t newCapacity = dict->capacity == 0 ? 8 : dict->capacity * 2;
        struct Word* temp = (struct Word*)realloc(dict->words, newCapacity * sizeof(struct Word));
        if (temp == NULL)
            return 0;
        dict->words = temp;
        dict->capacity = newCapacity;
    }

    char* copy = (char*)malloc(strlen(text) + 1);
    if (copy == NULL)
        return 0;
    strcpy(copy, text);

    (dict->words + dict->size)->text = copy;
    (dict->words + dict->size)->count = 1;
    dict->size++;
    dict->totalWords++;
    return 1;
}

static int compareAlphabet(const void* a, const void* b)
{
    const struct Word* first = (const struct Word*)a;
    const struct Word* second = (const struct Word*)b;
    return strcmp(first->text, second->text);
}

static int compareFrequency(const void* a, const void* b)
{
    const struct Word* first = (const struct Word*)a;
    const struct Word* second = (const struct Word*)b;
    if (first->count != second->count)
        return first->count > second->count ? -1 : 1;
    return strcmp(first->text, second->text);
}

void sortByAlphabet(struct Dictionary* dict)
{
    if (dict->size > 1)
        qsort(dict->words, dict->size, sizeof(struct Word), compareAlphabet);
}

void sortByFrequency(struct Dictionary* dict)
{
    if (dict->size > 1)
        qsort(dict->words, dict->size, sizeof(struct Word), compareFrequency);
}
