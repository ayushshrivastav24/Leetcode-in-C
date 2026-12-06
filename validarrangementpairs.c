
#include <stdlib.h>

#define MAXV 200005

typedef struct {
    int to, next;
} Edge;

static Edge edges[MAXV];
static int head[MAXV];
static int in[MAXV], out[MAXV];
static int values[MAXV];
static int nodes[MAXV], path[MAXV];

static int cmp(const void *a, const void *b) {
    int x = *(const int *)a;
    int y = *(const int *)b;
    return (x > y) - (x < y);
}

static int getId(int x, int count) {
    int l = 0, r = count - 1;

    while (l <= r) {
        int mid = l + (r - l) / 2;

        if (values[mid] == x)
            return mid;
        if (values[mid] < x)
            l = mid + 1;
        else
            r = mid - 1;
    }
    return -1;
}

int** validArrangement(int** pairs, int pairsSize,
                       int* pairsColSize, int* returnSize,
                       int** returnColumnSizes) {

    int n = pairsSize;
    int v = 0;

    // Coordinate compression
    for (int i = 0; i < n; i++) {
        values[v++] = pairs[i][0];
        values[v++] = pairs[i][1];
    }

    qsort(values, v, sizeof(int), cmp);

    int count = 0;
    for (int i = 0; i < v; i++) {
        if (count == 0 || values[i] != values[count - 1])
            values[count++] = values[i];
    }

    for (int i = 0; i < count; i++) {
        head[i] = -1;
        in[i] = out[i] = 0;
    }

    int from[MAXV], to[MAXV];
    int edgeCount = 0;

    for (int i = 0; i < n; i++) {
        int u = getId(pairs[i][0], count);
        int w = getId(pairs[i][1], count);

        from[i] = u;
        to[i] = w;

        edges[edgeCount].to = w;
        edges[edgeCount].next = head[u];
        head[u] = edgeCount++;

        out[u]++;
        in[w]++;
    }

    int start = from[0];

    for (int i = 0; i < count; i++) {
        if (out[i] - in[i] == 1) {
            start = i;
            break;
        }
    }

    // Iterative Hierholzer
    int top = 0, pathSize = 0;
    nodes[top++] = start;

    while (top > 0) {
        int u = nodes[top - 1];

        if (head[u] != -1) {
            int e = head[u];
            head[u] = edges[e].next;
            nodes[top++] = edges[e].to;
        } else {
            path[pathSize++] = nodes[--top];
        }
    }

    int **ans = malloc(n * sizeof(int *));
    *returnColumnSizes = malloc(n * sizeof(int));

    for (int i = 0; i < n; i++) {
        ans[i] = malloc(2 * sizeof(int));
        (*returnColumnSizes)[i] = 2;

        ans[i][0] = values[path[pathSize - 1 - i]];
        ans[i][1] = values[path[pathSize - 2 - i]];
    }

    *returnSize = n;
    return ans;
}
