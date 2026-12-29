#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stddef.h>
#include <time.h>

#define MAX_NAME 30
#define MAX_LINE 256
#define MAX_STUDENTS 10005

/* Original MealRecord (Task 1) */
typedef struct {
    int id;
    char name[MAX_NAME];
    char meal;
    int qty;
    double rate;
} MealRecord;

/* Reordering 1: descending alignment (Task 12) */
typedef struct {
    double rate;
    int id;
    int qty;
    char name[MAX_NAME];
    char meal;
} MealRecord_Order1;

/* Reordering 2: worst-case interleaved padding (Task 12) */
typedef struct {
    char meal;
    double rate;
    char name[MAX_NAME];
    int id;
    int qty;
} MealRecord_Order2;

/* Reordering 3: char + int + char + double + name (Task 12) */
typedef struct {
    char meal;
    int id;
    char name[MAX_NAME];
    double rate;
    int qty;
} MealRecord_Order3;

typedef struct {
    int id;
    char name[MAX_NAME];
    double total;
} StudentBill;

static int parse_mess_line(const char *line, int line_no, MealRecord *out, int verbose) {
    char raw_name[128];
    char meal_str[16];
    int id, qty;
    double rate;
    int fields;

    /* Skip blank/whitespace lines */
    const char *p = line;
    while (*p == ' ' || *p == '\t' || *p == '\r' || *p == '\n') p++;
    if (*p == '\0') return -1; /* ignore blank */

    fields = sscanf(line, "%d %127s %15s %d %lf", &id, raw_name, meal_str, &qty, &rate);
    if (fields != 5) {
        if (verbose) {
            printf("  [REJECTED] Line %d: missing/invalid fields (got %d/5) -> %s",
                   line_no, fields, line);
            if (line[strlen(line) - 1] != '\n') printf("\n");
        }
        return 0;
    }
    if (strlen(meal_str) != 1 || (meal_str[0] != 'B' && meal_str[0] != 'L' && meal_str[0] != 'D')) {
        if (verbose) {
            printf("  [REJECTED] Line %d: invalid meal type '%s' (expected B/L/D)\n",
                   line_no, meal_str);
        }
        return 0;
    }
    if (qty <= 0) {
        if (verbose) {
            printf("  [REJECTED] Line %d: invalid quantity %d (must be > 0)\n", line_no, qty);
        }
        return 0;
    }
    if (rate < 0.0) {
        if (verbose) {
            printf("  [REJECTED] Line %d: negative rate %.2f (must be >= 0)\n", line_no, rate);
        }
        return 0;
    }
    if (strlen(raw_name) >= MAX_NAME) {
        if (verbose) {
            printf("  [WARNING]  Line %d: name length %lu truncated to %d chars\n",
                   line_no, (unsigned long)strlen(raw_name), MAX_NAME - 1);
        }
    }

    out->id = id;
    strncpy(out->name, raw_name, MAX_NAME - 1);
    out->name[MAX_NAME - 1] = '\0';
    out->meal = meal_str[0];
    out->qty = qty;
    out->rate = rate;
    return 1;
}

static int load_records(const char *path, MealRecord **arr_out, int *rejected_out, int verbose) {
    FILE *fp = fopen(path, "r");
    if (!fp) {
        printf("  [ERROR] Cannot open file: %s\n", path);
        *arr_out = NULL;
        *rejected_out = 0;
        return -1;
    }

    int cap = 64, count = 0, rejected = 0, line_no = 0;
    MealRecord *arr = (MealRecord *)malloc((size_t)cap * sizeof(MealRecord));
    if (!arr) {
        fclose(fp);
        return -1;
    }

    char line[MAX_LINE];
    while (fgets(line, sizeof(line), fp)) {
        line_no++;
        MealRecord r;
        int st = parse_mess_line(line, line_no, &r, verbose);
        if (st == 1) {
            if (count == cap) {
                cap *= 2;
                MealRecord *tmp = (MealRecord *)realloc(arr, (size_t)cap * sizeof(MealRecord));
                if (!tmp) { free(arr); fclose(fp); return -1; }
                arr = tmp;
            }
            arr[count++] = r;
        } else if (st == 0) {
            rejected++;
        }
    }

    fclose(fp);
    *arr_out = arr;
    *rejected_out = rejected;
    return count;
}

