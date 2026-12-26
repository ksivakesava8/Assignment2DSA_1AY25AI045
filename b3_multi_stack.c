,#include <stdio.h>
#include <stdlib.h>

#define MEMORY_SIZE 12
#define MAX_STACKS 12

int memory[MEMORY_SIZE];
int top[MAX_STACKS];
int boundary[MAX_STACKS];
int n_stacks;

void init_stacks(int n) {
    n_stacks = n;
    boundary[0] = -1;
    top[0] = -1;
    for (int i = 1; i < n_stacks; i++) {
        boundary[i] = (MEMORY_SIZE / n_stacks) * i - 1;
        top[i] = boundary[i];
    }
    boundary[n_stacks] = MEMORY_SIZE - 1;
}

void print_state(void) {
    printf("top[]     : ");
    for (int i = 0; i < n_stacks; i++) printf("%2d ", top[i]);
    printf("\nboundary[]: ");
    for (int i = 0; i <= n_stacks; i++) printf("%2d ", boundary[i]);
    printf("\nmemory[]  : ");
    for (int i = 0; i < MEMORY_SIZE; i++) {
        if (memory[i] == 0) printf(" . ");
        else printf("%2d ", memory[i]);
    }
    printf("\n");
}

int shift_right(int idx) {
    int i = idx + 1;
    while (i <= n_stacks) {
        if (top[i - 1] < boundary[i]) { /* free slot at boundary[i] or right of top */
            int avail = -1;
            for (int k = i; k <= n_stacks; k++) {
                if (top[k - 1] < boundary[k]) { avail = k; break; }
            }
            if (avail == -1) return 0;
            for (int k = avail; k > idx + 1; k--) {
                for (int p = top[k - 1]; p > boundary[k - 1]; p--) memory[p + 1] = memory[p];
                top[k - 1]++;
                boundary[k - 1]++;
            }
            for (int p = top[idx]; p > boundary[idx]; p--) memory[p + 1] = memory[p];
            top[idx]++;
            boundary[idx + 1]++;
            return 1;
        }
        i++;
    }
    return 0;
}

int shift_left(int idx) {
    for (int i = idx; i >= 1; i--) {
        if (top[i - 1] < boundary[i]) {
            for (int k = i; k <= idx; k++) {
                for (int p = boundary[k] + 1; p <= top[k]; p++) memory[p - 1] = memory[p];
                top[k]--;
                boundary[k]--;
            }
            return 1;
        }
    }
    return 0;
}

int stack_full(int i) {
    if (top[i] < boundary[i + 1]) return 0;
    if (shift_right(i)) return 0;
    if (shift_left(i)) return 0;
    printf("memory full\n");
    return 1;
}

void add(int i, int item) {
    if (i < 0 || i >= n_stacks) return;
    if (stack_full(i)) { print_state(); return; }
    memory[++top[i]] = item;
    print_state();
}

void delete_item(int i) {
    if (i < 0 || i >= n_stacks) return;
    if (top[i] == boundary[i]) {
        printf("stack %d empty\n", i);
        return;
    }
    printf("popped %d from stack %d\n", memory[top[i]], i);
    memory[top[i]--] = 0;
    print_state();
}

int main(void) {
    int n, ch, s, item;
    printf("Enter number of stacks (1..%d): ", MAX_STACKS);
    if (scanf("%d", &n) != 1 || n < 1 || n > MAX_STACKS) return 0;
    init_stacks(n);
    print_state();

    while (1) {
        printf("\n1.Add 2.Delete 3.Exit: ");
        if (scanf("%d", &ch) != 1) break;
        if (ch == 1) {
            printf("stack item: "); scanf("%d %d", &s, &item);
            add(s, item);
        } else if (ch == 2) {
            printf("stack: "); scanf("%d", &s);
            delete_item(s);
        } else break;
    }
    return 0;
}
