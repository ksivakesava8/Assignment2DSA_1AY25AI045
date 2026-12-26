#include <stdio.h>
#include <stdlib.h>

typedef struct node *node_pointer;
typedef struct node {
    node_pointer llink;
    int data;
    node_pointer rlink;
} node;

node_pointer create_head(void) {
    node_pointer h = (node_pointer)malloc(sizeof(node));
    h->data = 0;
    h->llink = h;
    h->rlink = h;
    return h;
}

void dinsert(node_pointer node_ptr, node_pointer newnode) {
    newnode->llink = node_ptr;
    newnode->rlink = node_ptr->rlink;
    node_ptr->rlink->llink = newnode;
    node_ptr->rlink = newnode;
}

void ddelete(node_pointer head, node_pointer deleted) {
    if (deleted == head) {
        printf("Refused to delete head node.\n");
        return;
    }
    deleted->llink->rlink = deleted->rlink;
    deleted->rlink->llink = deleted->llink;
    free(deleted);
}

void display_forward(node_pointer head) {
    printf("Forward : ");
    for (node_pointer cur = head->rlink; cur != head; cur = cur->rlink) printf("%d ", cur->data);
    printf("\n");
}

void display_backward(node_pointer head) {
    printf("Backward: ");
    for (node_pointer cur = head->llink; cur != head; cur = cur->llink) printf("%d ", cur->data);
    printf("\n");
}

int verify(node_pointer head) {
    for (node_pointer cur = head->rlink; cur != head; cur = cur->rlink) {
        if (!(cur == cur->llink->rlink && cur == cur->rlink->llink)) return 0;
    }
    return (head == head->llink->rlink && head == head->rlink->llink);
}

node_pointer find_node(node_pointer head, int val) {
    for (node_pointer cur = head->rlink; cur != head; cur = cur->rlink) {
        if (cur->data == val) return cur;
    }
    return NULL;
}

int main(void) {
    node_pointer head = create_head();

    int vals[] = {10, 20, 30};
    for (int i = 0; i < 3; i++) {
        node_pointer n = (node_pointer)malloc(sizeof(node));
        n->data = vals[i];
        dinsert(head->llink, n);
    }

    node_pointer n25 = (node_pointer)malloc(sizeof(node));
    n25->data = 25;
    dinsert(find_node(head, 20), n25);
    display_forward(head); display_backward(head);
    printf("verify=%d\n", verify(head));

    ddelete(head, find_node(head, 20));
    display_forward(head); display_backward(head);

    ddelete(head, head);

    while (head->rlink != head) ddelete(head, head->rlink);
    display_forward(head); display_backward(head);
    printf("verify=%d\n", verify(head));

    free(head);
    return 0;
}
