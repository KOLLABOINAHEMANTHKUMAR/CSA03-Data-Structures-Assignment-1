#include <stdio.h>
#include <stdlib.h>
#include <stddef.h>
#include <time.h>

typedef struct {
    int row;
    int col;
    int val;
} Triplet;

/* Task 3: General address formulas for 2D arrays */
static size_t loc_row(size_t base, int i, int j, int r_lo, int c_lo, int c_hi, size_t elem_sz) {
    int ncols = c_hi - c_lo + 1;
    return base + (size_t)((i - r_lo) * ncols + (j - c_lo)) * elem_sz;
}

static size_t loc_col(size_t base, int i, int j, int r_lo, int r_hi, int c_lo, size_t elem_sz) {
    int nrows = r_hi - r_lo + 1;
    return base + (size_t)((j - c_lo) * nrows + (i - r_lo)) * elem_sz;
}

/* Task 1: 1-D array operations */
static int insert_1d(int *a, int *n, int cap, int pos, int val) {
    if (*n >= cap || pos < 0 || pos > *n) return -1;
    int shifts = 0;
    for (int i = *n; i > pos; i--) {
        a[i] = a[i - 1];
        shifts++;
    }
    a[pos] = val;
    (*n)++;
    return shifts;
}

static int delete_1d(int *a, int *n, int pos, int *deleted_val) {
    if (*n <= 0 || pos < 0 || pos >= *n) return -1;
    if (deleted_val) *deleted_val = a[pos];
    int shifts = 0;
    for (int i = pos; i < *n - 1; i++) {
        a[i] = a[i + 1];
        shifts++;
    }
    (*n)--;
    return shifts;
}

static int linear_search_1d(const int *a, int n, int key, int *comps) {
    int c = 0;
    for (int i = 0; i < n; i++) {
        c++;
        if (a[i] == key) { if (comps) *comps = c; return i; }
    }
    if (comps) *comps = c;
    return -1;
}

static int reverse_1d(int *a, int n) {
    int swaps = 0;
    for (int i = 0, j = n - 1; i < j; i++, j--) {
        int t = a[i]; a[i] = a[j]; a[j] = t;
        swaps++;
    }
    return swaps;
}

static void print_arr(const char *label, const int *a, int n) {
    printf("  %s: [", label);
    for (int i = 0; i < n; i++) printf("%d%s", a[i], i < n - 1 ? ", " : "");
    printf("]\n");
}

/* Task 4: Fast transpose of sparse triplet matrix */
static void sparse_transpose(const Triplet *in, int rows, int cols, int nnz, Triplet *out) {
    int *count = (int *)calloc((size_t)cols, sizeof(int));
    int *pos = (int *)calloc((size_t)cols, sizeof(int));
    for (int i = 0; i < nnz; i++) count[in[i].col]++;
    pos[0] = 0;
    for (int c = 1; c < cols; c++) pos[c] = pos[c - 1] + count[c - 1];
    for (int i = 0; i < nnz; i++) {
        int idx = pos[in[i].col]++;
        out[idx].row = in[i].col;
        out[idx].col = in[i].row;
        out[idx].val = in[i].val;
    }
    (void)rows;
    free(count);
    free(pos);
}

static void full_transpose(const int *full, int rows, int cols, int *out) {
    for (int r = 0; r < rows; r++) {
        for (int c = 0; c < cols; c++) {
            out[c * rows + r] = full[r * cols + c];
        }
    }
}

