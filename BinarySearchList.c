#include <stdio.h>

int bs_list(int a[], int needle, int a_len) {
    int lo = 0;
    int hi = a_len;

    do {
        int m = (int)((hi + lo) / 2);
        int v = a[m];

        if (needle == v) {
            return m;
        } else if (v > needle) {
            hi = m;
        } else {
            lo = m + 1;
        }
    } while (lo < hi);

    return -1;
}

int main() {
    int l = 1000;
    int a[l];
    for (int i = 0; i < l; i++) {
        a[i] = i;
    }
    int n = 789;

    int result = bs_list(a, n, l);
    if (result >= 0) {
        printf("%d\n", a[result]);
    } else {
        printf("Error, the result is - %d\n", result);
    }
}
