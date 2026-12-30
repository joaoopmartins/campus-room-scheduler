#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include "utils.h"

void cleanLine(char* buffer) {
    if (buffer != NULL) buffer[strcspn(buffer, "\r\n")] = '\0';
}

char* myStrcopyTrim(char* str) {
    if (str == NULL) return NULL;
    while (isspace((unsigned char)*str)) str++;
    size_t size = strlen(str);
    while (size > 0 && isspace((unsigned char)str[size - 1])) size--;
    char* result = malloc(size + 1);
    if (result == NULL) return NULL;
    memcpy(result, str, size);
    result[size] = '\0';
    return result;
}

char* stringCopy(char* string) {
    if (string == NULL) return NULL;
    size_t size = strlen(string) + 1;
    char* result = malloc(size);
    if (result != NULL) memcpy(result, string, size);
    return result;
}
