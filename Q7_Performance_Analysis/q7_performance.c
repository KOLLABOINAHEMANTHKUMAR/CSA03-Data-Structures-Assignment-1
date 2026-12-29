#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

static long long g_comps = 0;
static int g_max_rec_depth = 0;

/* Task 1: Search & Sort with global comparison counter */
static int linear_search(const int *a, int n, int key) {
    for (int i = 0; i < n; i++) {
        g_comps++;
        if (a[i] == key) return i;
    }
    return -1;
}

static int binary_search_iter(const int *a, int n, int key) {
    int lo = 0, hi = n - 1;
    while (lo <= hi) {
        int mid = lo + (hi - lo) / 2;
        g_comps++;
        if (a[mid] == key) return mid;
        if (key < a[mid]) hi = mid - 1;
        else lo = mid + 1;
    }
    return -1;
}

static int binary_search_rec(const int *a, int lo, int hi, int key, int depth) {
    if (depth > g_max_rec_depth) g_max_rec_depth = depth;
    if (lo > hi) return -1;
    int mid = lo + (hi - lo) / 2;
    g_comps++;
    if (a[mid] == key) return mid;
    if (key < a[mid]) return binary_search_rec(a, lo, mid - 1, key, depth + 1);
    return binary_search_rec(a, mid + 1, hi, key, depth + 1);
}

static void insertion_sort(int *a, int n) {
    for (int i = 1; i < n; i++) {
        int key = a[i];
        int j = i - 1;
        while (j >= 0) {
            g_comps++;
            if (a[j] > key) {
                a[j + 1] = a[j];
                j--;
            } else {
                break;
            }
        }
        a[j + 1] = key;
    }
}

static void selection_sort(int *a, int n) {
    for (int i = 0; i < n - 1; i++) {
        int min_idx = i;
        for (int j = i + 1; j < n; j++) {
            g_comps++;
            if (a[j] < a[min_idx]) min_idx = j;
        }
        if (min_idx != i) {
            int t = a[i]; a[i] = a[min_idx]; a[min_idx] = t;
        }
    }
}

/* Task 1 (fast versions without counter increment overhead for clean timing) */
static int linear_search_fast(const int *a, int n, int key) {
    for (int i = 0; i < n; i++) if (a[i] == key) return i;
    return -1;
}

static int binary_search_fast(const int *a, int n, int key) {
    int lo = 0, hi = n - 1;
    while (lo <= hi) {
        int mid = lo + (hi - lo) / 2;
        if (a[mid] == key) return mid;
        if (key < a[mid]) hi = mid - 1;
        else lo = mid + 1;
    }
    return -1;
}

static void insertion_sort_fast(int *a, int n) {
    for (int i = 1; i < n; i++) {
        int key = a[i];
        int j = i - 1;
        while (j >= 0 && a[j] > key) {
            a[j + 1] = a[j];
            j--;
        }
        a[j + 1] = key;
    }
}

static void selection_sort_fast(int *a, int n) {
    for (int i = 0; i < n - 1; i++) {
        int min_idx = i;
        for (int j = i + 1; j < n; j++) if (a[j] < a[min_idx]) min_idx = j;
        if (min_idx != i) {
            int t = a[i]; a[i] = a[min_idx]; a[min_idx] = t;
        }
    }
}

static int cmp_int(const void *pa, const void *pb) {
    int a = *(const int *)pa, b = *(const int *)pb;
    return (a > b) - (a < b);
}

static void fill_sorted(int *a, int n) { for (int i = 0; i < n; i++) a[i] = i; }
static void fill_reverse(int *a, int n) { for (int i = 0; i < n; i++) a[i] = n - 1 - i; }
static void fill_random(int *a, int n, unsigned seed) {
    srand(seed);
    for (int i = 0; i < n; i++) a[i] = (rand() * 32768 + rand()) % (n * 10 + 7);
}

