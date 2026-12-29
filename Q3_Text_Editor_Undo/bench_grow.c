#include "stack.h"
#include <stdio.h>
#include <time.h>

extern void st_reset_stats(void);
extern long st_get_reallocs(void);
extern double st_get_copied(void);

int main(void) {
    const int N = 100000;
    const int runs = 5;
    double sum_ms = 0.0;
    long reallocs = 0;
    double copied = 0.0;

    for (int r = 0; r < runs; r++) {
        st_reset_stats();
        Stack *s = st_create();
        clock_t t0 = clock();
        for (int i = 0; i < N; i++) {
            st_push(s, i);
        }
        clock_t t1 = clock();
        sum_ms += ((double)(t1 - t0) / CLOCKS_PER_SEC) * 1000.0;
        reallocs = st_get_reallocs();
        copied = st_get_copied();
        st_destroy(s);
    }

#ifdef GROW_FIXED10
    const char *policy = "Fixed +10 growth";
#else
    const char *policy = "Doubling (2x) growth";
#endif
    printf("%-22s | N=%d | reallocs=%5ld | total_copied=%10.0f | avg_time=%.3f ms\n",
           policy, N, reallocs, copied, sum_ms / runs);
    return 0;
}
