#include <stdio.h>
#include <string.h>

#define MAX_CHAR 256
#define MAX_TEXT 1000
#define MAX_PATTERN 100

// Function to create the shift table
void shiftTable(char pattern[], int shift[]) {
    int m = strlen(pattern);

    // Initialize all shift values to length of pattern
    for (int i = 0; i < MAX_CHAR; i++) {
        shift[i] = m;
    }

    for (int i = 0; i < m - 1; i++) {
        shift[(unsigned char)pattern[i]] = m - 1 - i;
    }
}

// Horspool search function
int horspoolSearch(char text[], char pattern[]) {
    int n = strlen(text);
    int m = strlen(pattern);
    int shift[MAX_CHAR];

    shiftTable(pattern, shift);

    int i = m - 1;

    while (i < n) {
        int k = 0;
        while (k < m && pattern[m - 1 - k] == text[i - k]) {
            k++;
        }

        if (k == m) {
            return i - m + 1; // Match found
        } else {
            i += shift[(unsigned char)text[i]];
        }
    }

    return -1; // No match
}

// Utility function to remove newline character from fgets input
void removeNewline(char *str) {
    size_t len = strlen(str);
    if (len > 0 && str[len - 1] == '\n') {
        str[len - 1] = '\0';
    }
}

int main() {
    char text[MAX_TEXT], pattern[MAX_PATTERN];

    printf("Enter the text: ");
    fgets(text, MAX_TEXT, stdin);
    removeNewline(text);

    printf("Enter the pattern: ");
    fgets(pattern, MAX_PATTERN, stdin);
    removeNewline(pattern);

    int pos = horspoolSearch(text, pattern);

    if (pos != -1) {
        printf("Pattern found at position %d\n", pos);
    } else {
        printf("Pattern not found\n");
    }

    return 0;
}
