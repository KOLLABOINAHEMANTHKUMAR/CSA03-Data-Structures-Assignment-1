#ifndef STACK_H
#define STACK_H

#include <stddef.h>

typedef enum {
    ST_OK = 0,
    ST_EMPTY = -1,
    ST_ERR = -2
} StackStatus;

/* Opaque handle: hides representation from all callers */
typedef struct Stack Stack;

Stack *st_create(void);
void st_destroy(Stack *s);
StackStatus st_push(Stack *s, int action);
StackStatus st_pop(Stack *s, int *out);
StackStatus st_peek(const Stack *s, int *out);
int st_size(const Stack *s);
int st_is_empty(const Stack *s);

#endif /* STACK_H */
