#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

typedef struct {
    char *data;
    int top;
    int cap;
} CharStack;

typedef struct {
    int *data;
    int top;
    int cap;
} IntStack;

void cpush(CharStack *s, char c) {
    if (s->top == s->cap - 1) {
        int old_cap = s->cap;
        int new_cap = old_cap * 2;
        char *tmp = (char *)realloc(s->data, sizeof(char) * (size_t)new_cap);
        if (!tmp) { printf("realloc failed\n"); exit(1); }
        s->data = tmp;
        s->cap = new_cap;
        printf(" [stack grew from %d to %d]", old_cap, new_cap);
    }
    s->data[++(s->top)] = c;
}

char cpop(CharStack *s) { return (s->top < 0) ? '\0' : s->data[(s->top)--]; }
char cpeek(CharStack *s) { return (s->top < 0) ? '\0' : s->data[s->top]; }

void print_cstack(const CharStack *s) {
    printf("[");
    for (int i = 0; i <= s->top; i++) printf("%c%s", s->data[i], i < s->top ? " " : "");
    printf("]");
}

void ipush(IntStack *s, int v) {
    if (s->top == s->cap - 1) {
        int old_cap = s->cap, new_cap = old_cap * 2;
        int *tmp = (int *)realloc(s->data, sizeof(int) * (size_t)new_cap);
        if (!tmp) { printf("realloc failed\n"); exit(1); }
        s->data = tmp; s->cap = new_cap;
    }
    s->data[++(s->top)] = v;
}

int ipop(IntStack *s) { return (s->top < 0) ? 0 : s->data[(s->top)--]; }

void print_istack(const IntStack *s) {
    printf("[");
    for (int i = 0; i <= s->top; i++) printf("%d%s", s->data[i], i < s->top ? " " : "");
    printf("]");
}

int is_op(char c) { return c=='+' || c=='-' || c=='*' || c=='/' || c=='%'; }

int isp(char c) {
    switch (c) {
        case '(': return 0;
        case '+': case '-': return 12;
        case '*': case '/': case '%': return 13;
        default: return 0;
    }
}

int icp(char c) {
    switch (c) {
        case '(': return 20;
        case '+': case '-': return 12;
        case '*': case '/': case '%': return 13;
        default: return 0;
    }
}

int balanced(const char *expr) {
    int bal = 0;
    for (int i = 0; expr[i]; i++) {
        if (expr[i] == '(') bal++;
        else if (expr[i] == ')') { if (--bal < 0) return 0; }
    }
    return bal == 0;
}

void infix_to_postfix_trace(const char *in, char *post, int trace) {
    CharStack s;
    s.cap = 4; s.top = -1;
    s.data = (char *)malloc(sizeof(char) * (size_t)s.cap);
    int k = 0;

    if (trace) printf("\n--- Infix to Postfix Trace ---\n");
    for (int i = 0; in[i]; i++) {
        char c = in[i];
        if (isspace((unsigned char)c)) continue;
        if (isdigit((unsigned char)c)) {
            post[k++] = c; post[k++] = ' ';
        } else if (c == ')') {
            while (s.top >= 0 && cpeek(&s) != '(') {
                post[k++] = cpop(&s); post[k++] = ' ';
            }
            cpop(&s);
        } else if (is_op(c) || c == '(') {
            while (s.top >= 0 && isp(cpeek(&s)) >= icp(c)) {
                post[k++] = cpop(&s); post[k++] = ' ';
            }
            if (trace) printf("Token '%c':", c);
            cpush(&s, c);
            if (trace) { printf(" stack="); print_cstack(&s); printf("\n"); }
            continue;
        }
        if (trace) { printf("Token '%c': stack=", c); print_cstack(&s); printf("\n"); }
    }
    while (s.top >= 0) {
        post[k++] = cpop(&s); post[k++] = ' ';
        if (trace) { printf("Drain: stack="); print_cstack(&s); printf("\n"); }
    }
    if (k > 0 && post[k - 1] == ' ') k--;
    post[k] = '\0';
    free(s.data);
}

int eval_postfix(const char *post) {
    IntStack s;
    s.cap = 4; s.top = -1;
    s.data = (int *)malloc(sizeof(int) * (size_t)s.cap);

    printf("\n--- Postfix Evaluation Trace ---\n");
    for (int i = 0; post[i]; i++) {
        char c = post[i];
        if (c == ' ') continue;
        if (isdigit((unsigned char)c)) {
            ipush(&s, c - '0');
        } else {
            int b = ipop(&s), a = ipop(&s), res = 0;
            if (c == '+') res = a + b;
            else if (c == '-') res = a - b;
            else if (c == '*') res = a * b;
            else if (c == '/') res = (b != 0) ? a / b : 0;
            else if (c == '%') res = (b != 0) ? a % b : 0;
            ipush(&s, res);
        }
        printf("Token '%c': stack=", c); print_istack(&s); printf("\n");
    }
    int ans = ipop(&s);
    free(s.data);
    return ans;
}

void infix_to_prefix(const char *in, char *pre) {
    int n = (int)strlen(in);
    char *rev = (char *)malloc((size_t)n + 1);
    for (int i = 0; i < n; i++) {
        char c = in[n - 1 - i];
        rev[i] = (c == '(') ? ')' : (c == ')') ? '(' : c;
    }
    rev[n] = '\0';

    char *post_rev = (char *)malloc((size_t)(2 * n + 2));
    infix_to_postfix_trace(rev, post_rev, 0);

    int m = (int)strlen(post_rev), k = 0;
    for (int i = m - 1; i >= 0; i--) pre[k++] = post_rev[i];
    pre[k] = '\0';
    free(rev); free(post_rev);
}

int main(void) {
    char expr[256];
    printf("Enter infix expression: ");
    if (!fgets(expr, sizeof(expr), stdin)) return 0;
    expr[strcspn(expr, "\r\n")] = '\0';

    if (!balanced(expr)) {
        printf("Error: Unbalanced parentheses. Expression rejected.\n");
        return 0;
    }

    char post[512], pre[512];
    infix_to_postfix_trace(expr, post, 1);
    printf("Postfix: %s\n", post);

    int result = eval_postfix(post);
    printf("Result: %d\n", result);

    infix_to_prefix(expr, pre);
    printf("Prefix (bonus): %s\n", pre);
    return 0;
}
