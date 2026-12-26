#include <stdio.h>
#include <stdlib.h>

#define MAX 50

typedef enum { head, entry } tagfield;
typedef struct { int row, col, value; } entry_node;
typedef struct matrix_node *matrix_pointer;
typedef struct matrix_node {
    matrix_pointer down, right;
    tagfield tag;
    union {
        matrix_pointer next;
        entry_node entry;
    } u;
} matrix_node;

matrix_pointer hdnode[MAX];
int count = 0;

matrix_pointer new_node() {
    matrix_pointer t = (matrix_pointer)malloc(sizeof(matrix_node));
    count++;
    return t;
}

matrix_pointer mread() {
    int rows, cols, terms, heads, r, c, v, cur_row = 0, i;
    matrix_pointer temp, last, node;

    printf("Enter rows cols terms: ");
    scanf("%d %d %d", &rows, &cols, &terms);
    heads = (cols > rows) ? cols : rows;

    node = new_node();
    node->tag = entry;
    node->u.entry.row = rows;
    node->u.entry.col = cols;

    for (i = 0; i < heads; i++) {
        temp = new_node();
        hdnode[i] = temp;
        hdnode[i]->tag = head;
        hdnode[i]->right = temp;
        hdnode[i]->u.next = temp;
    }

    last = hdnode[0];
    printf("Enter triples (row col value):\n");
    for (i = 0; i < terms; i++) {
        scanf("%d %d %d", &r, &c, &v);
        if (r > cur_row) {
            last->right = hdnode[cur_row];
            cur_row = r;
            last = hdnode[r];
        }
        temp = new_node();
        temp->tag = entry;
        temp->u.entry.row = r;
        temp->u.entry.col = c;
        temp->u.entry.value = v;
        last->right = temp;
        last = temp;
        hdnode[c]->u.next->down = temp;
        hdnode[c]->u.next = temp;
    }
    last->right = hdnode[cur_row];
    for (i = 0; i < cols; i++) hdnode[i]->u.next->down = hdnode[i];
    for (i = 0; i < heads - 1; i++) hdnode[i]->u.next = hdnode[i + 1];
    hdnode[heads - 1]->u.next = node;
    node->right = hdnode[0];
    return node;
}

void displayMatrix(matrix_pointer node) {
    int i, j, rows = node->u.entry.row, cols = node->u.entry.col;
    matrix_pointer h = node->right, p;
    printf("\nMatrix:\n");
    for (i = 0; i < rows; i++) {
        p = h->right;
        for (j = 0; j < cols; j++) {
            if (p != h && p->u.entry.col == j) {
                printf("%4d", p->u.entry.value);
                p = p->right;
            } else printf("%4d", 0);
        }
        printf("\n");
        h = h->u.next;
    }
}

void colSums(matrix_pointer node) {
    int j, cols = node->u.entry.col;
    matrix_pointer h = node->right, p;
    printf("\nColumn Sums:\n");
    for (j = 0; j < cols; j++) {
        int sum = 0;
        for (p = h->down; p != h; p = p->down) sum += p->u.entry.value;
        printf("Col %d: %d\n", j, sum);
        h = h->u.next;
    }
}

int main() {
    matrix_pointer mat = mread();
    int r = mat->u.entry.row, c = mat->u.entry.col;
    int maxrc = (r > c) ? r : c;
    int terms = count - maxrc - 1;

    displayMatrix(mat);
    colSums(mat);
    printf("\nAllocated nodes = %d (max(r,c) + terms + 1 = %d)\n", count, maxrc + terms + 1);
    return 0;
}
