#include <stdio.h>
#include <stdlib.h>
#include <time.h>

static double g_calls = 0.0;

/* Task 1: Recursive factorial, Euclid's GCD, repeated-squaring power, recursive binary search */
static unsigned long long fact_rec(int n) {
    g_calls++;
    if (n <= 1) return 1ULL;
    return (unsigned long long)n * fact_rec(n - 1);
}

/* Task 4: Tail-recursive factorial & iterative loop */
static unsigned long long fact_tail(int n, unsigned long long acc) {
    g_calls++;
    if (n <= 1) return acc;
    return fact_tail(n - 1, (unsigned long long)n * acc);
}

static unsigned long long fact_iter(int n) {
    unsigned long long acc = 1ULL;
    for (int i = 2; i <= n; i++) acc *= (unsigned long long)i;
    return acc;
}

static int gcd_rec(int a, int b) {
    g_calls++;
    if (a < 0) a = -a;
    if (b < 0) b = -b;
    if (b == 0) return a;
    return gcd_rec(b, a % b);
}

static double power_rec(double x, int n, int *err) {
    g_calls++;
    if (n < 0) {
        if (err) *err = 1;
        return 0.0;
    }
    if (err) *err = 0;
    if (n == 0) return 1.0;
    double half = power_rec(x, n / 2, err);
    if (n % 2 == 0) return half * half;
    return half * half * x;
}

static int bsearch_rec(const int *a, int lo, int hi, int key) {
    g_calls++;
    if (lo > hi) return -1;
    int mid = lo + (hi - lo) / 2;
    if (a[mid] == key) return mid;
    if (key < a[mid]) return bsearch_rec(a, lo, mid - 1, key);
    return bsearch_rec(a, mid + 1, hi, key);
}

/* Task 2: Fibonacci 3 ways */
static double fib_plain(int n) {
    g_calls++;
    if (n <= 1) return (double)n;
    return fib_plain(n - 1) + fib_plain(n - 2);
}

static double fib_memo_helper(int n, double *memo) {
    g_calls++;
    if (n <= 1) return (double)n;
    if (memo[n] >= 0.0) return memo[n];
    memo[n] = fib_memo_helper(n - 1, memo) + fib_memo_helper(n - 2, memo);
    return memo[n];
}

static double fib_memo(int n) {
    double memo[64];
    for (int i = 0; i < 64; i++) memo[i] = -1.0;
    return fib_memo_helper(n, memo);
}

static double fib_iter(int n) {
    if (n <= 1) { g_calls = 1; return (double)n; }
    double a = 0.0, b = 1.0;
    for (int i = 2; i <= n; i++) {
        g_calls++;
        double c = a + b;
        a = b;
        b = c;
    }
    return b;
}

/* Task 3: Tower of Hanoi */
static void hanoi(int n, char src, char aux, char dst, int print_moves, double *moves) {
    if (n <= 0) return;
    hanoi(n - 1, src, dst, aux, print_moves, moves);
    (*moves)++;
    if (print_moves) {
        printf("    Move disk %d: Rack %c -> Rack %c\n", n, src, dst);
    }
    hanoi(n - 1, aux, src, dst, print_moves, moves);
}

