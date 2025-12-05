#include <stdio.h>
#include <string.h>

int bruteForceSearch(char text[], char pattern[]) {
    int textLength = strlen(text);
    int patternLength = strlen(pattern);

    for (int i = 0; i <= textLength - patternLength; i++) {
        int j;
        for (j = 0; j < patternLength; j++) {
            if (text[i + j] != pattern[j])
                break;
        }
        if (j == patternLength) { 
            return i;
        }
    }
    return -1;
}

int main() {
    char text[] = "asldksakflekalvkadvsdv";
    char pattern[] = "kfle";

    printf("Text: %s\n", text);
    printf("Pattern: %s\n", pattern);

    int index = bruteForceSearch(text, pattern);

    if (index != -1)
        printf("First occurrence found at index: %d\n", index);
    else
        printf("Pattern not found\n");

    return 0;
}
