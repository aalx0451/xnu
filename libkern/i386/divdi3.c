#include <stdint.h>

uint64_t __udivdi3(uint64_t a, uint64_t b);
uint64_t __umoddi3(uint64_t a, uint64_t b);
int64_t __divdi3(int64_t a, int64_t b);
int64_t __moddi3(int64_t a, int64_t b);

static uint64_t udivmod64(uint64_t n, uint64_t d, uint64_t *rem)
{
    uint64_t q = 0;
    uint64_t r = 0;

    if (d == 0) {
        if (rem)
            *rem = 0;
        return 0;
    }
    if (d > n) {
        if (rem)
            *rem = n;
        return 0;
    }
    if (d == n) {
        if (rem)
            *rem = 0;
        return 1;
    }
    if ((d & (d - 1)) == 0) {
        if (rem)
            *rem = n & (d - 1);
        return n >> __builtin_ctzll(d);
    }

    int shift = __builtin_clzll(d) - __builtin_clzll(n);
    d <<= shift;
    r = n;
    for (int i = 0; i <= shift; i++) {
        q <<= 1;
        if (r >= d) {
            r -= d;
            q |= 1;
        }
        d >>= 1;
    }
    if (rem)
        *rem = r;
    return q;
}

uint64_t __udivdi3(uint64_t a, uint64_t b)
{
    return udivmod64(a, b, 0);
}

uint64_t __umoddi3(uint64_t a, uint64_t b)
{
    uint64_t r;
    (void)udivmod64(a, b, &r);
    return r;
}

int64_t __divdi3(int64_t a, int64_t b)
{
    int neg = 0;
    uint64_t ua, ub, q;

    if (a < 0) {
        ua = -(uint64_t)a;
        neg = !neg;
    } else {
        ua = (uint64_t)a;
    }
    if (b < 0) {
        ub = -(uint64_t)b;
        neg = !neg;
    } else {
        ub = (uint64_t)b;
    }
    q = udivmod64(ua, ub, 0);
    return neg ? (int64_t)-q : (int64_t)q;
}

int64_t __moddi3(int64_t a, int64_t b)
{
    int neg = 0;
    uint64_t ua, ub, r;

    if (a < 0) {
        ua = -(uint64_t)a;
        neg = 1;
    } else {
        ua = (uint64_t)a;
    }
    ub = (b < 0) ? -(uint64_t)b : (uint64_t)b;
    (void)udivmod64(ua, ub, &r);
    return neg ? (int64_t)-r : (int64_t)r;
}
