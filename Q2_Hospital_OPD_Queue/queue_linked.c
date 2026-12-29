#include "queue.h"
#include <stdlib.h>

typedef struct QNode {
    int token;
    struct QNode *next;
} QNode;

struct Queue {
    QNode *head;
    QNode *tail;
    int size;
    int front_idx;
    int rear_idx;
};

Queue *q_create(void) {
    Queue *q = (Queue *)malloc(sizeof(Queue));
    if (!q) return NULL;
    q->head = NULL;
    q->tail = NULL;
    q->size = 0;
    q->front_idx = 0;
    q->rear_idx = -1;
    return q;
}

void q_destroy(Queue *q) {
    if (!q) return;
    QNode *cur = q->head;
    while (cur) {
        QNode *nxt = cur->next;
        free(cur);
        cur = nxt;
    }
    free(q);
}

QueueStatus q_enqueue(Queue *q, int token) {
    if (!q) return Q_ERR;
    QNode *node = (QNode *)malloc(sizeof(QNode));
    if (!node) return Q_ERR;
    node->token = token;
    node->next = NULL;
    if (!q->tail) {
        q->head = node;
        q->tail = node;
    } else {
        q->tail->next = node;
        q->tail = node;
    }
    q->rear_idx++;
    q->size++;
    return Q_OK;
}

QueueStatus q_dequeue(Queue *q, int *out) {
    if (!q) return Q_ERR;
    if (!q->head) return Q_EMPTY;
    QNode *tmp = q->head;
    if (out) *out = tmp->token;
    q->head = tmp->next;
    if (!q->head) q->tail = NULL;
    free(tmp);
    q->front_idx++;
    q->size--;
    if (q->size == 0) {
        q->front_idx = 0;
        q->rear_idx = -1;
    }
    return Q_OK;
}

QueueStatus q_front(const Queue *q, int *out) {
    if (!q) return Q_ERR;
    if (!q->head) return Q_EMPTY;
    if (out) *out = q->head->token;
    return Q_OK;
}

int q_is_empty(const Queue *q) { return (!q || q->size == 0); }
int q_is_full(const Queue *q)  { (void)q; return 0; }
int q_size(const Queue *q)     { return q ? q->size : 0; }
int q_front_index(const Queue *q) { return (q && q->size > 0) ? q->front_idx : -1; }
int q_rear_index(const Queue *q)  { return (q && q->size > 0) ? q->rear_idx  : -1; }
const char *q_impl_name(void) { return "Linked-List Queue"; }

size_t q_memory_for_tokens(int n_tokens) {
    /* Header (sizeof(struct Queue)) + n_tokens * sizeof(QNode) */
    return sizeof(struct Queue) + (size_t)n_tokens * sizeof(QNode);
}
