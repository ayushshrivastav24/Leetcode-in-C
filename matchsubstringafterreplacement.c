
#include <stdbool.h>
#include <string.h>

bool matchReplacement(char* s, char* sub, char** mappings,
                      int mappingsSize, int* mappingsColSize) {

    bool allowed[128][128] = {false};

    // Store only DIRECT replacements: old -> new
    for (int i = 0; i < mappingsSize; i++) {
        unsigned char oldChar = mappings[i][0];
        unsigned char newChar = mappings[i][1];

        allowed[oldChar][newChar] = true;
    }

    int n = strlen(s);
    int m = strlen(sub);

    // Check every possible substring of s
    for (int i = 0; i <= n - m; i++) {
        bool valid = true;

        for (int j = 0; j < m; j++) {
            unsigned char a = sub[j];
            unsigned char b = s[i + j];

            // Same character OR one direct replacement
            if (a != b && !allowed[a][b]) {
                valid = false;
                break;
            }
        }

        if (valid) {
            return true;
        }
    }

    return false;
}
