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

// --- Funkce dll ---
void listCreate(double_linked_list *l) {
    l->first = NULL;
    l->last = NULL;
    l->size = 0;
}

void listAddFront(double_linked_list *l, int val) {
    l->size++;
    if (l->size == 1) {
        // Nastaveni node
        node_t *n = (node_t *)malloc(sizeof(node_t));
        n->value = val;
        n->next = NULL;
        n->prev = NULL;

        // Pridani node
        l->first = n;
        l->last = n;
        return;
    }
    node_t *n = (node_t *)malloc(sizeof(node_t));
    n->value = val;
    n->next = l->first;
    n->prev = NULL;
    l->first = n;

}
void listAddBack (double_linked_list *l, int val) {
    l->size++;
    if (l->size == 1) {
        // Nastaveni node
        node_t *n = (node_t *)malloc(sizeof(node_t));
        n->value = val;
        n->next = NULL;
        n->prev = NULL;

        // Pridani node
        l->first = n;
        l->last = n;
        return;
    }

    node_t *n = (node_t *)malloc(sizeof(node_t));
    n->value = val;
    n->next = NULL;
    n->prev = l->last;
    l->last = n;
}

void listPrint(double_linked_list *l){
    node_t *n = l->first;
    while (n != NULL) {
        print("%d ", n->value);
        n = n->next;
    }
    printf("\n");
}

listDelete (double_linked_list *l) {
    node_t *n = l->first;
    node_t *old;
    while (n != NULL) {
        old = n;
        n = n->next;
        free(old);
    }
}

// ------------------
int main() {
    double_linked_list l1;
    listCreate(&l1);

    return 0;
}