/* Graph traversal: read from file, adjacency list, DFS (recursive),
   DFS (stack), BFS (queue), and connected components. */
#include <stdio.h>
#include <stdlib.h>

typedef struct Node {
    int v;
    struct Node *next;
} Node;

typedef struct {
    int n, m;           /* vertices, edges */
    Node **head;        /* head[i] = first neighbour of i */
    Node **tail;        /* tail[i] = last neighbour of i  */
} Graph;

/* ---------- build the graph ---------- */
Graph *createGraph(int n, int m) {
    Graph *g = malloc(sizeof(Graph));
    g->n = n;
    g->m = m;
    g->head = calloc(n, sizeof(Node *));
    g->tail = calloc(n, sizeof(Node *));
    return g;
}

static void append(Graph *g, int from, int to) {
    Node *nd = malloc(sizeof(Node));
    nd->v = to;
    nd->next = NULL;
    if (g->tail[from]) g->tail[from]->next = nd;
    else               g->head[from] = nd;
    g->tail[from] = nd;
}

void addEdge(Graph *g, int u, int v) {   /* undirected edge */
    append(g, u, v);
    append(g, v, u);
}

Graph *readGraph(const char *filename) {
    int i;
    FILE *fp = fopen(filename, "r");
    int n, m;
    if (!fp) { printf("Cannot open '%s'.\n", filename); return NULL; }
    if (fscanf(fp, "%d %d", &n, &m) != 2 || n <= 0 || m < 0) {
        printf("Bad header line.\n");
        fclose(fp);
        return NULL;
    }
    Graph *g = createGraph(n, m);
    for ( i = 0; i < m; i++) {
        int u, v;
        if (fscanf(fp, "%d %d", &u, &v) != 2 ||
            u < 0 || u >= n || v < 0 || v >= n) {
            printf("Bad edge on line %d.\n", i + 2);
            fclose(fp);
            return NULL;
        }
        addEdge(g, u, v);
    }
    fclose(fp);
    return g;
}

void freeGraph(Graph *g) {
    int i;
    for ( i = 0; i < g->n; i++) {
        Node *p = g->head[i];
        while (p) { Node *t = p->next; free(p); p = t; }
    }
    free(g->head);
    free(g->tail);
    free(g);
}

void printList(Graph *g) {
    int i;
    Node *p=p;
    printf("Adjacency List:\n");
    for ( i = 0; i < g->n; i++) {
        printf("  %d : ", i);
        for (p = g->head[i]; p; p = p->next)
            printf("%d ", p->v);
        printf("\n");
    }
}

/* ---------- DFS (recursive) ---------- */
void dfsRec(Graph *g, int v, int *visited) {
    Node *p=p;
    visited[v] = 1;
    printf("%d ", v);
    for (p= g->head[v]; p; p = p->next)
        if (!visited[p->v])
            dfsRec(g, p->v, visited);
}

/* ---------- DFS (explicit stack) ----------
   Each stack entry remembers a vertex and the next neighbour to try,
   so the visiting order is identical to the recursive version. */
typedef struct {
    int v;
    Node *next;
} Frame;

void dfsStack(Graph *g, int start, int *visited) {
    Frame *stack = malloc(g->n * sizeof(Frame));
    int top = 0;

    visited[start] = 1;
    printf("%d ", start);
    stack[top].v = start;
    stack[top].next = g->head[start];
    top++;

    while (top > 0) {
        Frame *f = &stack[top - 1];
        if (f->next == NULL) {        /* no neighbours left: pop */
            top--;
            continue;
        }
        int w = f->next->v;
        f->next = f->next->next;
        if (!visited[w]) {            /* visit and push */
            visited[w] = 1;
            printf("%d ", w);
            stack[top].v = w;
            stack[top].next = g->head[w];
            top++;
        }
    }
    free(stack);
}

/* ---------- BFS (queue) ---------- */
void bfs(Graph *g, int start, int *visited) {
    int *queue = malloc(g->n * sizeof(int));
    int front = 0, rear = 0;
Node *p=p;
    visited[start] = 1;
    queue[rear++] = start;
    while (front < rear) {
        int v = queue[front++];       /* dequeue */
        printf("%d ", v);
        for (p = g->head[v]; p; p = p->next) {
            if (!visited[p->v]) {
                visited[p->v] = 1;    /* mark when enqueued */
                queue[rear++] = p->v;
            }
        }
    }
    free(queue);
}

/* ---------- connected components (using BFS) ---------- */
int countComponents(Graph *g) {
    int *visited = calloc(g->n, sizeof(int));
    int count = 0;
    int v;
    for ( v = 0; v < g->n; v++) {
        if (!visited[v]) {
            count++;
            printf("  Component %d: ", count);
            bfs(g, v, visited);
            printf("\n");
        }
    }
    free(visited);
    return count;
}

/* ---------- main ---------- */
int main(int argc, char *argv[]) {
    char filename[256];
    int start;
int i,j;
    if (argc > 1) snprintf(filename, sizeof(filename), "%s", argv[1]);
    else {
        printf("Enter file name: ");
        if (scanf("%255s", filename) != 1) return 1;
    }

    Graph *g = readGraph(filename);
    if (!g) return 1;
    printf("Graph loaded: %d vertices, %d edges\n\n", g->n, g->m);
    printList(g);

    printf("\nEnter start vertex (0-%d): ", g->n - 1);
    while (scanf("%d", &start) != 1 || start < 0 || start >= g->n) {
        while (getchar() != '\n');
        printf("Invalid. Enter start vertex (0-%d): ", g->n - 1);
    }

    int *visited = calloc(g->n, sizeof(int));
    printf("\nDFS (recursive): ");
    dfsRec(g, start, visited);

    for ( i = 0; i < g->n; i++) visited[i] = 0;
    printf("\nDFS (stack)    : ");
    dfsStack(g, start, visited);

    for ( i = 0; i < g->n; i++) visited[i] = 0;
    printf("\nBFS (queue)    : ");
    bfs(g, start, visited);

    printf("\n\nConnected components (BFS):\n");
    int c = countComponents(g);
    printf("Number of connected components = %d\n", c);

    free(visited);
    freeGraph(g);
    return 0;
}
