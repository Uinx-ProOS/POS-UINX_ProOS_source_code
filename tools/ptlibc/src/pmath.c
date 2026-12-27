#include "../include/pmath.h"

double p_fabs(double x) { return x < 0.0 ? -x : x; }

double p_floor(double x) {
    long long i = (long long)x;
    return (x < (double)i) ? (double)(i - 1) : (double)i;
}

double p_ceil(double x) {
    long long i = (long long)x;
    return (x > (double)i) ? (double)(i + 1) : (double)i;
}

double p_sqrt(double x) {
    if (x <= 0.0) return 0.0;
    double g = x > 1.0 ? x * 0.5 : 1.0;
    for (int i = 0; i < 32; i++) {
        double ng = 0.5 * (g + x / g);
        if (p_fabs(ng - g) < 1e-12) break;
        g = ng;
    }
    return g;
}

double p_pow(double base, int exp) {
    if (exp == 0) return 1.0;
    int neg = exp < 0;
    unsigned int e = neg ? (unsigned int)(-exp) : (unsigned int)exp;
    double res = 1.0, b = base;
    while (e > 0) {
        if (e & 1u) res *= b;
        b *= b;
        e >>= 1;
    }
    return neg ? (1.0 / res) : res;
}

static double wrap_pi(double x) {
    const double PI = 3.14159265358979323846;
    const double TWO_PI = 6.28318530717958647692;
    while (x > PI) x -= TWO_PI;
    while (x < -PI) x += TWO_PI;
    return x;
}

double p_sin(double x) {
    x = wrap_pi(x);
    double term = x, sum = x;
    for (int n = 1; n <= 9; n++) {
        term *= (-x * x) / (double)((2 * n) * (2 * n + 1));
        sum += term;
    }
    return sum;
}

double p_cos(double x) {
    x = wrap_pi(x);
    double term = 1.0, sum = 1.0;
    for (int n = 1; n <= 9; n++) {
        term *= (-x * x) / (double)((2 * n - 1) * (2 * n));
        sum += term;
    }
    return sum;
}
