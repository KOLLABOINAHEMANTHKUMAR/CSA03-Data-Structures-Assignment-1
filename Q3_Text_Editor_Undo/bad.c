#include "stack.h"
#include <stdio.h>

int main(void) {
    Stack *s = st_create();
    /* Deliberate encapsulation violation: Stack is an opaque incomplete type */
    printf("Top index = %d\n", s->top);
    st_destroy(s);
    return 0;
}
