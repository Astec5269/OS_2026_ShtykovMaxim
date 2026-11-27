#include "library.h"
#include <math.h>
int gcd(int a, int b)
{
    if (a <= 0 || b <= 0) { return -1; }
    while (b != 0) {
        int remainder = a % b;
        a = b;
        b = remainder;
    }
    return a;
}
float e(int x)
{
    if (x <= 0) { return NAN; }
    return (float)pow(1.0 + 1.0 / x, x);
}
