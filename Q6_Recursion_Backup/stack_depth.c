#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static volatile double g_sink = 0.0;

static double sum_rec(int n) {
    if (n <= 0) return 0.0;
    return (double)n + sum_rec(n - 1);
}

static double sum_tail(int n, double acc) {
    if (n <= 0) return acc;
    return sum_tail(n - 1, acc + (double)n);
}

int main(int argc, char **argv) {
    if (argc != 3) {
        printf("Usage: %s <rec|tail> <n>\n", argv[0]);
        return 1;
    }
    int n = atoi(argv[2]);
    double ans = 0.0;
    if (strcmp(argv[1], "rec") == 0) {
        ans = sum_rec(n);
    } else {
        ans = sum_tail(n, 0.0);
    }
    g_sink = ans;
    printf("OK mode=%s n=%d sum=%.0f\n", argv[1], n, ans);
    return 0;
}
