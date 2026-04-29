#include <thread>
#include <vector>
#include "imgproc.h"

static inline int IDX(int x, int y, int w, int ch)
{
    return (y * w + x) * 3 + ch;
}

void sobel_worker(uint8_t* in, uint8_t* out, int w, int h, int yStart, int yEnd)
{
    for (int y = yStart; y < yEnd; y++)
    {
        if (y == 0 || y == h - 1) continue;

        for (int x = 1; x < w - 1; x++)
        {
            for (int ch = 0; ch < 3; ch++)
            {
                int gx =
                    -in[IDX(x - 1, y - 1, w, ch)] - 2 * in[IDX(x - 1, y, w, ch)] - in[IDX(x - 1, y + 1, w, ch)]
                    + in[IDX(x + 1, y - 1, w, ch)] + 2 * in[IDX(x + 1, y, w, ch)] + in[IDX(x + 1, y + 1, w, ch)];

                int gy =
                    -in[IDX(x - 1, y - 1, w, ch)] - 2 * in[IDX(x, y - 1, w, ch)] - in[IDX(x + 1, y - 1, w, ch)]
                    + in[IDX(x - 1, y + 1, w, ch)] + 2 * in[IDX(x, y + 1, w, ch)] + in[IDX(x + 1, y + 1, w, ch)];

                int val = abs(gx) + abs(gy);

                if (val > 255) val = 255;

                out[IDX(x, y, w, ch)] = (uint8_t)val;
            }
        }
    }
}

void sobel_multithread(uint8_t* in, uint8_t* out, int w, int h, int c, int threads)
{
    std::vector<std::thread> th;

    // ?? önemli fix: border hariç böl
    int startY = 1;
    int endY = h - 1;

    int chunk = (endY - startY) / threads;

    for (int t = 0; t < threads; t++)
    {
        int y0 = startY + t * chunk;
        int y1 = (t == threads - 1) ? endY : y0 + chunk;

        th.emplace_back(sobel_worker, in, out, w, h, y0, y1);
    }

    for (auto& t : th)
        t.join();
}