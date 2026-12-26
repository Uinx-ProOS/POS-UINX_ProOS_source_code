#ifndef PROOS_PCCLIBPP_HPP
#define PROOS_PCCLIBPP_HPP

namespace proos {
    inline int add(int a, int b) { return a + b; }
    inline int sub(int a, int b) { return a - b; }
    inline int abs_val(int x)    { return (x < 0) ? -x : x; }

    inline int strlen_k(const char *s) {
        int n = 0;
        while (s && s[n] != '\0') n++;
        return n;
    }

    inline int streq_k(const char *a, const char *b) {
        while (*a && *b) {
            if (*a != *b) return 0;
            a++; b++;
        }
        return *a == *b;
    }
}

#endif
