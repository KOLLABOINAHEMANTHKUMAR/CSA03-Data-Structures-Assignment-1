#include "queue.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

static void run_ops_file(const char *path) {
    FILE *fp = fopen(path, "r");
    if (!fp) {
        printf("ERROR: cannot open %s\n", path);
        return;
    }
    Queue *q = q_create();
    char line[64];
    int step = 0;

    printf("+------+----------+--------------------+-------+------+------+\n");
    printf("| %-4s | %-8s | %-18s | %5s | %4s | %4s |\n",
           "Step", "Command", "Result", "Front", "Rear", "Size");
    printf("+------+----------+--------------------+-------+------+------+\n");

    while (fgets(line, sizeof(line), fp)) {
        char cmd[16];
        int val = 0;
        int n = sscanf(line, "%15s %d", cmd, &val);
        if (n < 1) continue;
        step++;

        char res[32];
        if (strcmp(cmd, "ENQ") == 0 && n == 2) {
            QueueStatus st = q_enqueue(q, val);
            if (st == Q_OK) snprintf(res, sizeof(res), "ENQ %d OK", val);
            else if (st == Q_FULL) snprintf(res, sizeof(res), "QUEUE FULL");
            else snprintf(res, sizeof(res), "ERROR");
            char cmdbuf[16];
            snprintf(cmdbuf, sizeof(cmdbuf), "ENQ %d", val);
            printf("| %4d | %-8s | %-18s | %5d | %4d | %4d |\n",
                   step, cmdbuf, res, q_front_index(q), q_rear_index(q), q_size(q));
        } else if (strcmp(cmd, "DEQ") == 0) {
            int tok = -1;
            QueueStatus st = q_dequeue(q, &tok);
            if (st == Q_OK) snprintf(res, sizeof(res), "DEQ -> %d", tok);
            else snprintf(res, sizeof(res), "QUEUE EMPTY");
            printf("| %4d | %-8s | %-18s | %5d | %4d | %4d |\n",
                   step, "DEQ", res, q_front_index(q), q_rear_index(q), q_size(q));
        } else if (strcmp(cmd, "FRONT") == 0) {
            int tok = -1;
            QueueStatus st = q_front(q, &tok);
            if (st == Q_OK) snprintf(res, sizeof(res), "FRONT -> %d", tok);
            else snprintf(res, sizeof(res), "QUEUE EMPTY");
            printf("| %4d | %-8s | %-18s | %5d | %4d | %4d |\n",
                   step, "FRONT", res, q_front_index(q), q_rear_index(q), q_size(q));
        } else if (strcmp(cmd, "SIZE") == 0) {
            snprintf(res, sizeof(res), "SIZE -> %d", q_size(q));
            printf("| %4d | %-8s | %-18s | %5d | %4d | %4d |\n",
                   step, "SIZE", res, q_front_index(q), q_rear_index(q), q_size(q));
        }
    }
    printf("+------+----------+--------------------+-------+------+------+\n");
    q_destroy(q);
    fclose(fp);
}

static void test_axioms(void) {
    printf("\n[TASK 5] Checking ADT Axioms:\n");
    Queue *q = q_create();
    int a1 = q_is_empty(q);
    printf("  A1 IsEmpty(Create()) == 1 : %s\n", a1 ? "PASS" : "FAIL");

    q_enqueue(q, 42);
    int front_val = -1;
    q_front(q, &front_val);
    printf("  A2 Front(Enqueue(Create(), 42)) == 42 : %s (got %d)\n",
           front_val == 42 ? "PASS" : "FAIL", front_val);

    int s_before = q_size(q);
    int s_after = s_before;
    if (!q_is_full(q)) {
        q_enqueue(q, 99);
        s_after = q_size(q);
        printf("  A3 Size(Enqueue(Q, 99)) == Size(Q) + 1 : %s (%d -> %d)\n",
               (s_after == s_before + 1) ? "PASS" : "FAIL", s_before, s_after);
    } else {
        printf("  A3 skipped (capacity == 1, queue full)\n");
    }
    q_destroy(q);

    q = q_create();
    int out = -1;
    q_enqueue(q, 77);
    q_dequeue(q, &out);
    printf("  A4 Dequeue(Enqueue(Create(), 77)) == 77 & Empty : %s (out=%d, empty=%d)\n",
           (out == 77 && q_is_empty(q)) ? "PASS" : "FAIL", out, q_is_empty(q));
    q_destroy(q);
}

static void test_edge_cases(void) {
    printf("\n[TASK 10] Edge Cases (Capacity=%d):\n", QUEUE_CAPACITY);
    Queue *q = q_create();
    int out = -1;
    printf("  Dequeue on empty: status=%d (%s)\n",
           q_dequeue(q, &out), q_dequeue(q, &out) == Q_EMPTY ? "Q_EMPTY" : "OTHER");

    int ok_count = 0, full_count = 0;
    for (int i = 1; i <= QUEUE_CAPACITY + 2; i++) {
        QueueStatus st = q_enqueue(q, i * 10);
        if (st == Q_OK) ok_count++;
        else if (st == Q_FULL) full_count++;
    }
    printf("  Enqueue %d items into cap %d: ok=%d, full=%d\n",
           QUEUE_CAPACITY + 2, QUEUE_CAPACITY, ok_count, full_count);

    /* Wrap-around after N dequeues */
    for (int i = 0; i < QUEUE_CAPACITY; i++) q_dequeue(q, &out);
    QueueStatus wr = q_enqueue(q, 999);
    printf("  After %d dequeues, Enq 999: status=%s, front=%d, rear=%d, size=%d\n",
           QUEUE_CAPACITY, wr == Q_OK ? "Q_OK" : "FAIL",
           q_front_index(q), q_rear_index(q), q_size(q));
    q_destroy(q);
}

#ifndef SKIP_BENCH
static void benchmark(void) {
    printf("\n[TASK 11] Timing Enqueue-Dequeue Pairs (clock(), 5 runs each):\n");
    const int pairs[] = {100000, 1000000};
    const int runs = 5;
    for (int p = 0; p < 2; p++) {
        int count = pairs[p];
        double sum_ms = 0.0;
        printf("  %s | %d pairs: ", q_impl_name(), count);
        for (int r = 0; r < runs; r++) {
            Queue *q = q_create();
            int out = 0;
            clock_t t0 = clock();
            for (int i = 0; i < count; i++) {
                q_enqueue(q, i);
                q_dequeue(q, &out);
            }
            clock_t t1 = clock();
            double ms = ((double)(t1 - t0) / CLOCKS_PER_SEC) * 1000.0;
            sum_ms += ms;
            printf("%.2f ms%s", ms, (r < runs - 1) ? ", " : "");
            q_destroy(q);
        }
        printf(" | Mean = %.2f ms\n", sum_ms / runs);
    }
}
#endif

int main(void) {
    printf("============================================================\n");
    printf("Q2: Hospital OPD Token Queue | %s | CAP=%d\n", q_impl_name(), QUEUE_CAPACITY);
    printf("============================================================\n");

    printf("\n[TASK 9] Executing 11-operation ops.txt:\n");
    run_ops_file("ops.txt");

    test_axioms();
    test_edge_cases();

#ifndef SKIP_BENCH
    benchmark();
    printf("\n[TASK 12] Memory for 1,000 waiting tokens (%s):\n", q_impl_name());
    printf("  sizeof(int) = %lu, sizeof(void*) = %lu -> total = %lu bytes\n",
           (unsigned long)sizeof(int), (unsigned long)sizeof(void *),
           (unsigned long)q_memory_for_tokens(1000));
#endif
    return 0;
}
