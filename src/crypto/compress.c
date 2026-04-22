#include "../../include/compress.h"
#include <stdlib.h>

static size_t count_run(const uint8_t *data, size_t size, size_t start)
{
    size_t run_len;

    run_len = 1;
    while (start + run_len < size &&
           run_len < 128 &&
           data[start] == data[start + run_len])
    {
        run_len++;
    }
    return (run_len);
}

uint8_t *compress_section64(const uint8_t *data, size_t size, size_t *compressed_size)
{
    uint8_t *out;
    size_t in;
    size_t out_idx;

    if (!data || !compressed_size)
        return (NULL);
    out = malloc((size * 2) + 1);
    if (!out)
        return (NULL);
    in = 0;
    out_idx = 0;
    while (in < size)
    {
        size_t run_len;
        size_t literal_start;
        size_t literal_len;

        run_len = count_run(data, size, in);
        if (run_len >= 3)
        {
            out[out_idx++] = 0x80 | (uint8_t)(run_len - 1);
            out[out_idx++] = data[in];
            in += run_len;
            continue;
        }
        literal_start = in;
        literal_len = 0;
        while (in < size && literal_len < 128)
        {
            run_len = count_run(data, size, in);
            if (run_len >= 3)
                break;
            in++;
            literal_len++;
        }
        out[out_idx++] = (uint8_t)(literal_len - 1);
        for (size_t i = 0; i < literal_len; i++)
            out[out_idx++] = data[literal_start + i];
    }
    *compressed_size = out_idx;
    return (out);
}
