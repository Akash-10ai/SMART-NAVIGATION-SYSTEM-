#ifndef QUEUE_H
#define QUEUE_H

/* Linked-List/Stack/Queue requirement: queue powers BFS reachability */
typedef struct QNode {
    int idx;
    struct QNode *next;
} QNode;

typedef struct {
    QNode *front, *rear;
} Queue;

void queue_init(Queue *q);
int  queue_isEmpty(Queue *q);
void queue_enqueue(Queue *q, int idx);
int  queue_dequeue(Queue *q);

#endif
