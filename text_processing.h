#ifndef TEXT_PROCESSING_H
#define TEXT_PROCESSING_H

#define MAX_STR 1023
#define MAX_TOKENS 100
#define MAX_TOKEN_LEN 31

int isTagChar(unsigned char ch);
int getstr(char str[], size_t max_len);
int findTokens(const char str1[], char out[], size_t max_out_len);
int findUnique(const char tokens[], char unique[], size_t max_out_len);
int equalsIgnoreCase(const char *a, const char *b, size_t len);
size_t countUnique(const char tokens[], const char unique[], size_t numbers[]);
size_t findMostFrequent(const size_t numbers[], size_t pos);

#endif
