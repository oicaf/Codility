/*
Task: https://app.codility.com/programmers/trainings/2/hilbert_maze/
Score: https://app.codility.com/demo/results/training245V8T-2TE/

Strategy:
A* method/algorithm used.
*/

#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

typedef struct {
    int x;
    int y;
} point;

struct node {
    int x;
    int y;
    int g;
    int h;
};

point rot(int n, point p, int rx, int ry)
{
    if (ry == 0) {
        if (rx == 1) {
            p.x = n - 1 - p.x;
            p.y = n - 1 - p.y;
        }

        int t = p.x;
        p.x = p.y;
        p.y = t;
    }

    return p;
}

int xy2d(int order, int x, int y)
{
    int rx, ry, s, d = 0;

    point p;
    p.x = x;
    p.y = y;

    for (s = (1 << (order - 1)); s > 0; s /= 2) {

        rx = (p.x & s) > 0;
        ry = (p.y & s) > 0;

        d += s * s * ((3 * rx) ^ ry);

        p = rot(s, p, rx, ry);
    }

    return d;
}

point d2xy(int order, int d)
{
    int rx, ry, s;
    int t = d;

    point p;
    p.x = 0;
    p.y = 0;

    for (s = 1; s < (1 << order); s *= 2) {
        rx = 1 & (t / 2);
        ry = 1 & (t ^ rx);

        p = rot(s, p, rx, ry);

        p.x += s * rx;
        p.y += s * ry;

        t /= 4;
    }

    return p;
}

bool is_rock(int N, int x, int y) {
    int M = (1 << (N + 1)) + 1;
    int mid = 1 << N;

    if (x == 0 || x == M - 1 || y == 0 || y == M - 1)
        return 0;
    else if (x == mid && y == mid)
        return 0;
    else if ((x == mid && y == mid + 1) || (x == 1 && y == mid) || (x == M - 2 && y == mid))
        return 1;
    else {
        int d = xy2d(N, (x - 1) / 2, (y - 1) / 2);
        point p = d2xy(N, d);
        p.x = 2 * p.x + 1;
        p.y = 2 * p.y + 1;
        if (p.x == x && p.y == y)
            return 1;
        else {
            point p1 = d2xy(N, d + 1);
            p1.x = 2 * p1.x + 1;
            p1.y = 2 * p1.y + 1;
            if (x == (p.x + p1.x) / 2 && y == (p.y + p1.y) / 2)
                return 1;
            if (d == 0)
                return 0;
            p1 = d2xy(N, d - 1);
            p1.x = 2 * p1.x + 1;
            p1.y = 2 * p1.y + 1;
            if (x == (p.x + p1.x) / 2 && y == (p.y + p1.y) / 2)
                return 1;
            else
                return 0;
        }
    }
}

void heapify_up(struct node heap[], int size) {
    while (size > 0) {
        int parent = (size - 1) / 2;
        if (heap[parent].g + heap[parent].h <= heap[size].g + heap[size].h)
            break;
        struct node tmp = heap[parent];
        heap[parent] = heap[size];
        heap[size] = tmp;
        size = parent;
    }
}

void heapify_down(struct node heap[], int size) {
    int i = 0;
    while (1) {
        int left  = 2 * i + 1;
        int right = 2 * i + 2;
        int smallest = i;

        if (left < size && heap[left].g + heap[left].h < heap[smallest].g + heap[smallest].h)
            smallest = left;
        if (right < size && heap[right].g + heap[right].h < heap[smallest].g + heap[smallest].h)
            smallest = right;
        if (smallest == i)
            break;

        struct node tmp = heap[i];
        heap[i] = heap[smallest];
        heap[smallest] = tmp;
        i = smallest;
    }
}

int solution(int N, int A, int B, int C, int D) {
    int i, j;
    int capacity = 16000;
    struct node *heap = malloc(capacity * sizeof(struct node));
    bool **visited = malloc(capacity * sizeof(bool *));
    for (i = 0; i < capacity; i++)
        visited[i] = malloc(capacity * sizeof(bool));

    for (i = 0; i < capacity; i++)
        for (j = 0; j < capacity; j++)
            visited[i][j] = 0;

    heap[0].x = A;
    heap[0].y = B;
    heap[0].g = 0;
    heap[0].h = abs(A - C) + abs(B - D);
    int size = 1;
    int boundary = (1 << (N + 1)) + 1;

    while (size > 0) {
        if (heap[0].x == C && heap[0].y == D)
            return heap[0].g;

        int x = heap[0].x;
        int y = heap[0].y;
        int g = heap[0].g;
        visited[x][y] = 1;
        heap[0].x = heap[size - 1].x;
        heap[0].y = heap[size - 1].y;
        heap[0].g = heap[size - 1].g;
        heap[0].h = heap[size - 1].h;
        size--;
        if (size > 1)
            heapify_down(heap, size);
        bool rock;
        if (x - 1 >= 0) {
            rock = is_rock(N, x - 1, y);
            if (!rock && visited[x - 1][y] != 1) {
                heap[size].x = x - 1;
                heap[size].y = y;
                heap[size].g = g + 1;
                heap[size].h = abs((x - 1) - C) + abs(y - D);
                size++;
                heapify_up(heap, size - 1);
            }
        }
        if (x + 1 < boundary) {
            rock = is_rock(N, x + 1, y);
            if (!rock && visited[x + 1][y] != 1) {
                heap[size].x = x + 1;
                heap[size].y = y;
                heap[size].g = g + 1;
                heap[size].h = abs((x + 1) - C) + abs(y - D);
                size++;
                heapify_up(heap, size - 1);
            }
        }
        if (y - 1 >= 0) {
            rock = is_rock(N, x, y - 1);
            if (!rock && visited[x][y - 1] != 1) {
                heap[size].x = x;
                heap[size].y = y - 1;
                heap[size].g = g + 1;
                heap[size].h = abs(x - C) + abs((y - 1) - D);
                size++;
                heapify_up(heap, size - 1);
            }
        }
        if (y + 1 < boundary) {
            rock = is_rock(N, x, y + 1);
            if (!rock && visited[x][y + 1] != 1) {
                heap[size].x = x;
                heap[size].y = y + 1;
                heap[size].g = g + 1;
                heap[size].h = abs(x - C) + abs((y + 1) - D);
                size++;
                heapify_up(heap, size - 1);
            }
        }
    }
}

int main() {
    int N = 1, A = 2, B = 1, C = 3, D = 4; // 8
    //int N = 2, A = 2, B = 5, C = 6, D = 6; // 7
    //int N = 3, A = 6, B = 6, C = 10, D = 13; // 39
    
    printf("%d\n", solution(N, A, B, C, D));

    return 0;
}