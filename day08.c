#include <stdio.h>
#include <string.h>

int main(void) {
    char s[10000] = "snfmqphd";
    int n = strlen(s);
    for (int k = 1; n < 1694; k++)
        for (int i = 2 * k - 2; i >= k - 1; i--) s[n++] = s[i];
    for (int i = 1678; i < 1694; i++) putchar(s[i]);
    putchar('\n');
}
