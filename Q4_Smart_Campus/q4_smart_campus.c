#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <limits.h>
#include <float.h>
#include <time.h>

#define MAX_BUILDINGS 8
#define MAX_DEPTS 8

typedef struct Node {
    int val;
    char name[32];
    struct Node *next;
} Node;

/* Task 4: array insert returning shift count */
static int array_insert(int *arr, int *n, int cap, int pos, int val) {
    if (*n >= cap || pos < 0 || pos > *n) return -1;
    int shifts = 0;
    for (int i = *n; i > pos; i--) {
        arr[i] = arr[i - 1];
        shifts++;
    }
    arr[pos] = val;
    (*n)++;
    return shifts;
}

/* Task 4: linked-list insert returning hop count */
static int list_insert(Node **head, int pos, int val) {
    Node *node = (Node *)malloc(sizeof(Node));
    if (!node) return -1;
    node->val = val;
    node->name[0] = '\0';
    if (pos == 0 || *head == NULL) {
        node->next = *head;
        *head = node;
        return 0;
    }
    Node *cur = *head;
    int hops = 0;
    for (int i = 0; i < pos - 1 && cur->next != NULL; i++) {
        cur = cur->next;
        hops++;
    }
    node->next = cur->next;
    cur->next = node;
    return hops;
}

static void free_list(Node *head) {
    while (head) {
        Node *t = head->next;
        free(head);
        head = t;
    }
}

