#include "stack.h"
#include <stdlib.h>

typedef struct SNode {
    int action;
    struct SNode *next;
} SNode;

struct Stack {
    SNode *head;
    int count;
};

Stack *st_create(void) {
    Stack *s = (Stack *)malloc(sizeof(Stack));
    if (!s) return NULL;
    s->head = NULL;
    s->count = 0;
    return s;
}

void st_destroy(Stack *s) {
    if (!s) return;
    SNode *cur = s->head;
    while (cur) {
        SNode *nxt = cur->next;
        free(cur);
        cur = nxt;
    }
    free(s);
}

StackStatus st_push(Stack *s, int action) {
    if (!s) return ST_ERR;
    SNode *node = (SNode *)malloc(sizeof(SNode));
    if (!node) return ST_ERR;
    node->action = action;
    node->next = s->head;
    s->head = node;
    s->count++;
    return ST_OK;
}

StackStatus st_pop(Stack *s, int *out) {
    if (!s) return ST_ERR;
    if (!s->head) return ST_EMPTY;
    SNode *tmp = s->head;
    if (out) *out = tmp->action;
    s->head = tmp->next;
    free(tmp);
    s->count--;
    return ST_OK;
}

StackStatus st_peek(const Stack *s, int *out) {
    if (!s) return ST_ERR;
    if (!s->head) return ST_EMPTY;
    if (out) *out = s->head->action;
    return ST_OK;
}

int st_size(const Stack *s) {
    return s ? s->count : 0;
}

int st_is_empty(const Stack *s) {
    return (!s || s->count == 0);
}
