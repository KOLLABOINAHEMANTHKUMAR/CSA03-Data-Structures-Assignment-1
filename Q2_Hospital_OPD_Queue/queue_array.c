#include "queue.h"
#include <stdlib.h>

struct Queue {
    int data[QUEUE_CAPACITY];
    int front;
    int rear;
    int size;
};

Queue *q_create(void) {
    Queue *q = (Queue *)malloc(sizeof(Queue));
    if (!q) return NULL;
    q->front = 0;
    q->rear = -1;
    q->size = 0;
    return q;
}

void q_destroy(Queue *q) {
    free(q);
}

QueueStatus q_enqueue(Queue *q, int token) {
    if (!q) return Q_ERR;
    if (q->size == QUEUE_CAPACITY) return Q_FULL;
    q->rear = (q->rear + 1) % QUEUE_CAPACITY;
    q->data[q->rear] = token;
    q->size++;
    return Q_OK;
}

QueueStatus q_dequeue(Queue *q, int *out) {
    if (!q) return Q_ERR;
    if (q->size == 0) return Q_EMPTY;
    if (out) *out = q->data[q->front];
    q->front = (q->front + 1) % QUEUE_CAPACITY;
    q->size--;
    if (q->size == 0) {
        q->front = 0;
        q->rear = -1;
    }
    return Q_OK;
}

QueueStatus q_front(const Queue *q, int *out) {
    if (!q) return Q_ERR;
    if (q->size == 0) return Q_EMPTY;
    if (out) *out = q->data[q->front];
    return Q_OK;
}

int q_is_empty(const Queue *q) { return (!q || q->size == 0); }
int q_is_full(const Queue *q)  { return (q && q->size == QUEUE_CAPACITY); }
int q_size(const Queue *q)     { return q ? q->size : 0; }
int q_front_index(const Queue *q) { return (q && q->size > 0) ? q->front : -1; }
int q_rear_index(const Queue *q)  { return (q && q->size > 0) ? q->rear  : -1; }
const char *q_impl_name(void) { return "Circular Array Queue"; }

size_t q_memory_for_tokens(int n_tokens) {
    /* Header (front, rear, size) + int[n_tokens] */
    return 3 * sizeof(int) + (size_t)n_tokens * sizeof(int);
}