/* Task 2: print raw records */
static void print_raw_records(const MealRecord *arr, int n) {
    printf("+------+--------------------+------+-----+----------+\n");
    printf("| %-4s | %-18s | %-4s | %3s | %8s |\n", "ID", "Name", "Meal", "Qty", "Rate");
    printf("+------+--------------------+------+-----+----------+\n");
    for (int i = 0; i < n; i++) {
        printf("| %-4d | %-18s |  %c   | %3d | %8.2f |\n",
               arr[i].id, arr[i].name, arr[i].meal, arr[i].qty, arr[i].rate);
    }
    printf("+------+--------------------+------+-----+----------+\n");
}

/* Task 2: compute bills using Array of Structures (AoS) */
static double compute_bills_aos(const MealRecord *arr, int n,
                                double *student_totals, int max_id,
                                int *highest_id, double *highest_bill) {
    double grand_total = 0.0;
    for (int i = 0; i <= max_id; i++) student_totals[i] = 0.0;
    for (int i = 0; i < n; i++) {
        double cost = arr[i].qty * arr[i].rate;
        grand_total += cost;
        if (arr[i].id >= 0 && arr[i].id <= max_id) {
            student_totals[arr[i].id] += cost;
        }
    }
    *highest_id = -1;
    *highest_bill = -1.0;
    for (int i = 0; i <= max_id; i++) {
        if (student_totals[i] > *highest_bill) {
            *highest_bill = student_totals[i];
            *highest_id = i;
        }
    }
    return grand_total;
}

/* Task 3: compute bills using Parallel Arrays / Struct of Arrays (SoA) */
static double compute_bills_soa(const int *ids, const int *qty, const double *rate, int n,
                                double *student_totals, int max_id,
                                int *highest_id, double *highest_bill) {
    double grand_total = 0.0;
    for (int i = 0; i <= max_id; i++) student_totals[i] = 0.0;
    for (int i = 0; i < n; i++) {
        double cost = qty[i] * rate[i];
        grand_total += cost;
        if (ids[i] >= 0 && ids[i] <= max_id) {
            student_totals[ids[i]] += cost;
        }
    }
    *highest_id = -1;
    *highest_bill = -1.0;
    for (int i = 0; i <= max_id; i++) {
        if (student_totals[i] > *highest_bill) {
            *highest_bill = student_totals[i];
            *highest_id = i;
        }
    }
    return grand_total;
}

static void generate_mess_file(const char *path, int n) {
    FILE *fp = fopen(path, "w");
    if (!fp) return;
    const char *names[] = {"Arun", "Priya", "Karthik", "Divya", "Vikram",
                           "Sneha", "Meena", "Rohan", "Kavya", "Sanjay"};
    const char meals[] = {'B', 'L', 'D'};
    const double rates[] = {45.0, 80.5, 75.0};
    for (int i = 0; i < n; i++) {
        int id = 101 + (i % 50);
        int m = i % 3;
        int q = 1 + (i % 3);
        fprintf(fp, "%d %s %c %d %.2f\n", id, names[i % 10], meals[m], q, rates[m]);
    }
    fclose(fp);
}

static void run_edge_case(const char *label, const char *filename, const char *content) {
    FILE *fp = fopen(filename, "w");
    if (fp) {
        fputs(content, fp);
        fclose(fp);
    }
    printf("\n--- Edge Case: %s ---\n", label);
    MealRecord *arr = NULL;
    int rejected = 0;
    int n = load_records(filename, &arr, &rejected, 1);
    printf("  Result: valid_records=%d, rejected_lines=%d\n", n, rejected);
    if (n > 0) {
        printf("  Stored sample: id=%d, name='%s' (len=%lu), meal=%c, qty=%d, rate=%.2f\n",
               arr[0].id, arr[0].name, (unsigned long)strlen(arr[0].name),
               arr[0].meal, arr[0].qty, arr[0].rate);
    }
    free(arr);
}

