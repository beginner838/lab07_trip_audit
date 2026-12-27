#include <windows.h>
#include <stdio.h>
#include <string.h>
#include "text_processing.h"

int main(void) {
    SetConsoleCP(65001);
    SetConsoleOutputCP(65001);

    char input[MAX_STR];
    char tokens[MAX_STR];
    char unique[MAX_STR];
    size_t numbers[MAX_TOKENS] = {0};
    int status = 0;

    puts("Введите строку с хэштегами:");
    if (getstr(input, sizeof(input)) != 0) {
        status = 1;
    } else if (findTokens(input, tokens, sizeof(tokens)) != 0) {
        puts("Ошибка: недостаточно места в буфере для сохранения хэштегов.");
        status = 1;
    } else if (tokens[0] == '\0') {
        puts("Валидные хэштеги не найдены.");
    } else if (findUnique(tokens, unique, sizeof(unique)) != 0) {
        puts("Ошибка: недостаточно места в буфере для уникальных хэштегов.");
        status = 1;
    } else {
        size_t uniqueCount = countUnique(tokens, unique, numbers);
        size_t mostFreqIdx = findMostFrequent(numbers, uniqueCount);

        puts("\nУникальные хэштеги и их количество:");
        char *tag = strtok(unique, " ");
        const char *mostFreqTag = NULL;
        size_t idx = 0;

        while (tag != NULL && idx < uniqueCount) {
            printf("%s — %zu\n", tag, numbers[idx]);
            if (idx == mostFreqIdx) {
                mostFreqTag = tag;
            }
            tag = strtok(NULL, " ");
            idx++;
        }

        puts("");
        if (mostFreqTag != NULL) {
            printf("Самый частый хэштег: %s (встретился %zu раз)\n",
                   mostFreqTag, numbers[mostFreqIdx]);
        } else {
            puts("Единственный самый частый хэштег не определён (несколько лидеров).");
        }
    }

    return status;
}
