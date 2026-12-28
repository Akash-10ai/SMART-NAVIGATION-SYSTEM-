#ifndef STACK_H
#define STACK_H

/* Linked-List/Stack/Queue requirement: stack powers the Undo feature (US-08) */
typedef struct {
    char action[20];   /* "ADD_LOC" or "ADD_ROAD" - the only cleanly reversible ops */
    int  id1;           /* location id, or road source id  */
    int  id2;           /* road destination id (-1 if n/a) */
    int  weight;         /* road weight (-1 if n/a)          */
    char name[50];        /* location name snapshot           */
} OpRecord;

typedef struct StackNode {
    OpRecord data;
    struct StackNode *next;
} StackNode;

typedef struct {
    StackNode *top;
    int size;
} Stack;

void stack_init(Stack *s);
void stack_push(Stack *s, OpRecord rec);
int  stack_pop(Stack *s, OpRecord *out);
int  stack_isEmpty(Stack *s);
void stack_freeAll(Stack *s);

#endif
