/*
Task: https://app.codility.com/programmers/trainings/2/tree_product/
Score: https://app.codility.com/demo/results/trainingRUPNYZ-XG5/

Strategy:
1. Data organization (Graph):
Converting raw edge pairs into an adjacency list—which is more efficient for traversal—and designating an
arbitrary root (e.g., 0).
2. Calculating subtree sizes (DFS):
Using a single depth-first search (DFS) pass to determine the number of vertices in the branch rooted at each
vertex u (size[u]). From this point on, the specific structure of the edges is no longer relevant; operations are
performed solely on numerical values.
3. Determining the maximum across 3 scenarios (0, 1, and 2 cuts):
Comparing results for the entire tree (0 cuts), the optimal split into two parts (1 cut), and the optimal split
into three parts (2 cuts — accounting for whether the cuts are nested along the same branch or located on
separate branches).
4. Handling large numbers:
Performing all multiplications using 64-bit arithmetic (long long) and converting the final result into a text
format.
*/

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int *head, *edges, *size, *tin, *tout, timer;

void dfs(int u, int parent) {
    size[u] = 1;
    tin[u] = timer++;

    for (int i = head[u]; i < head[u + 1]; i++) {
        int v = edges[i];
        if (v != parent) {
            dfs(v, u);
            size[u] += size[v];
        }
    }

    tout[u] = timer;
}

char * solution(int A[], int B[], int N) {
    int *count = (int *)calloc(N + 1, sizeof(int));

    for (int i = 0; i < N; i++) {
        count[A[i]]++;
        count[B[i]]++;
    }

    head = (int *)malloc((N + 2) * sizeof(int));
    
    head[0] = 0;
    for (int i = 1; i < N + 2; i++) {
        head[i] = head[i - 1] + count[i - 1];
    }

    free(count);

    int *cursor = (int *)malloc((N + 2) * sizeof(int));
    memcpy(cursor, head, (N + 2) * sizeof(int));

    edges = (int *)malloc((2 * N) * sizeof(int));

    for (int i = 0; i < N; i++) {
        edges[cursor[A[i]]] = B[i];
        cursor[A[i]]++;

        edges[cursor[B[i]]] = A[i];
        cursor[B[i]]++;
    }

    free(cursor);

    size = (int *)malloc((N + 1) * sizeof(int));
    tin = (int *)malloc((N + 1) * sizeof(int));
    tout = (int *)malloc((N + 1) * sizeof(int));

    timer = 0;
    dfs(0, -1);

    free(head);
    free(edges);

    long long V = N + 1;
    long long result = V;

    for (int u = 1; u < N + 1; u++) {
        long long two_areas = (long long)size[u] * (V - size[u]);
        result = (two_areas > result) ? two_areas : result;
    }

    long long a, b, c;

    for (int u = 1; u < N; u++) {
        for (int w = u + 1; w <= N; w++) {
            if (tin[u] < tin[w] && tout[w] <= tout[u]) {
                a = size[w];
                b = size[u] - size[w];
                c = V - size[u];
            } else if (tin[w] < tin[u] && tout[u] <= tout[w]) {
                a = size[u];
                b = size[w] - size[u];
                c = V - size[w];
            } else {
                a = size[u];
                b = size[w];
                c = V - size[u] - size[w];
            }

            long long three_areas = a * b * c;
            result = (three_areas > result) ? three_areas : result;
        }
    }

    free(size);
    free(tin);
    free(tout);

    char *answer = malloc(25);
    sprintf(answer, "%lld", result);
    
    return answer;
}

int main() {
    int A[] = {0, 1, 1, 3, 3, 6, 7},
        B[] = {1, 2, 3, 4, 5, 3, 5};

    //int A[] = {0, 1},
    //    B[] = {1, 2};

    int N = sizeof(A) / sizeof(A[0]);

    printf("%s\n", solution(A, B, N));

    return 0;
}