#ifndef QUEUE_H
#define QUEUE_H

#include <stddef.h>

#ifndef QUEUE_CAPACITY
#define QUEUE_CAPACITY 5
#endif

typedef enum {
    Q_OK = 0,
    Q_EMPTY = -1,
    Q_FULL = -2,
    Q_ERR = -3
} QueueStatus;

typedef struct Queue Queue;

Queue *q_create(void);
void q_destroy(Queue *q);
QueueStatus q_enqueue(Queue *q, int token);
QueueStatus q_dequeue(Queue *q, int *out);
QueueStatus q_front(const Queue *q, int *out);
int q_is_empty(const Queue *q);
int q_is_full(const Queue *q);
int q_size(const Queue *q);
int q_front_index(const Queue *q);
int q_rear_index(const Queue *q);
const char *q_impl_name(void);
size_t q_memory_for_tokens(int n_tokens);

#endif /* QUEUE_H */
