#include <stdlib.h>
#include "../include/queue.h"

void queue_init(Queue *q) { q->front = q->rear = NULL; }

int queue_isEmpty(Queue *q) { return q->front == NULL; }

void queue_enqueue(Queue *q, int idx) {
    QNode *node = (QNode *)malloc(sizeof(QNode));
    if (!node) return;
    node->idx = idx;
    node->next = NULL;
    if (q->rear == NULL) { q->front = q->rear = node; return; }
    q->rear->next = node;
    q->rear = node;
}

int queue_dequeue(Queue *q) {
    if (queue_isEmpty(q)) return -1;
    QNode *temp = q->front;
    int idx = temp->idx;
    q->front = q->front->next;
    if (q->front == NULL) q->rear = NULL;
    free(temp);
    return idx;
}