int main(void) {
    printf("============================================================\n");
    printf("Q1: Data, Data Objects and Data Structures - Hostel Mess\n");
    printf("============================================================\n");

    /* Task 4: sizeof and offsetof */
    printf("\n[TASK 4] Primitive Sizes & MealRecord Offsets:\n");
    printf("  sizeof(char)       = %lu bytes\n", (unsigned long)sizeof(char));
    printf("  sizeof(int)        = %lu bytes\n", (unsigned long)sizeof(int));
    printf("  sizeof(float)      = %lu bytes\n", (unsigned long)sizeof(float));
    printf("  sizeof(double)     = %lu bytes\n", (unsigned long)sizeof(double));
    printf("  sizeof(MealRecord) = %lu bytes\n", (unsigned long)sizeof(MealRecord));
    printf("  offsetof(id)       = %lu\n", (unsigned long)offsetof(MealRecord, id));
    printf("  offsetof(name)     = %lu\n", (unsigned long)offsetof(MealRecord, name));
    printf("  offsetof(meal)     = %lu\n", (unsigned long)offsetof(MealRecord, meal));
    printf("  offsetof(qty)      = %lu\n", (unsigned long)offsetof(MealRecord, qty));
    printf("  offsetof(rate)     = %lu\n", (unsigned long)offsetof(MealRecord, rate));
    printf("  Sum of raw fields  = %lu bytes (padding = %lu bytes)\n",
           (unsigned long)(sizeof(int) + MAX_NAME + sizeof(char) + sizeof(int) + sizeof(double)),
           (unsigned long)(sizeof(MealRecord) - (sizeof(int) + MAX_NAME + sizeof(char) + sizeof(int) + sizeof(double))));

    /* Tasks 1, 2, 3 on mess.txt */
    printf("\n[TASK 1 & 2] Reading mess.txt into Array of Structures:\n");
    MealRecord *records = NULL;
    int rejected = 0;
    int n = load_records("mess.txt", &records, &rejected, 1);
    printf("  Records read: %d | Rejected lines: %d\n\n", n, rejected);
    print_raw_records(records, n);

    double totals_aos[200], totals_soa[200];
    int hi_aos = -1, hi_soa = -1;
    double hb_aos = 0.0, hb_soa = 0.0;
    double grand_aos = compute_bills_aos(records, n, totals_aos, 199, &hi_aos, &hb_aos);

    /* Find student names for display */
    printf("\n[TASK 2] Student Total Bills (Information derived from Data):\n");
    printf("+------+--------------------+------------+\n");
    printf("| %-4s | %-18s | %10s |\n", "ID", "Name", "Total Bill");
    printf("+------+--------------------+------------+\n");
    for (int id = 100; id < 200; id++) {
        if (totals_aos[id] > 0.0) {
            const char *sname = "?";
            for (int i = 0; i < n; i++) {
                if (records[i].id == id) { sname = records[i].name; break; }
            }
            printf("| %-4d | %-18s | %10.2f |\n", id, sname, totals_aos[id]);
        }
    }
    printf("+------+--------------------+------------+\n");
    printf("  Grand Total (AoS): Rs. %.2f\n", grand_aos);
    printf("  Highest-bill student: ID %d (Rs. %.2f)\n", hi_aos, hb_aos);

    /* Task 3: Parallel arrays */
    int *ids = (int *)malloc((size_t)n * sizeof(int));
    int *qty = (int *)malloc((size_t)n * sizeof(int));
    double *rate = (double *)malloc((size_t)n * sizeof(double));
    for (int i = 0; i < n; i++) {
        ids[i] = records[i].id;
        qty[i] = records[i].qty;
        rate[i] = records[i].rate;
    }
    double grand_soa = compute_bills_soa(ids, qty, rate, n, totals_soa, 199, &hi_soa, &hb_soa);
    printf("\n[TASK 3] Parallel Arrays Verification:\n");
    printf("  Grand Total (SoA): Rs. %.2f | Highest-bill: ID %d (Rs. %.2f) | Match=%s\n",
           grand_soa, hi_soa, hb_soa, (grand_aos == grand_soa && hi_aos == hi_soa) ? "YES" : "NO");
    free(ids); free(qty); free(rate); free(records);

    /* Task 9: 10, 1000, 10000 records table */
    printf("\n[TASK 9] File Scaling & Memory Comparison:\n");
    generate_mess_file("mess_10.txt", 10);
    generate_mess_file("mess_1000.txt", 1000);
    generate_mess_file("mess_10000.txt", 10000);
    const char *files[] = {"mess_10.txt", "mess_1000.txt", "mess_10000.txt"};
    printf("+----------------+--------------+----------+----------------+------------------+\n");
    printf("| %-14s | %12s | %8s | %14s | %16s |\n",
           "File", "Records Read", "Rejected", "AoS Bytes", "Parallel Bytes*");
    printf("+----------------+--------------+----------+----------------+------------------+\n");
    for (int f = 0; f < 3; f++) {
        MealRecord *tmp = NULL;
        int rej = 0;
        int cnt = load_records(files[f], &tmp, &rej, 0);
        unsigned long aos_bytes = (unsigned long)cnt * (unsigned long)sizeof(MealRecord);
        /* Task 3 parallel arrays store ids[], qty[], rate[] */
        unsigned long soa_bytes = (unsigned long)cnt * (unsigned long)(sizeof(int) + sizeof(int) + sizeof(double));
        unsigned long soa_full = (unsigned long)cnt * (unsigned long)(sizeof(int) + MAX_NAME + sizeof(char) + sizeof(int) + sizeof(double));
        printf("| %-14s | %12d | %8d | %14lu | %7lu (%6lu) |\n",
               files[f], cnt, rej, aos_bytes, soa_bytes, soa_full);
        free(tmp);
    }
    printf("+----------------+--------------+----------+----------------+------------------+\n");
    printf("  *Parallel Bytes = ids[]+qty[]+rate[] (16 B/rec); in parentheses includes name[]+meal[] (47 B/rec, 0 padding).\n");

    /* Task 10: Edge cases */
    printf("\n[TASK 10] Edge Case Tests:\n");
    run_edge_case("Empty file", "edge_empty.txt", "");
    run_edge_case("Missing field", "edge_missing.txt", "201 Raju L 2\n");
    run_edge_case("Quantity 0", "edge_qty0.txt", "202 Ravi D 0 75.00\n");
    run_edge_case("Negative rate", "edge_negrate.txt", "203 Bala B 1 -30.00\n");
    run_edge_case("40-character name", "edge_longname.txt",
                  "204 AAAAAAAAAABBBBBBBBBBCCCCCCCCCCDDDDDDDDDD L 1 80.50\n");

    /* Task 11: Timing AoS vs SoA over 1000, 10000, 100000 (averaged over 20 runs) */
    printf("\n[TASK 11] Timing Bill Computation (clock(), 20 runs each, scaled x200 inner repeats for measurable precision):\n");
    const int sizes[] = {1000, 10000, 100000};
    const int runs = 20;
    const int inner = 200;
    volatile double sink = 0.0;
    printf("+-----------+--------------------+--------------------+--------------+\n");
    printf("| %9s | %18s | %18s | %12s |\n",
           "Records", "AoS Avg (us/run)", "SoA Avg (us/run)", "Speedup SoA");
    printf("+-----------+--------------------+--------------------+--------------+\n");
    for (int s = 0; s < 3; s++) {
        int sz = sizes[s];
        MealRecord *aos = (MealRecord *)malloc((size_t)sz * sizeof(MealRecord));
        int *p_id = (int *)malloc((size_t)sz * sizeof(int));
        int *p_qty = (int *)malloc((size_t)sz * sizeof(int));
        double *p_rate = (double *)malloc((size_t)sz * sizeof(double));
        double st[200];
        for (int i = 0; i < sz; i++) {
            aos[i].id = 101 + (i % 50);
            strcpy(aos[i].name, "Student");
            aos[i].meal = 'L';
            aos[i].qty = 1 + (i % 3);
            aos[i].rate = 45.0 + (i % 3) * 17.5;
            p_id[i] = aos[i].id;
            p_qty[i] = aos[i].qty;
            p_rate[i] = aos[i].rate;
        }
        int hi = 0; double hb = 0.0;
        double sum_aos = 0.0, sum_soa = 0.0;
        int rep = (sz == 100000) ? 20 : inner;
        for (int r = 0; r < runs; r++) {
            clock_t t0 = clock();
            for (int k = 0; k < rep; k++) {
                sink += compute_bills_aos(aos, sz, st, 199, &hi, &hb);
            }
            clock_t t1 = clock();
            sum_aos += ((double)(t1 - t0) / CLOCKS_PER_SEC) * 1e6 / rep;

            t0 = clock();
            for (int k = 0; k < rep; k++) {
                sink += compute_bills_soa(p_id, p_qty, p_rate, sz, st, 199, &hi, &hb);
            }
            t1 = clock();
            sum_soa += ((double)(t1 - t0) / CLOCKS_PER_SEC) * 1e6 / rep;
        }
        double avg_aos = sum_aos / runs;
        double avg_soa = sum_soa / runs;
        printf("| %9d | %18.2f | %18.2f | %11.2fx |\n",
               sz, avg_aos, avg_soa, (avg_soa > 0.0) ? avg_aos / avg_soa : 0.0);
        free(aos); free(p_id); free(p_qty); free(p_rate);
    }
    printf("+-----------+--------------------+--------------------+--------------+\n");
    (void)sink;

    /* Task 12: 3 reorderings */
    printf("\n[TASK 12] Struct Member Reordering & Padding Analysis:\n");
    printf("+-----------------------------------+---------+----------+-----------+\n");
    printf("| %-33s | %7s | %8s | %9s |\n", "Member Order", "Raw Sum", "sizeof()", "Padding");
    printf("+-----------------------------------+---------+----------+-----------+\n");
    printf("| %-33s | %7d | %8lu | %9lu |\n",
           "Orig: id,name[30],meal,qty,rate", 47,
           (unsigned long)sizeof(MealRecord), (unsigned long)(sizeof(MealRecord) - 47));
    printf("| %-33s | %7d | %8lu | %9lu |\n",
           "Order1: rate,id,qty,name[30],meal", 47,
           (unsigned long)sizeof(MealRecord_Order1), (unsigned long)(sizeof(MealRecord_Order1) - 47));
    printf("| %-33s | %7d | %8lu | %9lu |\n",
           "Order2: meal,rate,name[30],id,qty", 47,
           (unsigned long)sizeof(MealRecord_Order2), (unsigned long)(sizeof(MealRecord_Order2) - 47));
    printf("| %-33s | %7d | %8lu | %9lu |\n",
           "Order3: meal,id,name[30],rate,qty", 47,
           (unsigned long)sizeof(MealRecord_Order3), (unsigned long)(sizeof(MealRecord_Order3) - 47));
    printf("+-----------------------------------+---------+----------+-----------+\n");
    printf("  Offsets in Order1: rate=%lu, id=%lu, qty=%lu, name=%lu, meal=%lu\n",
           (unsigned long)offsetof(MealRecord_Order1, rate),
           (unsigned long)offsetof(MealRecord_Order1, id),
           (unsigned long)offsetof(MealRecord_Order1, qty),
           (unsigned long)offsetof(MealRecord_Order1, name),
           (unsigned long)offsetof(MealRecord_Order1, meal));
    printf("  Offsets in Order2: meal=%lu, rate=%lu, name=%lu, id=%lu, qty=%lu\n",
           (unsigned long)offsetof(MealRecord_Order2, meal),
           (unsigned long)offsetof(MealRecord_Order2, rate),
           (unsigned long)offsetof(MealRecord_Order2, name),
           (unsigned long)offsetof(MealRecord_Order2, id),
           (unsigned long)offsetof(MealRecord_Order2, qty));
    printf("  Offsets in Order3: meal=%lu, id=%lu, name=%lu, rate=%lu, qty=%lu\n",
           (unsigned long)offsetof(MealRecord_Order3, meal),
           (unsigned long)offsetof(MealRecord_Order3, id),
           (unsigned long)offsetof(MealRecord_Order3, name),
           (unsigned long)offsetof(MealRecord_Order3, rate),
           (unsigned long)offsetof(MealRecord_Order3, qty));

    return 0;
}
