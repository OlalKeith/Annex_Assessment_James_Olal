#include <stdio.h>
#include <math.h>

long pthFactor(long n, long p) {
    long factors[200000];
    long count = 0;

    for (long i = 1; i * i <= n; i++) {
        if (n % i == 0) {
            factors[count++] = i;

            if (i != n / i) {
                factors[count++] = n / i;
            }
        }
    }

    //  sort
    for (long i = 0; i < count - 1; i++) {
        for (long j = i + 1; j < count; j++) {
            if (factors[i] > factors[j]) {
                long temp = factors[i];
                factors[i] = factors[j];
                factors[j] = temp;
            }
        }
    }

    if (p > count) {
        return 0;
    }

    return factors[p - 1];
}

int main() {
    printf("%ld\n", pthFactor(10, 3));
    return 0;
}