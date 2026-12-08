/*
Task: https://app.codility.com/programmers/trainings/3/diamonds_count/
Score: https://app.codility.com/demo/results/training7EGY88-PKH/

Strategy:
1. Group the points by their x-coordinate (and also by y-coordinate, to facilitate quick lookups).
2. For each pair of points sharing the same x-coordinate (provided the difference between their y-coordinates is even),
determine the midpoint (ym) and the required offset (dx).
3. Check whether points at (x - dx, ym) and (x + dx, ym) exist; if both are present, you have found a diamond.
*/

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    int x;
    int y;
} Point;

int cmp_by_x(const void *a, const void *b) {
    const Point *pa = (const Point *)a;
    const Point *pb = (const Point *)b;
    
    if (pa->x < pb->x) return -1;
    if (pa->x > pb->x) return 1;
    
    if (pa->y < pb->y) return -1;
    if (pa->y > pb->y) return 1;

    return 0;
}

int cmp_by_y(const void *a, const void *b) {
    const Point *pa = (const Point *)a;
    const Point *pb = (const Point *)b;
    
    if (pa->y < pb->y) return -1;
    if (pa->y > pb->y) return 1;
    
    if (pa->x < pb->x) return -1;
    if (pa->x > pb->x) return 1;

    return 0;
}

int solution(int X[], int Y[], int N) {
    int max_y = 0;
    for (int i = 0; i < N; i++)
        if (Y[i] > max_y) max_y = Y[i];

    int *count_y = (int *)calloc(max_y + 1, sizeof(int));
    for (int i = 0; i < N; i++)
        count_y[Y[i]]++;

    int X1[N], Y1[N];
    memcpy(X1, X, N * sizeof(int));
    memcpy(Y1, Y, N * sizeof(int));

    Point points[N];
    for (int i = 0; i < N; i++) {
        points[i].x = X[i];
        points[i].y = Y[i];
    }

    qsort(points, N, sizeof(Point), cmp_by_x);

    for (int i = 0; i < N; i++) {
        X[i] = points[i].x;
        Y[i] = points[i].y;
    }

    qsort(points, N, sizeof(Point), cmp_by_y);

    for (int i = 0; i < N; i++) {
        X1[i] = points[i].x;
        Y1[i] = points[i].y;
    }

    int diamonds = 0;
    for (int i = 0; i < N-1; i++) {
        for (int j = i+1; j < N; j++) {
            if (X[i] == X[j] && (Y[j] - Y[i]) % 2 == 0) {
                int ym = (Y[i] + Y[j]) / 2;
                if (count_y[ym] < 2)
                    continue;
                for (int k = 0; Y1[k] <= ym; k++) {
                    if (Y1[k] == ym && X1[k] < X[i]) {
                        int dx = X[i] - X1[k];
                        for (int l = k+1; Y1[l] == ym; l++) {
                            if (X1[l] == X[i] + dx) {
                                diamonds++;
                                break;
                            }
                        }
                    }
                }
            }
        }
    }

    free(count_y);
    return diamonds;
}

int main() {
    int X[] = {1, 1, 2, 2, 2, 3, 3}; // 2
    int Y[] = {3, 4, 1, 3, 5, 3, 4};

    //int X[] = {1, 2, 3, 3, 2, 1}; // 0
    //int Y[] = {1, 1, 1, 2, 2, 2};

    int N = sizeof(X) / sizeof(X[0]);

    printf("%d\n", solution(X, Y, N));

    return 0;
}
