#include <stdio.h>
#include <stdlib.h>

typedef struct node {
    int value;
    struct node * next;
    struct node * prev;
} node_t;

struct double_linked_list {
    node_t *first;
    node_t *last;
    unsigned size;
};
void listCreate(double_linked_list *l) {
    l->first = NULL;
    l->last = NULL;
    l->size = 0;
}
int main() {
    double_linked_list l1;
    listCreate(&l1);
    
    return 0;
}