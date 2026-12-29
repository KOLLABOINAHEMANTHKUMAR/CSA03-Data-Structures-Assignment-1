#include "stack.h"
#include <stdlib.h>
#include <stdio.h>

#ifdef TRACK_MEM
static long g_allocs = 0;
static long g_frees = 0;
static size_t g_live_bytes = 0;

static void *trk_malloc(size_t sz) {
    size_t *p = (size_t *)malloc(sz + sizeof(size_t));
    if (!p) return NULL;
    *p = sz;
    g_allocs++;
    g_live_bytes += sz;
    return (void *)(p + 1);
}

static void *trk_realloc(void *ptr, size_t new_sz) {
    if (!ptr) return trk_malloc(new_sz);
    size_t *old = ((size_t *)ptr) - 1;
    size_t old_sz = *old;
    size_t *np = (size_t *)realloc(old, new_sz + sizeof(size_t));
    if (!np) return NULL;
    *np = new_sz;
    g_live_bytes = g_live_bytes - old_sz + new_sz;
    return (void *)(np + 1);
}

static void trk_free(void *ptr) {
    if (!ptr) return;
    size_t *p = ((size_t *)ptr) - 1;
    g_live_bytes -= *p;
    g_frees++;
    free(p);
}

void st_mem_report(void) {
    printf("  [MEM TRACKER] allocs=%ld, frees=%ld, unfreed_blocks=%ld, leaked_bytes=%lu\n",
           g_allocs, g_frees, g_allocs - g_frees, (unsigned long)g_live_bytes);
}
#define MALLOC  trk_malloc
#define REALLOC trk_realloc
#define FREE    trk_free
#else
#define MALLOC  malloc
#define REALLOC realloc
#define FREE    free
#endif

struct Stack {
    int *data;
    int top;      /* index of top element, -1 when empty */
    int capacity;
};

#ifdef BENCH_GROW
static long g_realloc_calls = 0;
static long long g_elements_copied = 0;
void st_reset_stats(void) { g_realloc_calls = 0; g_elements_copied = 0; }
long st_get_reallocs(void) { return g_realloc_calls; }
double st_get_copied(void) { return (double)g_elements_copied; }
#endif

Stack *st_create(void) {
    Stack *s = (Stack *)MALLOC(sizeof(Stack));
    if (!s) return NULL;
    s->capacity = 4;
    s->top = -1;
    s->data = (int *)MALLOC((size_t)s->capacity * sizeof(int));
    if (!s->data) {
        FREE(s);
        return NULL;
    }
    return s;
}

void st_destroy(Stack *s) {
    if (!s) return;
    FREE(s->data);
    FREE(s);
}

StackStatus st_push(Stack *s, int action) {
    if (!s) return ST_ERR;
    if (s->top + 1 == s->capacity) {
#ifdef GROW_FIXED10
        int new_cap = s->capacity + 10;
#else
        int new_cap = s->capacity * 2;
#endif
        int *nd = (int *)REALLOC(s->data, (size_t)new_cap * sizeof(int));
        if (!nd) return ST_ERR;
#ifdef BENCH_GROW
        g_realloc_calls++;
        g_elements_copied += (s->top + 1);
#endif
        s->data = nd;
        s->capacity = new_cap;
    }
    s->data[++s->top] = action;
    return ST_OK;
}

StackStatus st_pop(Stack *s, int *out) {
    if (!s) return ST_ERR;
    if (s->top < 0) return ST_EMPTY;
    if (out) *out = s->data[s->top];
    s->top--;
    return ST_OK;
}

StackStatus st_peek(const Stack *s, int *out) {
    if (!s) return ST_ERR;
    if (s->top < 0) return ST_EMPTY;
    if (out) *out = s->data[s->top];
    return ST_OK;
}

int st_size(const Stack *s) {
    return s ? (s->top + 1) : 0;
}

int st_is_empty(const Stack *s) {
    return (!s || s->top < 0);
}
