#include "../../include/crypto.h"
#include <fcntl.h>
#include <unistd.h>

static int hex_value(char c)
{
    if (c >= '0' && c <= '9')
        return (c - '0');
    if (c >= 'a' && c <= 'f')
        return (c - 'a' + 10);
    if (c >= 'A' && c <= 'F')
        return (c - 'A' + 10);
    return (-1);
}

static size_t str_len(const char *s)
{
    size_t len;

    len = 0;
    while (s[len])
        len++;
    return (len);
}

void generate_key(uint8_t *key, size_t len)
{
    int fd = open("/dev/urandom", O_RDONLY);
    if (fd < 0)
        return;

    read(fd, key, len);
    close(fd);
}

int parse_key_argument(const char *arg, uint8_t *key, size_t len)
{
    size_t arg_len;
    size_t i;
    int hi;
    int lo;

    if (!arg || !key)
        return (0);
    arg_len = str_len(arg);
    if (arg_len == len)
    {
        for (i = 0; i < len; i++)
            key[i] = (uint8_t)arg[i];
        return (1);
    }
    if (arg_len != len * 2)
        return (0);
    i = 0;
    while (i < len)
    {
        hi = hex_value(arg[i * 2]);
        lo = hex_value(arg[(i * 2) + 1]);
        if (hi < 0 || lo < 0)
            return (0);
        key[i] = (uint8_t)((hi << 4) | lo);
        i++;
    }
    return (1);
}
