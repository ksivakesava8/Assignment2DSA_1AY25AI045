#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    int id;
    char name[32];
} Job;

typedef struct {
    Job *q;
    int cap;
    int front;
    int rear;
    int count;
} Spooler;

void init_spooler(Spooler *s, int cap) {
    s->cap = cap;
    s->front = 0;
    s->rear = 0;
    s->count = 0;
    s->q = (Job *)calloc((size_t)cap, sizeof(Job));
}

void print_state(const Spooler *s) {
    printf("front=%d, rear=%d, count=%d, cap=%d | arr=[", s->front, s->rear, s->count, s->cap);
    for (int i = 0; i < s->cap; i++) {
        if (s->q[i].id != 0) printf("%d:%s", s->q[i].id, s->q[i].name);
        else printf("-");
        if (i < s->cap - 1) printf(", ");
    }
    printf("]\n");
}

void resize_spooler(Spooler *s) {
    int new_cap = s->cap * 2;
    Job *nq = (Job *)calloc((size_t)new_cap, sizeof(Job));
    for (int i = 0; i < s->count; i++) {
        nq[i] = s->q[(s->front + i) % s->cap];
    }
    free(s->q);
    s->q = nq;
    s->cap = new_cap;
    s->front = 0;
    s->rear = s->count;
    printf("Resized queue to capacity %d (copied in queue order).\n", new_cap);
}

void add_job(Spooler *s, int id, const char *name) {
    if (s->count == s->cap) resize_spooler(s);
    s->q[s->rear].id = id;
    strncpy(s->q[s->rear].name, name, sizeof(s->q[s->rear].name) - 1);
    s->q[s->rear].name[sizeof(s->q[s->rear].name) - 1] = '\0';
    s->rear = (s->rear + 1) % s->cap;
    s->count++;
    print_state(s);
}

void process_job(Spooler *s) {
    if (s->count == 0) { printf("Queue empty (underflow).\n"); return; }
    Job j = s->q[s->front];
    printf("Processed job %d (%s)\n", j.id, j.name);
    s->q[s->front].id = 0; s->q[s->front].name[0] = '\0';
    s->front = (s->front + 1) % s->cap;
    s->count--;
    print_state(s);
}

void display_queue(const Spooler *s) {
    if (s->count == 0) { printf("Queue is empty.\n"); return; }
    printf("Queue order: ");
    for (int i = 0; i < s->count; i++) {
        Job j = s->q[(s->front + i) % s->cap];
        printf("[%d: %s] ", j.id, j.name);
    }
    printf("\n");
}

int main(void) {
    Spooler s;
    init_spooler(&s, 4);
    int ch, id;
    char name[32];

    while (1) {
        printf("\n1.Add 2.Process 3.Display 4.Status 5.Exit: ");
        if (scanf("%d", &ch) != 1) break;
        if (ch == 1) {
            printf("Job id and name: ");
            scanf("%d %31s", &id, name);
            add_job(&s, id, name);
        } else if (ch == 2) {
            process_job(&s);
        } else if (ch == 3) {
            display_queue(&s);
        } else if (ch == 4) {
            print_state(&s);
        } else if (ch == 5) {
            break;
        }
    }
    free(s.q);
    return 0;
}
