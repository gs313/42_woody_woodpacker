#include "../../include/util.h"

void *ft_memcpy(void *dst, const void *src, size_t n)
{
    size_t i = 0;
    unsigned char *d = dst;
    const unsigned char *s = src;

    while (i < n)
    {
        d[i] = s[i];
        i++;
    }
    return dst;
}

int ft_memcmp(const void *s1, const void *s2, size_t n)
{
    size_t i = 0;
    const unsigned char *a = s1;
    const unsigned char *b = s2;

    while (i < n)
    {
        if (a[i] != b[i])
            return (a[i] - b[i]);
        i++;
    }
    return 0;
}

int ft_strcmp(const char *s1, const char *s2)
{
    size_t i = 0;

    while (s1[i] && s2[i])
    {
        if (s1[i] != s2[i])
            return (s1[i] - s2[i]);
        i++;
    }
    return (s1[i] - s2[i]);
}
