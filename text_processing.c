#include <ctype.h>
#include <stdio.h>
#include <string.h>
#include "text_processing.h"

int isTagChar(unsigned char ch) {
    return isalnum(ch) || ch == '_';
}

int getstr(char str[], size_t max_len) {
    int ok = 0;
    char *ptr = NULL;

    if (str == NULL || max_len == 0) {
        ok = -1;
    }
    if (ok == 0 && fgets(str, (int)max_len, stdin) == NULL) {
        str[0] = '\0';
        ok = -1;
    }
    if (ok == 0) {
        ptr = strchr(str, '\n');
        if (ptr != NULL) {
            *ptr = '\0';
        } else if (!feof(stdin)) {
            int nextCh = getchar();
            if (nextCh != '\n' && nextCh != EOF) {
                int ch;
                while ((ch = getchar()) != '\n' && ch != EOF) {
                }
                puts("Ошибка ввода: строка слишком длинная");
                ok = -1;
            }
        }
    }
    return ok;
}

int findTokens(const char str1[], char out[], size_t max_out_len) {
    int status = 0;

    if (str1 == NULL || out == NULL || max_out_len == 0) {
        if (out != NULL && max_out_len > 0) {
            out[0] = '\0';
        }
        status = -1;
    } else {
        size_t count = 0;
        size_t i = 0;
        size_t pos = 0;

        while (str1[i] != '\0' && status == 0) {
            int validStart = (i == 0 || !isTagChar((unsigned char)str1[i - 1]));

            if (str1[i] == '#' && validStart && isTagChar((unsigned char)str1[i + 1])) {
                size_t len = 0;
                size_t tagStart = i;
                i++;

                while (isTagChar((unsigned char)str1[i])) {
                    len++;
                    i++;
                }

                if (len <= MAX_TOKEN_LEN) {
                    if (count >= MAX_TOKENS || pos + len + 2 >= max_out_len) {
                        status = -1;
                    } else {
                        for (size_t k = 0; k <= len; k++) {
                            out[pos++] = str1[tagStart + k];
                        }
                        out[pos++] = ' ';
                        count++;
                    }
                }
            } else {
                i++;
            }
        }

        if (status == 0) {
            out[pos] = '\0';
        } else {
            out[0] = '\0';
        }
    }

    return status;
}

int findUnique(const char tokens[], char unique[], size_t max_out_len) {
    int status = 0;

    if (tokens == NULL || unique == NULL || max_out_len == 0) {
        if (unique != NULL && max_out_len > 0) {
            unique[0] = '\0';
        }
        status = -1;
    } else {
        size_t i = 0;
        size_t pos = 0;
        char origBuf[MAX_TOKEN_LEN + 2];
        char searchBuf[MAX_TOKEN_LEN + 4];
        char lowerList[MAX_STR + 2];

        lowerList[0] = ' ';
        lowerList[1] = '\0';
        size_t lowerPos = 1;

        while (tokens[i] != '\0' && status == 0) {
            if (tokens[i] == '#') {
                size_t j = 0;
                origBuf[j] = '#';
                searchBuf[0] = ' ';
                searchBuf[1] = '#';
                j++;
                i++;

                while (isTagChar((unsigned char)tokens[i]) && j < MAX_TOKEN_LEN + 1) {
                    origBuf[j] = tokens[i];
                    searchBuf[j + 1] = (char)tolower((unsigned char)tokens[i]);
                    j++;
                    i++;
                }

                origBuf[j] = ' ';
                origBuf[j + 1] = '\0';

                searchBuf[j + 1] = ' ';
                searchBuf[j + 2] = '\0';

                if (strstr(lowerList, searchBuf) == NULL) {
                    if (pos + j + 1 >= max_out_len || lowerPos + j + 1 >= sizeof(lowerList)) {
                        status = -1;
                    } else {
                        for (size_t k = 0; k <= j; k++) {
                            unique[pos++] = origBuf[k];
                            lowerList[lowerPos++] = searchBuf[k + 1];
                        }
                        lowerList[lowerPos] = '\0';
                    }
                }
            } else {
                i++;
            }
        }

        if (status == 0) {
            unique[pos] = '\0';
        } else {
            unique[0] = '\0';
        }
    }

    return status;
}

int equalsIgnoreCase(const char *a, const char *b, size_t len) {
    int equal = 1;
    for (size_t i = 0; i < len && equal; i++) {
        if (tolower((unsigned char)a[i]) != tolower((unsigned char)b[i])) {
            equal = 0;
        }
    }
    return equal;
}

size_t countUnique(const char tokens[], const char unique[], size_t numbers[]) {
    char uniqueCopy[MAX_STR];
    strncpy(uniqueCopy, unique, MAX_STR - 1);
    uniqueCopy[MAX_STR - 1] = '\0';

    size_t pos = 0;
    char *buf = strtok(uniqueCopy, " ");

    while (buf != NULL) {
        size_t count = 0;
        size_t len = strlen(buf);
        const char *p = tokens;

        while (*p != '\0') {
            if (equalsIgnoreCase(p, buf, len) && p[len] == ' ') {
                count++;
                p += len + 1;
            } else {
                while (*p != '\0' && *p != ' ') {
                    p++;
                }
                if (*p == ' ') {
                    p++;
                }
            }
        }

        numbers[pos++] = count;
        buf = strtok(NULL, " ");
    }

    return pos;
}

size_t findMostFrequent(const size_t numbers[], size_t pos) {
    size_t max = 0;
    size_t maxPos = (size_t)-1;
    int ok = 0;

    for (size_t i = 0; i < pos; i++) {
        if (numbers[i] > max) {
            max = numbers[i];
            maxPos = i;
            ok = 1;
        } else if (numbers[i] == max) {
            ok = 0;
        }
    }

    if (!ok) {
        maxPos = (size_t)-1;
    }

    return maxPos;
}
