#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "dictionary.h"
#include "file.h"

#define MAX_LEN_LINE 512

static int readLine(char* line, int size)
{
    if (fgets(line, size, stdin) == NULL)
        return 0;
    char* end = strchr(line, '\n');
    if (end != NULL)
        *end = '\0';
    else
    {
        int symbol;
        while ((symbol = getchar()) != '\n' && symbol != EOF)
            ;
    }
    return 1;
}

/* убирает кавычки, если путь скопирован из проводника Windows */
static void removeQuotes(char* path)
{
    size_t length = strlen(path);
    if (length >= 2 && path[0] == '"' && path[length - 1] == '"')
    {
        memmove(path, path + 1, length - 2);
        path[length - 2] = '\0';
    }
}

static void printWord(const struct Word* word)
{
    printf("%-20s %lu\n", word->text, (unsigned long)word->count);
}

static void loadFile(struct Dictionary* dict, char* loadedPath, int* loaded)
{
    char path[MAX_LEN_LINE];
    printf("Введи путь к файлу .txt\n");
    if (!readLine(path, MAX_LEN_LINE))
        return;
    removeQuotes(path);

    struct Dictionary newDict;
    initDictionary(&newDict);
    enum LoadResult result = loadText(path, &newDict);
    if (result != LOAD_OK)
    {
        if (result == LOAD_NO_FILE)
            printf("Не удалось открыть файл\n");
        else if (result == LOAD_NO_MEMORY)
            printf("Ошибка при выделении памяти\n");
        else
            printf("Ошибка при чтении файла\n");
        freeDictionary(&newDict);
        return;
    }

    freeDictionary(dict);
    *dict = newDict;
    strcpy(loadedPath, path);
    *loaded = 1;
    if (dict->totalChars == 0)
        printf("Файл пустой\n");
    else
        printf("Файл загружен\n");
}

static void printStatistics(const struct Dictionary* dict)
{
    printf("Символов: %lu\n", (unsigned long)dict->totalChars);
    printf("Слов: %lu\n", (unsigned long)dict->totalWords);
    printf("Уникальных слов: %lu\n", (unsigned long)dict->size);
}

static void printTable(const struct Dictionary* dict)
{
    if (dict->size == 0)
    {
        printf("Словарь пустой\n");
        return;
    }
    printf("Слово                Количество\n");
    for (size_t i = 0; i < dict->size; i++)
        printWord(dict->words + i);
}

static void searchWord(const struct Dictionary* dict)
{
    char text[MAX_LEN_LINE];
    printf("Введи слово\n");
    if (!readLine(text, MAX_LEN_LINE))
        return;

    int valid = text[0] != '\0';
    for (const char* symbol = text; *symbol != '\0'; symbol++)
    {
        if (!isLatinLetter(*symbol))
            valid = 0;
    }
    if (!valid)
    {
        printf("Слово должно состоять только из латинских букв\n");
        return;
    }

    toLowerWord(text);
    const struct Word* word = findWord(dict, text);
    printf("Вхождений: %lu\n", word == NULL ? 0UL : (unsigned long)word->count);
}

static void printRepeated(const struct Dictionary* dict)
{
    int found = 0;
    for (size_t i = 0; i < dict->size; i++)
    {
        if ((dict->words + i)->count > 1)
        {
            printWord(dict->words + i);
            found = 1;
        }
    }
    if (!found)
        printf("Повторяющихся слов нет\n");
}

/* сортируется копия, чтобы порядок в основном словаре не менялся */
static void printTop(const struct Dictionary* dict)
{
    if (dict->size == 0)
    {
        printf("Словарь пустой\n");
        return;
    }
    struct Dictionary copy = *dict;
    copy.words = (struct Word*)malloc(dict->size * sizeof(struct Word));
    if (copy.words == NULL)
    {
        printf("Ошибка при выделении памяти\n");
        return;
    }
    memcpy(copy.words, dict->words, dict->size * sizeof(struct Word));
    sortByFrequency(&copy);
    for (size_t i = 0; i < copy.size && i < 5; i++)
        printWord(copy.words + i);
    free(copy.words);
}

static void saveFile(const struct Dictionary* dict, const char* loadedPath)
{
    char path[MAX_LEN_LINE];
    printf("Введи имя файла для сохранения\n");
    if (!readLine(path, MAX_LEN_LINE))
        return;
    removeQuotes(path);
    if (strcmp(path, loadedPath) == 0)
    {
        printf("Нельзя перезаписать исходный файл\n");
        return;
    }
    if (saveStatistics(path, dict))
        printf("Статистика сохранена\n");
    else
        printf("Не удалось сохранить файл\n");
}

static void printMenu(void)
{
    printf("\n1 - загрузить файл\n");
    printf("2 - статистика\n");
    printf("3 - таблица слов\n");
    printf("4 - найти слово\n");
    printf("5 - повторяющиеся слова\n");
    printf("6 - сортировать по алфавиту\n");
    printf("7 - сортировать по частоте\n");
    printf("8 - 5 самых частых слов\n");
    printf("9 - сохранить в файл\n");
    printf("0 - выход\n");
}

int main(void)
{
    struct Dictionary dict;
    initDictionary(&dict);
    char loadedPath[MAX_LEN_LINE] = "";
    char choice[MAX_LEN_LINE];
    int loaded = 0;

    while (1)
    {
        printMenu();
        if (!readLine(choice, MAX_LEN_LINE) || strcmp(choice, "0") == 0)
            break;

        if (strlen(choice) != 1 || choice[0] < '1' || choice[0] > '9')
            printf("Нет такой команды\n");
        else if (choice[0] == '1')
            loadFile(&dict, loadedPath, &loaded);
        else if (!loaded)
            printf("Сначала загрузи файл\n");
        else
        {
            switch (choice[0])
            {
            case '2': printStatistics(&dict); break;
            case '3': printTable(&dict); break;
            case '4': searchWord(&dict); break;
            case '5': printRepeated(&dict); break;
            case '6': sortByAlphabet(&dict); printTable(&dict); break;
            case '7': sortByFrequency(&dict); printTable(&dict); break;
            case '8': printTop(&dict); break;
            case '9': saveFile(&dict, loadedPath); break;
            }
        }
    }

    freeDictionary(&dict);
    return 0;
}
