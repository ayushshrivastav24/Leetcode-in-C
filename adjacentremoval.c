
char* resultingString(char* s) {
    int n = 0;

    while (s[n] != '\0') {
        n++;
    }

    int top = -1;

    for (int i = 0; i < n; i++) {
        if (top >= 0) {
            int diff = s[i] - s[top];

            if (diff == 1 || diff == -1 || diff == 25 || diff == -25) {
                top--;
                continue;
            }
        }

        s[++top] = s[i];
    }

    s[top + 1] = '\0';

    return s;
}
