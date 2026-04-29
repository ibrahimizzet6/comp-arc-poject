#include "imgproc.h"
#include <cmath>

void sobel_single(uint8_t* in, uint8_t* out, int w, int h, int c)
{
    auto idx = [&](int x, int y, int ch)
        {
            return (y * w + x) * 3 + ch;
        };

    for (int y = 1; y < h - 1; y++)
        for (int x = 1; x < w - 1; x++)
            for (int ch = 0; ch < 3; ch++)
            {
                int gx =
                    -in[idx(x - 1, y - 1, ch)] - 2 * in[idx(x - 1, y, ch)] - in[idx(x - 1, y + 1, ch)]
                    + in[idx(x + 1, y - 1, ch)] + 2 * in[idx(x + 1, y, ch)] + in[idx(x + 1, y + 1, ch)];

                int gy =
                    -in[idx(x - 1, y - 1, ch)] - 2 * in[idx(x, y - 1, ch)] - in[idx(x + 1, y - 1, ch)]
                    + in[idx(x - 1, y + 1, ch)] + 2 * in[idx(x, y + 1, ch)] + in[idx(x + 1, y + 1, ch)];

                int val = (int)sqrt(gx * gx + gy * gy);
                if (val > 255) val = 255;

                out[idx(x, y, ch)] = (uint8_t)val;
            }
}