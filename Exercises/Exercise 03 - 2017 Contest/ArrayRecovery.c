/*
Task: https://app.codility.com/programmers/trainings/3/array_recovery/
Score: https://app.codility.com/demo/results/trainingARQ67A-N5S/

Strategy:
• Monotonic stack instead of explicit array construction.
Rather than physically building arrays A, perform a single left-to-right pass over array B, maintaining a stack of 
active element groups—each defined by a range (low, high, count) that have not yet been "covered" by a smaller value 
appearing to their right.

• Grouping identical neighbors (count++). 
When consecutive values ​​in B are equal (B[i] == B[i - 1]), the corresponding elements in A must form a non-increasing 
sequence over the same interval; therefore merge them into a single block with a size of k.

• Fixing exact values ​​upon an increase (B[i] > B[i - 1]). 
An increase in B implies that the element at the top of the stack must take on the exact value B[i] (extract one 
instance and "lock" it as a fixed block [B[i], B[i]]), while a new element is pushed onto the stack with a minimum 
value of B[i] + 1.

• Popping from the stack and imposing an upper bound (ceil) upon a decrease (B[i] < B[i - 1]). 
A decrease causes all blocks with a low value greater than B[i] to be popped from the stack, as they have been "covered" 
and will no longer affect subsequent elements. The lowest low value among the popped blocks becomes the upper bound 
(high) for the new element.

• On-the-fly combinatorial counting, performed modulo 10^9 + 7. 
Each time a block is removed from the stack (as well as when the stack is cleared at the end), calculate the number of 
ways to arrange its k elements, chosen from a pool of R = high - low + 1 available numbers, using the formula for 
combinations with repetition (R+k-1 \ k) computed via modular multiplicative inverses (based on Fermat's Little Theorem)
and multiply this into the running total.
*/

#include <stdio.h>
#include <stdlib.h>

#define MOD 1000000007LL

struct Block {
    long long low;
    long long high;
    long long count;
};

long long power(long long base, long long exp) {
    long long res = 1;
    base %= MOD;
    while (exp > 0) {
        if (exp % 2 == 1) res = (res * base) % MOD;
        base = (base * base) % MOD;
        exp /= 2;
    }
    return res;
}

long long modInverse(long long n) {
    return power(n, MOD - 2);
}

long long combinations_with_rep(long long R, long long k) {
    long long num = 1, den = 1;
    for (long long i = 0; i < k; i++) {
        num = (num * ((R + i) % MOD)) % MOD;
        den = (den * (i + 1)) % MOD;
    }
    return (num * modInverse(den)) % MOD;
}

int solution(int B[], int N, int M) {
    int top = -1;
    long long result = 1;
    struct Block *stack = (struct Block *)malloc((N + 1) * sizeof(struct Block));

    stack[++top] = (struct Block){1, M, 1};

    for (int i = 1; i < N; i++) {
        long long curr_b = B[i];
        long long prev_b = B[i - 1];

        if (curr_b > prev_b) {
            if (stack[top].count > 1) {
                stack[top].low = curr_b;
                stack[top].count--;
                stack[++top] = (struct Block){curr_b, curr_b, 1};
            } else {
                stack[top] = (struct Block){curr_b, curr_b, 1};
            }
            stack[++top] = (struct Block){curr_b + 1, M, 1};
        }
        else if (curr_b == prev_b) {
            stack[top].count++;
        }
        else {
            long long ceil = M;
            while (top >= 0 && stack[top].low > curr_b)
            {
                result = (result * combinations_with_rep(stack[top].high - stack[top].low + 1, stack[top].count)) % MOD;
                ceil = stack[top].low;
                top--;
            }

            if (curr_b > 0 && stack[top].low != stack[top].high) {
                if (stack[top].count > 1) {
                    stack[top] = (struct Block){curr_b, stack[top].high, stack[top].count - 1};
                    stack[++top] = (struct Block){curr_b, curr_b, 1};
                } else {
                    stack[top] = (struct Block){curr_b, curr_b, 1};
                }
            }

            stack[++top] = (struct Block){curr_b + 1, ceil, 1};
        }
    }

    while (top >= 0) {
        result = (result * combinations_with_rep(stack[top].high - stack[top].low + 1, stack[top].count)) % MOD;
        top--;
    }

    free(stack);
    return result;
}

int main() {
    int M = 4, B[] = {0, 2, 2}; // 3
    //int M = 10, B[] = {0, 3, 5, 6}; // 4
    //int M = 100000, B[] = {0, 0}; // 49965

    int N = sizeof(B) / sizeof(B[0]);
    
    printf("%d\n", solution(B, N, M));

    return 0;
}