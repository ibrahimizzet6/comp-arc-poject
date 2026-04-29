#include "imgproc.h"

inline int idx(int x, int y, int w, int c)
{
    return (y * w + x) * c;
}

void gaussian_single(uint8_t* in, uint8_t* out, int w, int h, int c)
{
    for (int y = 1; y < h - 1; y++)
    {
        for (int x = 1; x < w - 1; x++)
        {
            for (int ch = 0; ch < 3; ch++)
            {
                int i = idx(x, y, w, c) + ch;

                int sum =
                    in[i - w * c - c] * 1 + in[i - w * c] * 2 + in[i - w * c + c] * 1 +
                    in[i - c] * 2 + in[i] * 4 + in[i + c] * 2 +
                    in[i + w * c - c] * 1 + in[i + w * c] * 2 + in[i + w * c + c] * 1;

                out[i] = sum / 16;
            }
        }
    }
}