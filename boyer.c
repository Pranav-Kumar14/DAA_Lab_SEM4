#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define MAX_CHAR 256
#define MAX_TEXT 1000
#define MAX_PATTERN 100

// Preprocessing for Bad Character Heuristic
void preprocessBadChar(char *pattern, int m, int badChar[]) {
    for (int i = 0; i < MAX_CHAR; i++)
        badChar[i] = -1;

    for (int i = 0; i < m; i++)
        badChar[(unsigned char)pattern[i]] = i;
}

// Preprocessing for Good Suffix Heuristic
void preprocessGoodSuffix(char *pattern, int m, int *shift, int *border) {
    int i = m, j = m + 1;
    border[i] = j;

    while (i > 0) {
        while (j <= m && pattern[i - 1] != pattern[j - 1]) {
            if (shift[j] == 0)
                shift[j] = j - i;
            j = border[j];
        }
        i--;
        j--;
        border[i] = j;
    }

    // Use the border positions to fill shift table
    j = border[0];
    for (i = 0; i <= m; i++) {
        if (shift[i] == 0)
            shift[i] = j;
        if (i == j)
            j = border[j];
    }
}

// Boyer-Moore search function
void boyerMooreSearch(char *text, char *pattern) {
    int n = strlen(text);
    int m = strlen(pattern);

    int badChar[MAX_CHAR];
    int *shift = (int *)calloc(m + 1, sizeof(int));
    int *border = (int *)calloc(m + 1, sizeof(int));

    preprocessBadChar(pattern, m, badChar);
    preprocessGoodSuffix(pattern, m, shift, border);

    int s = 0; // Shift of the pattern with respect to text
    while (s <= n - m) {
        int j = m - 1;

        // Move backward in the pattern while characters match
        while (j >= 0 && pattern[j] == text[s + j])
            j--;

        if (j < 0) {
            printf("Pattern found at index %d\n", s);
            s += shift[0];  // Move by good suffix rule
        } else {
            int badCharShift = j - badChar[(unsigned char)text[s + j]];
            int goodSuffixShift = shift[j + 1];
            s += (badCharShift > goodSuffixShift) ? badCharShift : goodSuffixShift;
        }
    }

    free(shift);
    free(border);
}

// Utility to remove newline
void removeNewline(char *str) {
    size_t len = strlen(str);
    if (len > 0 && str[len - 1] == '\n')
        str[len - 1] = '\0';
}

// Main Function
int main() {
    char text[MAX_TEXT], pattern[MAX_PATTERN];

    printf("Enter the text: ");
    fgets(text, MAX_TEXT, stdin);
    removeNewline(text);

    printf("Enter the pattern: ");
    fgets(pattern, MAX_PATTERN, stdin);
    removeNewline(pattern);

    boyerMooreSearch(text, pattern);

    return 0;
}
