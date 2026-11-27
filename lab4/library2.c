#include "library.h"
#include <math.h>
int gcd(int a, int b)
{
    if (a <= 0 || b <= 0) { return -1; }
    int d = a < b ? a : b;
    while (d > 1) {
        if (a % d == 0 && b % d == 0) { return d; }
        --d;
    }
    return 1;
}
float e(int x)
{
    if (x <= 0) { return NAN; }
    double sum = 1.0;
    double term = 1.0;
    for (int n = 1; n <= x; ++n) {
        term /= n;
        double next = sum + term;
        if (next == sum) { break; }
        sum = next;
    }
    return (float)sum;
}