int main(void) {
    printf("============================================================\n");
    printf("Q5: Arrays - Cinema Seat Booking & Sparse Fault Grid\n");
    printf("============================================================\n");

    /* Task 1: Waiting list 1-D array operations */
    printf("\n[TASK 1] 1-D Waiting List Operations (from waiting.txt):\n");
    int wait[32], wn = 0;
    FILE *fw = fopen("waiting.txt", "r");
    if (!fw) { printf("ERROR: cannot open waiting.txt\n"); return 1; }
    while (wn < 32 && fscanf(fw, "%d", &wait[wn]) == 1) wn++;
    fclose(fw);
    print_arr("Initial", wait, wn);

    int sh = insert_1d(wait, &wn, 32, 2, 999);
    printf("  Insert 999 at pos 2 -> shifts = %d\n", sh);
    print_arr("After insert", wait, wn);

    int del = -1;
    sh = delete_1d(wait, &wn, 1, &del);
    printf("  Delete pos 1 (val=%d) -> shifts = %d\n", del, sh);
    print_arr("After delete", wait, wn);

    int comps = 0;
    int idx = linear_search_1d(wait, wn, 105, &comps);
    printf("  Linear search for 105 -> index = %d, comparisons = %d\n", idx, comps);

    int sw = reverse_1d(wait, wn);
    printf("  In-place reverse -> swaps = %d\n", sw);
    print_arr("After reverse", wait, wn);

    /* Task 2: 2-D Cinema Seat Matrix (malloc-ed) */
    printf("\n[TASK 2] 2-D Seat Matrix (from seats.txt):\n");
    FILE *fs = fopen("seats.txt", "r");
    if (!fs) { printf("ERROR: cannot open seats.txt\n"); return 1; }
    int R = 0, C = 0;
    if (fscanf(fs, "%d %d", &R, &C) != 2) { fclose(fs); return 1; }
    int *seats = (int *)malloc((size_t)(R * C) * sizeof(int));
    for (int i = 0; i < R * C; i++) {
        if (fscanf(fs, "%d", &seats[i]) != 1) seats[i] = 0;
    }
    fclose(fs);

    printf("  Seat Matrix (%dx%d) & Row Totals:\n", R, C);
    for (int r = 0; r < R; r++) {
        int rsum = 0;
        printf("    Row %d: ", r);
        for (int c = 0; c < C; c++) {
            printf("%d ", seats[r * C + c]);
            rsum += seats[r * C + c];
        }
        printf("| total = %d\n", rsum);
    }
    printf("  Column Totals: ");
    for (int c = 0; c < C; c++) {
        int csum = 0;
        for (int r = 0; r < R; r++) csum += seats[r * C + c];
        printf("%d ", csum);
    }
    printf("\n  Transpose (%dx%d):\n", C, R);
    int *seatsT = (int *)malloc((size_t)(R * C) * sizeof(int));
    full_transpose(seats, R, C, seatsT);
    for (int c = 0; c < C; c++) {
        printf("    Row %d: ", c);
        for (int r = 0; r < R; r++) printf("%d ", seatsT[c * R + r]);
        printf("\n");
    }
    free(seats); free(seatsT);

    /* Task 4: Sparse fault grid */
    printf("\n[TASK 4] Sparse Matrix Triplet Representation (from grid.txt):\n");
    FILE *fg = fopen("grid.txt", "r");
    if (!fg) { printf("ERROR: cannot open grid.txt\n"); return 1; }
    int gr = 0, gc = 0;
    if (fscanf(fg, "%d %d", &gr, &gc) != 2) { fclose(fg); return 1; }
    Triplet trips[64];
    int nnz = 0;
    while (nnz < 64 && fscanf(fg, "%d %d %d", &trips[nnz].row, &trips[nnz].col, &trips[nnz].val) == 3) nnz++;
    fclose(fg);
    Triplet tripsT[64];
    sparse_transpose(trips, gr, gc, nnz, tripsT);

    printf("  Header: (%d, %d, %d)\n", gr, gc, nnz);
    printf("  Original Triplets      | Transposed Triplets\n");
    for (int i = 0; i < nnz; i++) {
        printf("  (%2d, %2d, %2d)           | (%2d, %2d, %2d)\n",
               trips[i].row, trips[i].col, trips[i].val,
               tripsT[i].row, tripsT[i].col, tripsT[i].val);
    }
    int *recon = (int *)calloc((size_t)(gr * gc), sizeof(int));
    for (int i = 0; i < nnz; i++) recon[trips[i].row * gc + trips[i].col] = trips[i].val;
    printf("  Reconstructed Full Matrix (%dx%d):\n", gr, gc);
    for (int r = 0; r < gr; r++) {
        printf("    ");
        for (int c = 0; c < gc; c++) printf("%2d ", recon[r * gc + c]);
        printf("\n");
    }
    free(recon);

    /* Task 9: 10 cells of 6x8 array (lower bounds 1) */
    printf("\n[TASK 9] Address Verification on 6x8 Array (1-based logical bounds, elem=4 bytes):\n");
    int real_arr[6][8];
    const int test_cells[10][2] = {
        {1,1}, {1,8}, {2,3}, {2,7}, {3,4}, {4,1}, {4,6}, {5,5}, {6,2}, {6,8}
    };
    size_t base_addr = (size_t)&real_arr[0][0];
    printf("+--------+------------------+------------------+--------+--------+\n");
    printf("| %-6s | %16s | %16s | %6s | %-6s |\n", "Cell", "loc_row Offset", "Actual Offset", "loc_col", "Match");
    printf("+--------+------------------+------------------+--------+--------+\n");
    for (int i = 0; i < 10; i++) {
        int r = test_cells[i][0], c = test_cells[i][1];
        size_t off_row = loc_row(base_addr, r, c, 1, 1, 8, sizeof(int)) - base_addr;
        size_t off_col = loc_col(base_addr, r, c, 1, 6, 1, sizeof(int)) - base_addr;
        size_t off_act = (size_t)((const char *)&real_arr[r - 1][c - 1] - (const char *)&real_arr[0][0]);
        printf("| (%d,%d)  | %16lu | %16lu | %6lu | %-6s |\n",
               r, c, (unsigned long)off_row, (unsigned long)off_act,
               (unsigned long)off_col, (off_row == off_act) ? "YES" : "NO");
    }
    printf("+--------+------------------+------------------+--------+--------+\n");

    /* Task 10: Insertion shifts for n=1000 and 10000 */
    printf("\n[TASK 10] 1-D Insertion Shifts vs Formula (n - pos):\n");
    const int ns[] = {1000, 10000};
    printf("+-------+----------+----------+----------+--------+\n");
    printf("| %5s | %-8s | %8s | %8s | %-6s |\n", "n", "Position", "Measured", "Formula", "Match");
    printf("+-------+----------+----------+----------+--------+\n");
    for (int k = 0; k < 2; k++) {
        int n = ns[k];
        int pos[3] = {0, n / 2, n};
        const char *lbl[3] = {"Index 0", "Middle", "End"};
        for (int p = 0; p < 3; p++) {
            int *arr = (int *)malloc((size_t)(n + 1) * sizeof(int));
            int cur = n;
            for (int i = 0; i < n; i++) arr[i] = i;
            int got = insert_1d(arr, &cur, n + 1, pos[p], 42);
            int exp = n - pos[p];
            printf("| %5d | %-8s | %8d | %8d | %-6s |\n", n, lbl[p], got, exp, got == exp ? "YES" : "NO");
            free(arr);
        }
    }
    printf("+-------+----------+----------+----------+--------+\n");

    /* Task 11: 4096 x 4096 row-major vs col-major traversal (5 runs) */
    printf("\n[TASK 11] 4096x4096 int Array Traversal (64 MB, 5 runs each):\n");
    const int N = 4096;
    int *big = (int *)malloc((size_t)N * (size_t)N * sizeof(int));
    if (big) {
        for (int i = 0; i < N * N; i += 64) big[i] = 1;
        volatile long long sink = 0;
        double sum_rm = 0.0, sum_cm = 0.0;
        printf("  Row-major runs (ms): ");
        for (int r = 0; r < 5; r++) {
            long long s = 0;
            clock_t t0 = clock();
            for (int i = 0; i < N; i++)
                for (int j = 0; j < N; j++)
                    s += big[i * N + j];
            clock_t t1 = clock();
            double ms = ((double)(t1 - t0) / CLOCKS_PER_SEC) * 1000.0;
            sum_rm += ms;
            sink += s;
            printf("%.2f%s", ms, r < 4 ? ", " : "\n");
        }
        printf("  Col-major runs (ms): ");
        for (int r = 0; r < 5; r++) {
            long long s = 0;
            clock_t t0 = clock();
            for (int j = 0; j < N; j++)
                for (int i = 0; i < N; i++)
                    s += big[i * N + j];
            clock_t t1 = clock();
            double ms = ((double)(t1 - t0) / CLOCKS_PER_SEC) * 1000.0;
            sum_cm += ms;
            sink += s;
            printf("%.2f%s", ms, r < 4 ? ", " : "\n");
        }
        printf("  Mean Row-Major = %.2f ms | Mean Col-Major = %.2f ms | Slowdown = %.2fx\n",
               sum_rm / 5.0, sum_cm / 5.0, (sum_rm > 0.0) ? (sum_cm / sum_rm) : 0.0);
        (void)sink;
        free(big);
    }

    /* Task 12: 100x100 grid with 1%, 5%, 10%, 30%, 40% non-zeros */
    printf("\n[TASK 12] 100x100 Sparse vs Full Matrix (sizeof(int)=%lu, sizeof(Triplet)=%lu):\n",
           (unsigned long)sizeof(int), (unsigned long)sizeof(Triplet));
    printf("+---------+-----+------------+--------------+-----------------+-----------------+--------------+\n");
    printf("| %-7s | %3s | %10s | %12s | %15s | %15s | %-12s |\n",
           "Density", "nnz", "Full Bytes", "Triplet B*", "Full Tr (us)", "Trip Tr (us)", "Smaller");
    printf("+---------+-----+------------+--------------+-----------------+-----------------+--------------+\n");
    const int pcts[] = {1, 5, 10, 30, 40};
    const int G = 100;
    size_t full_bytes = (size_t)G * (size_t)G * sizeof(int);
    srand(42);
    for (int p = 0; p < 5; p++) {
        int nnz_t = (G * G * pcts[p]) / 100;
        int *full = (int *)calloc((size_t)(G * G), sizeof(int));
        int *fullT = (int *)malloc(full_bytes);
        Triplet *tr = (Triplet *)malloc((size_t)nnz_t * sizeof(Triplet));
        Triplet *trT = (Triplet *)malloc((size_t)nnz_t * sizeof(Triplet));
        int placed = 0;
        while (placed < nnz_t) {
            int rr = rand() % G, cc = rand() % G;
            if (full[rr * G + cc] == 0) {
                full[rr * G + cc] = 1 + (placed % 9);
                placed++;
            }
        }
        int ti = 0;
        for (int r = 0; r < G; r++)
            for (int c = 0; c < G; c++)
                if (full[r * G + c] != 0) {
                    tr[ti].row = r; tr[ti].col = c; tr[ti].val = full[r * G + c];
                    ti++;
                }
        size_t trip_bytes = (size_t)(nnz_t + 1) * sizeof(Triplet);
        const int reps = 500;
        clock_t t0 = clock();
        for (int r = 0; r < reps; r++) full_transpose(full, G, G, fullT);
        clock_t t1 = clock();
        double full_us = ((double)(t1 - t0) / CLOCKS_PER_SEC) * 1e6 / reps;

        t0 = clock();
        for (int r = 0; r < reps; r++) sparse_transpose(tr, G, G, nnz_t, trT);
        t1 = clock();
        double trip_us = ((double)(t1 - t0) / CLOCKS_PER_SEC) * 1e6 / reps;

        printf("| %5d%%  | %4d| %10lu | %12lu | %15.2f | %15.2f | %-12s |\n",
               pcts[p], nnz_t, (unsigned long)full_bytes, (unsigned long)trip_bytes,
               full_us, trip_us, (trip_bytes < full_bytes) ? "Triplet" : "Full");
        free(full); free(fullT); free(tr); free(trT);
    }
    printf("+---------+-----+------------+--------------+-----------------+-----------------+--------------+\n");
    printf("  *Triplet Bytes = (nnz + 1) * sizeof(Triplet) including header triplet. Break-even: 3*(nnz+1) < 10000 => nnz < 3333 (33.33%%).\n");

    return 0;
}
