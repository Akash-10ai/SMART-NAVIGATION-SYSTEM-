#include <stdlib.h>
#include "../include/stack.h"

void stack_init(Stack *s) { s->top = NULL; s->size = 0; }

void stack_push(Stack *s, OpRecord rec) {
    StackNode *node = (StackNode *)malloc(sizeof(StackNode));
    if (!node) return;
    node->data = rec;
    node->next = s->top;
    s->top = node;
    s->size++;
}

int stack_pop(Stack *s, OpRecord *out) {
    if (s->top == NULL) return 0;
    StackNode *temp = s->top;
    *out = temp->data;
    s->top = temp->next;
    free(temp);
    s->size--;
    return 1;
}

int stack_isEmpty(Stack *s) { return s->top == NULL; }

void stack_freeAll(Stack *s) {
    StackNode *cur = s->top;
    while (cur) {
        StackNode *tmp = cur;
        cur = cur->next;
        free(tmp);
    }
    s->top = NULL;
    s->size = 0;
}