int main(void) {
    printf("============================================================\n");
    printf("Q6: Recursion - Backup Scheduling & Archive Checks\n");
    printf("============================================================\n");

    /* Task 1, 4 & 12: Core functions and edge cases */
    printf("\n[TASK 1, 4 & 12] Core Recursive Functions & Edge Cases:\n");
    g_calls = 0; unsigned long long f0 = fact_rec(0);
    printf("  fact(0)  = %.0f (calls=%.0f)\n", (double)f0, g_calls);
    g_calls = 0; unsigned long long f1 = fact_rec(1);
    printf("  fact(1)  = %.0f (calls=%.0f)\n", (double)f1, g_calls);
    g_calls = 0; unsigned long long f20 = fact_rec(20);
    printf("  fact(20) = %.0f (exact uint64: 2432902008176640000, calls=%.0f)\n", (double)f20, g_calls);
    g_calls = 0; unsigned long long f21 = fact_rec(21);
    printf("  fact(21) = %.0f [OVERFLOWS 64-bit unsigned int! max ~1.844e19]\n", (double)f21);
    g_calls = 0; unsigned long long ft = fact_tail(10, 1ULL);
    printf("  fact_tail(10) = %.0f | fact_iter(10) = %.0f (calls=%.0f)\n",
           (double)ft, (double)fact_iter(10), g_calls);

    g_calls = 0; int g00 = gcd_rec(0, 0);
    printf("  gcd(0, 0) = %d (calls=%.0f)\n", g00, g_calls);
    g_calls = 0; int g05 = gcd_rec(0, 5);
    printf("  gcd(0, 5) = %d (calls=%.0f)\n", g05, g_calls);
    g_calls = 0; int g48 = gcd_rec(48, 18);
    printf("  gcd(48,18)= %d (calls=%.0f)\n", g48, g_calls);

    int err = 0;
    g_calls = 0; double p20 = power_rec(2.0, 0, &err);
    printf("  power(2, 0)  = %.2f (err=%d, calls=%.0f)\n", p20, err, g_calls);
    g_calls = 0; double p210 = power_rec(2.0, 10, &err);
    printf("  power(2, 10) = %.2f (err=%d, calls=%.0f)\n", p210, err, g_calls);
    g_calls = 0; double pneg = power_rec(2.0, -3, &err);
    printf("  power(2, -3) = %.2f (err=%d -> rejected negative exponent)\n", pneg, err);

    int sorted[] = {10, 20, 30, 40, 50, 60, 70};
    g_calls = 0; int idx_hit = bsearch_rec(sorted, 0, 6, 50);
    printf("  bsearch(50 in 7 elems)   = index %d (calls=%.0f)\n", idx_hit, g_calls);
    g_calls = 0; int idx_abs = bsearch_rec(sorted, 0, 6, 55);
    printf("  bsearch(55 absent)       = index %d (calls=%.0f)\n", idx_abs, g_calls);
    g_calls = 0; int idx_emp = bsearch_rec(sorted, 0, -1, 10);
    printf("  bsearch(10 empty array)  = index %d (calls=%.0f)\n", idx_emp, g_calls);

    /* Task 9: Fibonacci 3 ways for n = 10, 20, 30, 35 */
    printf("\n[TASK 9] Fibonacci Comparison (Plain vs Memo vs Iter):\n");
    const int fns[] = {10, 20, 30, 35};
    printf("+----+------------+---------------+-------------+------------+------------+----------+\n");
    printf("| %2s | %10s | %13s | %11s | %10s | %10s | %8s |\n",
           "n", "Fib(n)", "Plain Calls", "Plain (ms)", "Memo Calls", "Memo (us)", "Iter Ops");
    printf("+----+------------+---------------+-------------+------------+------------+----------+\n");
    for (int i = 0; i < 4; i++) {
        int n = fns[i];
        g_calls = 0;
        clock_t t0 = clock();
        double val = fib_plain(n);
        clock_t t1 = clock();
        double c_plain = g_calls;
        double ms_plain = ((double)(t1 - t0) / CLOCKS_PER_SEC) * 1000.0;

        g_calls = 0;
        t0 = clock();
        for (int r = 0; r < 1000; r++) { g_calls = 0; fib_memo(n); }
        t1 = clock();
        double c_memo = g_calls;
        double us_memo = ((double)(t1 - t0) / CLOCKS_PER_SEC) * 1e6 / 1000.0;

        g_calls = 0;
        fib_iter(n);
        double c_iter = g_calls;

        printf("| %2d | %10.0f | %13.0f | %11.3f | %10.0f | %10.3f | %8.0f |\n",
               n, val, c_plain, ms_plain, c_memo, us_memo, c_iter);
    }
    printf("+----+------------+---------------+-------------+------------+------------+----------+\n");

    /* Task 3 & 10: Tower of Hanoi */
    printf("\n[TASK 3] Tower of Hanoi Moves (n=3):\n");
    double m3 = 0.0;
    hanoi(3, 'A', 'B', 'C', 1, &m3);
    printf("  Total moves for n=3: %.0f (2^3 - 1 = 7)\n", m3);

    printf("\n[TASK 10] Tower of Hanoi n = 1..20 (verifying 2^n - 1) and n=25 timing:\n");
    printf("+----+------------+------------+--------+\n");
    printf("| %2s | %10s | %10s | %-6s |\n", "n", "Measured", "2^n - 1", "Match");
    printf("+----+------------+------------+--------+\n");
    for (int n = 1; n <= 20; n++) {
        double mv = 0.0;
        hanoi(n, 'A', 'B', 'C', 0, &mv);
        double theory = (double)((1ULL << n) - 1ULL);
        printf("| %2d | %10.0f | %10.0f | %-6s |\n", n, mv, theory, (mv == theory) ? "YES" : "NO");
    }
    printf("+----+------------+------------+--------+\n");

    double m25 = 0.0;
    clock_t ht0 = clock();
    hanoi(25, 'A', 'B', 'C', 0, &m25);
    clock_t ht1 = clock();
    double h25_ms = ((double)(ht1 - ht0) / CLOCKS_PER_SEC) * 1000.0;
    printf("  Hanoi n=25 (no printing): moves = %.0f, time = %.2f ms\n", m25, h25_ms);

    return 0;
}
