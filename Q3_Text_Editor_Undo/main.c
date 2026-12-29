#include "stack.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#ifdef TRACK_MEM
extern void st_mem_report(void);
#endif

int main(void) {
    FILE *fp = fopen("edits.txt", "r");
    if (!fp) {
        printf("ERROR: cannot open edits.txt\n");
        return 1;
    }

    Stack *s = st_create();
    char line[64];
    long pushes = 0;
    long pops_ok = 0;
    long pops_empty = 0;
    long lines = 0;

    printf("Replaying edits.txt (reporting every 1,000 actions):\n");
    printf("+---------+---------+----------+\n");
    printf("| %7s | %7s | %8s |\n", "Action#", "Size", "Top");
    printf("+---------+---------+----------+\n");

    while (fgets(line, sizeof(line), fp)) {
        char cmd[16];
        int val = 0;
        if (sscanf(line, "%15s %d", cmd, &val) == 2 && strcmp(cmd, "U") == 0) {
            for (int k = 0; k < val; k++) {
                int popped = 0;
                if (st_pop(s, &popped) == ST_OK) pops_ok++;
                else pops_empty++;
            }
        } else if (sscanf(line, "%d", &val) == 1) {
            if (st_push(s, val) == ST_OK) pushes++;
        } else {
            continue;
        }
        lines++;
        if (lines % 1000 == 0) {
            int top_val = -1;
            if (st_peek(s, &top_val) != ST_OK) top_val = -1;
            printf("| %7ld | %7d | %8d |\n", lines, st_size(s), top_val);
        }
    }
    fclose(fp);

    printf("+---------+---------+----------+\n");
    printf("Summary:\n");
    printf("  Total lines processed : %ld\n", lines);
    printf("  Total pushes          : %ld\n", pushes);
    printf("  Successful pops       : %ld\n", pops_ok);
    printf("  Empty-stack pop tries : %ld\n", pops_empty);
    printf("  Final stack size      : %d\n", st_size(s));
    printf("  Check (pushes - pops) : %ld -> %s\n",
           pushes - pops_ok,
           (st_size(s) == (int)(pushes - pops_ok)) ? "VERIFIED" : "MISMATCH");

#ifndef OMIT_DESTROY
    st_destroy(s);
#else
    (void)s;
    printf("  [NOTE] st_destroy() intentionally omitted for Task 10 leak test.\n");
#endif

#ifdef TRACK_MEM
    st_mem_report();
#endif
    return 0;
}