int main(void) {
    printf("============================================================\n");
    printf("Q4: Primitive/Non-primitive, Linear/Non-linear - Smart Campus\n");
    printf("============================================================\n");

    /* Task 1: sizes, min, max, wrap-around */
    printf("\n[TASK 1] Primitive Data Type Sizes & Ranges:\n");
    printf("+--------+------+--------------------------+--------------------------+\n");
    printf("| %-6s | %4s | %24s | %24s |\n", "Type", "Size", "Min", "Max");
    printf("+--------+------+--------------------------+--------------------------+\n");
    printf("| %-6s | %4lu | %24d | %24d |\n", "char", (unsigned long)sizeof(char), CHAR_MIN, CHAR_MAX);
    printf("| %-6s | %4lu | %24d | %24d |\n", "short", (unsigned long)sizeof(short), SHRT_MIN, SHRT_MAX);
    printf("| %-6s | %4lu | %24d | %24d |\n", "int", (unsigned long)sizeof(int), INT_MIN, INT_MAX);
    printf("| %-6s | %4lu | %24ld | %24ld |\n", "long", (unsigned long)sizeof(long), LONG_MIN, LONG_MAX);
    printf("| %-6s | %4lu | %24.3e | %24.3e |\n", "float", (unsigned long)sizeof(float), FLT_MIN, FLT_MAX);
    printf("| %-6s | %4lu | %24.3e | %24.3e |\n", "double", (unsigned long)sizeof(double), DBL_MIN, DBL_MAX);
    printf("+--------+------+--------------------------+--------------------------+\n");

    /* Task 9: wrap-around and floating point precision */
    printf("\n[TASK 9] Unsigned Wrap-around & Floating-Point Precision:\n");
    unsigned char uc = 255;
    unsigned char uc_next = (unsigned char)(uc + 1);
    unsigned int ui = UINT_MAX;
    unsigned int ui_next = ui + 1U;
    double da = 0.1, db = 0.2, dc = 0.3;
    float fa = 0.1f, fb = 0.2f, fc = 0.3f;
    printf("  unsigned char 255 + 1         = %u (wraps mod 2^8 = 256)\n", (unsigned)uc_next);
    printf("  unsigned int %u + 1 = %u (wraps mod 2^32)\n", ui, ui_next);
    printf("  double: (0.1 + 0.2 == 0.3)    = %s (0.1+0.2 = %.17f, 0.3 = %.17f)\n",
           (da + db == dc) ? "TRUE" : "FALSE", da + db, dc);
    printf("  float : (0.1f+0.2f == 0.3f)   = %s (0.1f+0.2f = %.10f, 0.3f = %.10f)\n",
           (fa + fb == fc) ? "TRUE" : "FALSE", (double)(fa + fb), (double)fc);

    /* Read campus.txt */
    FILE *fp = fopen("campus.txt", "r");
    if (!fp) {
        printf("ERROR: cannot open campus.txt\n");
        return 1;
    }
    char buildings[MAX_BUILDINGS][32];
    int adj[MAX_BUILDINGS][MAX_BUILDINGS] = {{0}};
    int parent[MAX_DEPTS];
    const char *depts[MAX_DEPTS] = {"SIMATS", "Engineering", "Sciences", "CSE", "ECE", "AI_DS", "Physics", "Maths"};
    char line[128];
    int b_cnt = 0, p_cnt = 0, section = 0;
    while (fgets(line, sizeof(line), fp)) {
        if (line[0] == '#') { section++; continue; }
        if (line[0] == '\n' || line[0] == '\r') continue;
        if (section == 1 && b_cnt < MAX_BUILDINGS) {
            sscanf(line, "%31s", buildings[b_cnt++]);
        } else if (section == 2) {
            int u, v;
            if (sscanf(line, "%d %d", &u, &v) == 2 && u < MAX_BUILDINGS && v < MAX_BUILDINGS) {
                adj[u][v] = 1;
                adj[v][u] = 1;
            }
        } else if (section == 3 && p_cnt < MAX_DEPTS) {
            sscanf(line, "%d", &parent[p_cnt++]);
        }
    }
    fclose(fp);

    /* Task 2: 8 buildings in Array, Singly Linked List, Stack, Queue */
    printf("\n[TASK 2] 8 Buildings in Linear Structures:\n");
    printf("  Array (index order) : ");
    for (int i = 0; i < b_cnt; i++) printf("%s%s", buildings[i], i < b_cnt - 1 ? " -> " : "\n");

    Node *head = NULL, *tail = NULL;
    for (int i = 0; i < b_cnt; i++) {
        Node *nd = (Node *)malloc(sizeof(Node));
        nd->val = i;
        strcpy(nd->name, buildings[i]);
        nd->next = NULL;
        if (!head) head = tail = nd;
        else { tail->next = nd; tail = nd; }
    }
    printf("  Linked List (head->): ");
    for (Node *c = head; c; c = c->next) printf("%s%s", c->name, c->next ? " -> " : "\n");
    free_list(head);

    int stk[MAX_BUILDINGS], top = -1;
    for (int i = 0; i < b_cnt; i++) stk[++top] = i;
    printf("  Stack (LIFO pop)    : ");
    while (top >= 0) {
        int idx = stk[top--];
        printf("%s%s", buildings[idx], top >= 0 ? " -> " : "\n");
    }

    int q[MAX_BUILDINGS], qf = 0, qr = 0;
    for (int i = 0; i < b_cnt; i++) q[qr++] = i;
    printf("  Queue (FIFO deq)    : ");
    while (qf < qr) {
        int idx = q[qf++];
        printf("%s%s", buildings[idx], qf < qr ? " -> " : "\n");
    }

    /* Task 3: Graph adjacency matrix & parent-array tree */
    printf("\n[TASK 3] Non-linear Structures (Graph & Parent-Array Tree):\n");
    printf("  Adjacency Matrix (8x8):\n     ");
    for (int j = 0; j < b_cnt; j++) printf("%d ", j);
    printf("\n");
    for (int i = 0; i < b_cnt; i++) {
        printf("  %d: ", i);
        for (int j = 0; j < b_cnt; j++) printf("%d ", adj[i][j]);
        printf(" (%s)\n", buildings[i]);
    }
    printf("  Neighbours of CSEBlock (2): ");
    int first = 1;
    for (int j = 0; j < b_cnt; j++) {
        if (adj[2][j]) {
            printf("%s%s", first ? "" : ", ", buildings[j]);
            first = 0;
        }
    }
    printf("\n  Children of Engineering (dept 1): ");
    first = 1;
    for (int i = 0; i < p_cnt; i++) {
        if (parent[i] == 1) {
            printf("%s%s", first ? "" : ", ", depts[i]);
            first = 0;
        }
    }
    printf("\n");

    /* Task 10: Insertion shifts vs hops for n = 1000 and 10000 */
    printf("\n[TASK 10] Insertion Shifts (Array) vs Hops (Linked List):\n");
    const int ns[] = {1000, 10000};
    printf("+-------+----------+--------------+------------+\n");
    printf("| %5s | %-8s | %12s | %10s |\n", "n", "Position", "Array Shifts", "List Hops");
    printf("+-------+----------+--------------+------------+\n");
    for (int k = 0; k < 2; k++) {
        int n = ns[k];
        int positions[] = {0, n / 2, n};
        const char *plabels[] = {"Front", "Middle", "End"};
        for (int p = 0; p < 3; p++) {
            int *arr = (int *)malloc((size_t)(n + 1) * sizeof(int));
            int cur_n = n;
            Node *lh = NULL, *lt = NULL;
            for (int i = 0; i < n; i++) {
                arr[i] = i;
                Node *nd = (Node *)malloc(sizeof(Node));
                nd->val = i; nd->next = NULL;
                if (!lh) lh = lt = nd;
                else { lt->next = nd; lt = nd; }
            }
            int shifts = array_insert(arr, &cur_n, n + 1, positions[p], -1);
            int hops = list_insert(&lh, positions[p], -1);
            printf("| %5d | %-8s | %12d | %10d |\n", n, plabels[p], shifts, hops);
            free(arr);
            free_list(lh);
        }
    }
    printf("+-------+----------+--------------+------------+\n");

    /* Task 11: Traversal timing for 100,000 and 1,000,000 (10 runs each) */
    printf("\n[TASK 11] Traversal Timing (clock(), 10 runs each):\n");
    const int tns[] = {100000, 1000000};
    volatile long long sink = 0;
    printf("+-----------+--------------------+--------------------+--------------+\n");
    printf("| %9s | %18s | %18s | %12s |\n", "Elements", "Array Mean (ms)", "List Mean (ms)", "Ratio L/A");
    printf("+-----------+--------------------+--------------------+--------------+\n");
    for (int k = 0; k < 2; k++) {
        int n = tns[k];
        int *arr = (int *)malloc((size_t)n * sizeof(int));
        Node *lh = NULL, *lt = NULL;
        for (int i = 0; i < n; i++) {
            arr[i] = i;
            Node *nd = (Node *)malloc(sizeof(Node));
            nd->val = i; nd->next = NULL;
            if (!lh) lh = lt = nd;
            else { lt->next = nd; lt = nd; }
        }
        int reps = (n == 100000) ? 20 : 2;
        double sum_a = 0.0, sum_l = 0.0;
        for (int r = 0; r < 10; r++) {
            clock_t t0 = clock();
            for (int rep = 0; rep < reps; rep++) {
                long long s = 0;
                for (int i = 0; i < n; i++) s += arr[i];
                sink += s;
            }
            clock_t t1 = clock();
            sum_a += ((double)(t1 - t0) / CLOCKS_PER_SEC) * 1000.0 / reps;

            t0 = clock();
            for (int rep = 0; rep < reps; rep++) {
                long long s = 0;
                for (Node *c = lh; c; c = c->next) s += c->val;
                sink += s;
            }
            t1 = clock();
            sum_l += ((double)(t1 - t0) / CLOCKS_PER_SEC) * 1000.0 / reps;
        }
        double ma = sum_a / 10.0, ml = sum_l / 10.0;
        printf("| %9d | %18.3f | %18.3f | %11.2fx |\n",
               n, ma, ml, (ma > 0.0) ? ml / ma : 0.0);
        free(arr);
        free_list(lh);
    }
    printf("+-----------+--------------------+--------------------+--------------+\n");
    (void)sink;

    /* Task 12: V=100, E=300 undirected graph memory */
    printf("\n[TASK 12] Graph Memory for V=100, E=300 (undirected -> 2E=600 list nodes):\n");
    int V = 100, E = 300;
    typedef struct AdjNode { int dest; struct AdjNode *next; } AdjNode;
    size_t mat_bytes_int = (size_t)V * (size_t)V * sizeof(int);
    size_t mat_bytes_char = (size_t)V * (size_t)V * sizeof(unsigned char);
    size_t list_bytes = (size_t)V * sizeof(AdjNode *) + (size_t)(2 * E) * sizeof(AdjNode);
    printf("  sizeof(int)      = %lu, sizeof(AdjNode*) = %lu, sizeof(AdjNode) = %lu\n",
           (unsigned long)sizeof(int), (unsigned long)sizeof(AdjNode *), (unsigned long)sizeof(AdjNode));
    printf("  Adjacency Matrix (int[100][100])           = %lu bytes\n", (unsigned long)mat_bytes_int);
    printf("  Adjacency Matrix (unsigned char[100][100]) = %lu bytes\n", (unsigned long)mat_bytes_char);
    printf("  Adjacency List   (V ptrs + 2E AdjNodes)    = %lu bytes\n", (unsigned long)list_bytes);
    printf("  (If directed E=300 AdjNodes: %lu bytes)\n",
           (unsigned long)((size_t)V * sizeof(AdjNode *) + (size_t)E * sizeof(AdjNode)));

    return 0;
}
