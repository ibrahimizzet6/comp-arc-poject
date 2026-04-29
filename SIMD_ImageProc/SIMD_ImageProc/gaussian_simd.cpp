#include <immintrin.h>
#include "imgproc.h"

inline int idx(int x, int y, int w, int c)
{
    return (y * w + x) * c;
}

void gaussian_simd(uint8_t* in, uint8_t* out, int w, int h, int c)
{
    for (int y = 1; y < h - 1; y++)
    {
        for (int x = 1; x < w - 1; x++)
        {
            int i = idx(x, y, w, c);

            for (int ch = 0; ch < 3; ch++)
            {
                int p = i + ch;

                int sum =
                    in[p - w * c - c] * 1 + in[p - w * c] * 2 + in[p - w * c + c] * 1 +
                    in[p - c] * 2 + in[p] * 4 + in[p + c] * 2 +
                    in[p + w * c - c] * 1 + in[p + w * c] * 2 + in[p + w * c + c] * 1;

                out[p] = sum / 16;
            }
        }
    }
}