int main(void) {
    printf("============================================================\n");
    printf("Q7: Performance Analysis & Measurement - Exam Result Lookup\n");
    printf("============================================================\n");

    /* Task 2: Frequency count of 4 code fragments */
    printf("\n[TASK 2] Frequency Counts for Four Loop Fragments:\n");
    const int fns[] = {10, 100, 1000};
    printf("+------+----------+------------+------------+------------+\n");
    printf("| %4s | %8s | %10s | %10s | %10s |\n",
           "n", "(a) O(n)", "(b) O(n^2)", "(c) log n", "(d) n(n+1)/2");
    printf("+------+----------+------------+------------+------------+\n");
    for (int k = 0; k < 3; k++) {
        int n = fns[k];
        long ca = 0, cb = 0, cc = 0, cd = 0;
        for (int i = 0; i < n; i++) ca++;
        for (int i = 0; i < n; i++)
            for (int j = 0; j < n; j++) cb++;
        for (int i = 1; i < n; i *= 2) cc++;
        for (int i = 1; i <= n; i++)
            for (int j = 0; j < i; j++) cd++;
        printf("| %4d | %8ld | %10ld | %10ld | %10ld |\n", n, ca, cb, cc, cd);
    }
    printf("+------+----------+------------+------------+------------+\n");

    /* Task 4 & 9: Comparisons for best, average, worst case + recursion depth */
    printf("\n[TASK 9] Measured Comparisons vs Theory (n = 10, 100, 1000, 10000):\n");
    const int ns[] = {10, 100, 1000, 10000};
    printf("+-------+---------------+---------------+---------------+---------------+---------------+-------+\n");
    printf("| %5s | %-13s | %-13s | %-13s | %-13s | %-13s | %5s |\n",
           "n", "LS Best/Avg/W", "BS Best/Avg/W", "IS Best", "IS Worst", "SS (all)", "BSDep");
    printf("+-------+---------------+---------------+---------------+---------------+---------------+-------+\n");
    for (int k = 0; k < 4; k++) {
        int n = ns[k];
        int *a = (int *)malloc((size_t)n * sizeof(int));
        int *b = (int *)malloc((size_t)n * sizeof(int));
        fill_sorted(a, n);

        /* Linear search */
        g_comps = 0; linear_search(a, n, a[0]); double ls_b = (double)g_comps;
        g_comps = 0; linear_search(a, n, a[n / 2]); double ls_a = (double)g_comps;
        g_comps = 0; linear_search(a, n, -1); double ls_w = (double)g_comps;

        /* Binary search */
        g_comps = 0; binary_search_iter(a, n, a[(n - 1) / 2]); double bs_b = (double)g_comps;
        double bs_sum = 0.0;
        for (int s = 0; s < n; s += (n > 200 ? n / 200 : 1)) {
            g_comps = 0; binary_search_iter(a, n, a[s]); bs_sum += (double)g_comps;
        }
        int samples = 0;
        for (int s = 0; s < n; s += (n > 200 ? n / 200 : 1)) samples++;
        double bs_a = bs_sum / samples;
        g_comps = 0; g_max_rec_depth = 0;
        binary_search_rec(a, 0, n - 1, -1, 1);
        double bs_w = (double)g_comps;
        int bs_dep = g_max_rec_depth;

        /* Insertion sort */
        memcpy(b, a, (size_t)n * sizeof(int));
        g_comps = 0; insertion_sort(b, n); double is_b = (double)g_comps;
        fill_reverse(b, n);
        g_comps = 0; insertion_sort(b, n); double is_w = (double)g_comps;

        /* Selection sort (always n(n-1)/2) */
        fill_random(b, n, 123);
        g_comps = 0; selection_sort(b, n); double ss_c = (double)g_comps;

        char ls_s[32], bs_s[32];
        snprintf(ls_s, sizeof(ls_s), "%.0f/%.0f/%.0f", ls_b, ls_a, ls_w);
        snprintf(bs_s, sizeof(bs_s), "%.0f/%.1f/%.0f", bs_b, bs_a, bs_w);
        printf("| %5d | %-13s | %-13s | %13.0f | %13.0f | %13.0f | %5d |\n",
               n, ls_s, bs_s, is_b, is_w, ss_c, bs_dep);
        free(a); free(b);
    }
    printf("+-------+---------------+---------------+---------------+---------------+---------------+-------+\n");
    printf("  Auxiliary Space: LS=O(1), BS_iter=O(1), BS_rec=O(log n) frames, IS=O(1), SS=O(1).\n");

    /* Task 10: Insertion sort vs Selection sort on random input (5 runs each) */
    printf("\n[TASK 10] Insertion Sort vs Selection Sort (random input, 5 runs each):\n");
    const int sns[] = {5000, 10000, 20000, 40000};
    printf("+-------+------------------+------------------+--------------+\n");
    printf("| %5s | %16s | %16s | %12s |\n", "n", "Insertion (ms)", "Selection (ms)", "Ratio SS/IS");
    printf("+-------+------------------+------------------+--------------+\n");
    for (int k = 0; k < 4; k++) {
        int n = sns[k];
        int *orig = (int *)malloc((size_t)n * sizeof(int));
        int *work = (int *)malloc((size_t)n * sizeof(int));
        double sum_is = 0.0, sum_ss = 0.0;
        for (int r = 0; r < 5; r++) {
            fill_random(orig, n, (unsigned)(1000 + r * 37 + n));
            memcpy(work, orig, (size_t)n * sizeof(int));
            clock_t t0 = clock();
            insertion_sort_fast(work, n);
            clock_t t1 = clock();
            sum_is += ((double)(t1 - t0) / CLOCKS_PER_SEC) * 1000.0;

            memcpy(work, orig, (size_t)n * sizeof(int));
            t0 = clock();
            selection_sort_fast(work, n);
            t1 = clock();
            sum_ss += ((double)(t1 - t0) / CLOCKS_PER_SEC) * 1000.0;
        }
        double mis = sum_is / 5.0, mss = sum_ss / 5.0;
        printf("| %5d | %16.2f | %16.2f | %11.2fx |\n", n, mis, mss, mis > 0 ? mss / mis : 0.0);
        free(orig); free(work);
    }
    printf("+-------+------------------+------------------+--------------+\n");

    /* Task 3 & 11: Doubling ratio T(2n)/T(n) repeating >= 0.3s per measurement */
    printf("\n[TASK 3 & 11] Doubling Ratio T(2n)/T(n) (timing >= 0.3s per point):\n");
    volatile int vsink = 0;
    {
        /* Linear search: n=50000 vs 100000 (worst case) */
        int n1 = 50000, n2 = 100000;
        int *a1 = (int *)malloc((size_t)n1 * sizeof(int));
        int *a2 = (int *)malloc((size_t)n2 * sizeof(int));
        fill_sorted(a1, n1); fill_sorted(a2, n2);
        long reps = 0; clock_t t0 = clock();
        while ((double)(clock() - t0) / CLOCKS_PER_SEC < 0.3) { vsink += linear_search_fast(a1, n1, -1); reps++; }
        double t_ls1 = ((double)(clock() - t0) / CLOCKS_PER_SEC) * 1e6 / reps;
        reps = 0; t0 = clock();
        while ((double)(clock() - t0) / CLOCKS_PER_SEC < 0.3) { vsink += linear_search_fast(a2, n2, -1); reps++; }
        double t_ls2 = ((double)(clock() - t0) / CLOCKS_PER_SEC) * 1e6 / reps;
        printf("  Linear Search  (50k->100k): T(n)=%.2f us, T(2n)=%.2f us, ratio=%.2f (expected ~2.0)\n",
               t_ls1, t_ls2, t_ls2 / t_ls1);

        /* Binary search: n=100000 vs 200000 */
        int bn1 = 100000, bn2 = 200000;
        int *b1 = (int *)malloc((size_t)bn1 * sizeof(int));
        int *b2 = (int *)malloc((size_t)bn2 * sizeof(int));
        fill_sorted(b1, bn1); fill_sorted(b2, bn2);
        reps = 0; t0 = clock();
        while ((double)(clock() - t0) / CLOCKS_PER_SEC < 0.3) {
            for (int m = 0; m < 1000; m++) vsink += binary_search_fast(b1, bn1, -1);
            reps += 1000;
        }
        double t_bs1 = ((double)(clock() - t0) / CLOCKS_PER_SEC) * 1e9 / reps;
        reps = 0; t0 = clock();
        while ((double)(clock() - t0) / CLOCKS_PER_SEC < 0.3) {
            for (int m = 0; m < 1000; m++) vsink += binary_search_fast(b2, bn2, -1);
            reps += 1000;
        }
        double t_bs2 = ((double)(clock() - t0) / CLOCKS_PER_SEC) * 1e9 / reps;
        printf("  Binary Search (100k->200k): T(n)=%.2f ns, T(2n)=%.2f ns, ratio=%.2f (expected ~1.06)\n",
               t_bs1, t_bs2, t_bs2 / t_bs1);
        free(a1); free(a2); free(b1); free(b2);

        /* Insertion sort: n=10000 vs 20000 (random, 5 runs each) */
        int in1 = 10000, in2 = 20000;
        int *o1 = (int *)malloc((size_t)in1 * sizeof(int));
        int *w1 = (int *)malloc((size_t)in1 * sizeof(int));
        int *o2 = (int *)malloc((size_t)in2 * sizeof(int));
        int *w2 = (int *)malloc((size_t)in2 * sizeof(int));
        double sum1 = 0.0, sum2 = 0.0;
        for (int r = 0; r < 5; r++) {
            fill_random(o1, in1, (unsigned)(77 + r));
            memcpy(w1, o1, (size_t)in1 * sizeof(int));
            t0 = clock(); insertion_sort_fast(w1, in1);
            sum1 += ((double)(clock() - t0) / CLOCKS_PER_SEC) * 1000.0;

            fill_random(o2, in2, (unsigned)(88 + r));
            memcpy(w2, o2, (size_t)in2 * sizeof(int));
            t0 = clock(); insertion_sort_fast(w2, in2);
            sum2 += ((double)(clock() - t0) / CLOCKS_PER_SEC) * 1000.0;
        }
        double t_is1 = sum1 / 5.0;
        double t_is2 = sum2 / 5.0;
        printf("  Insertion Sort (10k->20k): T(n)=%.2f ms, T(2n)=%.2f ms, ratio=%.2f (expected ~4.0)\n",
               t_is1, t_is2, t_is2 / t_is1);
        free(o1); free(w1); free(o2); free(w2);
    }

    /* Task 12: n=50,000 records, Q=20,000 lookups */
    printf("\n[TASK 12] Exam Portal Decision (n=50,000 records, Q=20,000 lookups):\n");
    const int N = 50000, Q = 20000;
    int *records = (int *)malloc((size_t)N * sizeof(int));
    int *work = (int *)malloc((size_t)N * sizeof(int));
    int *queries = (int *)malloc((size_t)Q * sizeof(int));
    fill_random(records, N, 2026);
    srand(99);
    for (int i = 0; i < Q; i++) {
        if (i % 2 == 0) queries[i] = records[rand() % N];
        else queries[i] = -1; /* absent mix */
    }

    /* Strategy (a): Linear search each time */
    clock_t t0 = clock();
    for (int i = 0; i < Q; i++) vsink += linear_search_fast(records, N, queries[i]);
    clock_t t1 = clock();
    double ms_a = ((double)(t1 - t0) / CLOCKS_PER_SEC) * 1000.0;

    /* Strategy (b): Insertion sort once + binary search Q times */
    memcpy(work, records, (size_t)N * sizeof(int));
    t0 = clock();
    insertion_sort_fast(work, N);
    clock_t tmid_b = clock();
    for (int i = 0; i < Q; i++) vsink += binary_search_fast(work, N, queries[i]);
    t1 = clock();
    double ms_b_sort = ((double)(tmid_b - t0) / CLOCKS_PER_SEC) * 1000.0;
    double ms_b_srch = ((double)(t1 - tmid_b) / CLOCKS_PER_SEC) * 1000.0;
    double ms_b = ms_b_sort + ms_b_srch;

    /* Strategy (c): qsort once + binary search Q times */
    memcpy(work, records, (size_t)N * sizeof(int));
    t0 = clock();
    qsort(work, (size_t)N, sizeof(int), cmp_int);
    clock_t tmid_c = clock();
    for (int i = 0; i < Q; i++) vsink += binary_search_fast(work, N, queries[i]);
    t1 = clock();
    double ms_c_sort = ((double)(tmid_c - t0) / CLOCKS_PER_SEC) * 1000.0;
    double ms_c_srch = ((double)(t1 - tmid_c) / CLOCKS_PER_SEC) * 1000.0;
    double ms_c = ms_c_sort + ms_c_srch;

    printf("+-----------------------------------+-------------+-------------+-------------+\n");
    printf("| %-33s | %11s | %11s | %11s |\n", "Strategy", "Sort (ms)", "Search (ms)", "Total (ms)");
    printf("+-----------------------------------+-------------+-------------+-------------+\n");
    printf("| %-33s | %11.2f | %11.2f | %11.2f |\n", "(a) Linear search Q times", 0.0, ms_a, ms_a);
    printf("| %-33s | %11.2f | %11.2f | %11.2f |\n", "(b) Insertion sort + Binary srch", ms_b_sort, ms_b_srch, ms_b);
    printf("| %-33s | %11.2f | %11.2f | %11.2f |\n", "(c) qsort + Binary search", ms_c_sort, ms_c_srch, ms_c);
    printf("+-----------------------------------+-------------+-------------+-------------+\n");
    printf("  Speedup (c) vs (a) = %.1fx | Speedup (c) vs (b) = %.1fx\n",
           ms_a / ms_c, ms_b / ms_c);
    (void)vsink;

    free(records); free(work); free(queries);
    return 0;
}
