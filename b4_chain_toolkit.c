#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct list_node *list_pointer;
typedef struct list_node {
    int data;
    list_pointer link;
} list_node;

typedef struct cnode *cptr;
typedef struct cnode {
    char ch;
    cptr link;
} cnode;

list_pointer new_node(int val) {
    list_pointer p = (list_pointer)malloc(sizeof(list_node));
    p->data = val; p->link = NULL;
    return p;
}

void insert_front(list_pointer *ptr, int val) {
    list_pointer temp = new_node(val);
    temp->link = *ptr;
    *ptr = temp;
}

void insert_end(list_pointer *ptr, int val) {
    list_pointer temp = new_node(val);
    if (!*ptr) { *ptr = temp; return; }
    list_pointer cur = *ptr;
    while (cur->link) cur = cur->link;
    cur->link = temp;
}

void insert_after(list_pointer ptr, int key, int val) {
    while (ptr && ptr->data != key) ptr = ptr->link;
    if (!ptr) { printf("Key %d not found.\n", key); return; }
    list_pointer temp = new_node(val);
    temp->link = ptr->link;
    ptr->link = temp;
}

void delete_key(list_pointer *ptr, int key) {
    list_pointer trail = NULL, cur = *ptr;
    while (cur && cur->data != key) { trail = cur; cur = cur->link; }
    if (!cur) { printf("Key %d not found.\n", key); return; }
    if (!trail) *ptr = cur->link;
    else trail->link = cur->link;
    free(cur);
}

int search_list(list_pointer ptr, int key) {
    int pos = 0;
    while (ptr) { if (ptr->data == key) return pos; ptr = ptr->link; pos++; }
    return -1;
}

int length_list(list_pointer ptr) {
    int n = 0;
    while (ptr) { n++; ptr = ptr->link; }
    return n;
}

void display_list(list_pointer ptr) {
    while (ptr) { printf("%d -> ", ptr->data); ptr = ptr->link; }
    printf("NULL\n");
}

list_pointer invert(list_pointer lead) {
    list_pointer middle = NULL, trail = NULL;
    while (lead) {
        trail = middle;
        middle = lead;
        lead = lead->link;
        middle->link = trail;
    }
    return middle;
}

list_pointer concat_lists(list_pointer a, list_pointer b) {
    if (!a) return b;
    list_pointer cur = a;
    while (cur->link) cur = cur->link;
    cur->link = b;
    return a;
}

void free_list(list_pointer *ptr) {
    list_pointer cur = *ptr;
    while (cur) { list_pointer nxt = cur->link; free(cur); cur = nxt; }
    *ptr = NULL;
}

void push_c(cptr *top, char c) {
    cptr n = (cptr)malloc(sizeof(cnode));
    n->ch = c; n->link = *top; *top = n;
}

char pop_c(cptr *top) {
    cptr t = *top; char c = t->ch; *top = t->link; free(t); return c;
}

void enqueue_c(cptr *front, cptr *rear, char c) {
    cptr n = (cptr)malloc(sizeof(cnode));
    n->ch = c; n->link = NULL;
    if (!*rear) *front = *rear = n;
    else { (*rear)->link = n; *rear = n; }
}

char dequeue_c(cptr *front, cptr *rear) {
    cptr t = *front; char c = t->ch; *front = t->link;
    if (!*front) *rear = NULL;
    free(t); return c;
}

void palindrome_check(const char *word) {
    cptr stack = NULL, qf = NULL, qr = NULL;
    for (int i = 0; word[i]; i++) {
        push_c(&stack, word[i]);
        enqueue_c(&qf, &qr, word[i]);
    }
    int ok = 1;
    while (stack && qf) {
        if (pop_c(&stack) != dequeue_c(&qf, &qr)) ok = 0;
    }
    while (stack) pop_c(&stack);
    while (qf) dequeue_c(&qf, &qr);
    printf("\"%s\" is %s a palindrome.\n", word, ok ? "" : "NOT");
}

int main(void) {
    list_pointer list1 = NULL, list2 = NULL;
    int ch, x, key;
    char word[128];

    while (1) {
        printf("\n1.InsFront 2.InsEnd 3.InsAfter 4.DelKey 5.Search 6.Display 7.Len 8.Invert 9.ConcatList2 10.Palindrome 11.Exit: ");
        if (scanf("%d", &ch) != 1) break;
        if (ch == 1) { scanf("%d", &x); insert_front(&list1, x); }
        else if (ch == 2) { scanf("%d", &x); insert_end(&list1, x); }
        else if (ch == 3) { scanf("%d %d", &key, &x); insert_after(list1, key, x); }
        else if (ch == 4) { scanf("%d", &key); delete_key(&list1, key); }
        else if (ch == 5) { scanf("%d", &key); printf("pos=%d\n", search_list(list1, key)); }
        else if (ch == 6) { display_list(list1); }
        else if (ch == 7) { printf("len=%d\n", length_list(list1)); }
        else if (ch == 8) { list1 = invert(list1); display_list(list1); }
        else if (ch == 9) {
            int m; printf("Count for list2: "); scanf("%d", &m);
            for (int i = 0; i < m; i++) { scanf("%d", &x); insert_end(&list2, x); }
            list1 = concat_lists(list1, list2); list2 = NULL;
            display_list(list1);
        } else if (ch == 10) { scanf("%127s", word); palindrome_check(word); }
        else break;
    }
    free_list(&list1); free_list(&list2);
    return 0;
}
