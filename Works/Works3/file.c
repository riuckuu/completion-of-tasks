#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>
#include "file.h"

int isLatinLetter(int symbol)
{
    return (symbol >= 'a' && symbol <= 'z') || (symbol >= 'A' && symbol <= 'Z');
}

void toLowerWord(char* text)
{
    for (; *text != '\0'; text++)
    {
        if (*text >= 'A' && *text <= 'Z')
            *text = (char)(*text - 'A' + 'a');
    }
}

enum LoadResult loadText(const char* path, struct Dictionary* dict)
{
    FILE* file = fopen(path, "r");
    if (file == NULL)
        return LOAD_NO_FILE;

    char* buffer = NULL;
    size_t length = 0;
    size_t capacity = 0;
    enum LoadResult result = LOAD_OK;
    int symbol;

    do
    {
        symbol = fgetc(file);
        /* '\r' не считаем, чтобы перевод строки Windows был одним символом */
        if (symbol == '\r')
            continue;
        if (symbol != EOF)
            dict->totalChars++;

        if (isLatinLetter(symbol))
        {
            if (length + 1 >= capacity)
            {
                size_t newCapacity = capacity == 0 ? 16 : capacity * 2;
                char* temp = (char*)realloc(buffer, newCapacity);
                if (temp == NULL)
                {
                    result = LOAD_NO_MEMORY;
                    break;
                }
                buffer = temp;
                capacity = newCapacity;
            }
            buffer[length++] = (char)symbol;
        }
        else if (length > 0)
        {
            buffer[length] = '\0';
            toLowerWord(buffer);
            if (!addWord(dict, buffer))
            {
                result = LOAD_NO_MEMORY;
                break;
            }
            length = 0;
        }
    } while (symbol != EOF);

    if (result == LOAD_OK && ferror(file))
        result = LOAD_READ_ERROR;

    free(buffer);
    fclose(file);
    return result;
}

int saveStatistics(const char* path, const struct Dictionary* dict)
{
    FILE* file = fopen(path, "w");
    if (file == NULL)
        return 0;

    fprintf(file, "Символов: %lu\n", (unsigned long)dict->totalChars);
    fprintf(file, "Слов: %lu\n", (unsigned long)dict->totalWords);
    fprintf(file, "Уникальных слов: %lu\n\n", (unsigned long)dict->size);
    for (size_t i = 0; i < dict->size; i++)
        fprintf(file, "%s : %lu\n", (dict->words + i)->text, (unsigned long)(dict->words + i)->count);

    int ok = !ferror(file);
    if (fclose(file) != 0)
        ok = 0;
    return ok;
}
