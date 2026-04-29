#include <thread>
#include <vector>
#include "imgproc.h"

inline int idx(int x, int y, int w, int c)
{
    return (y * w + x) * c;
}

void gaussian_worker(uint8_t* in, uint8_t* out,
    int w, int h, int c,
    int startY, int endY)
{
    for (int y = startY; y < endY; y++)
    {
        for (int x = 1; x < w - 1; x++)
        {
            for (int ch = 0; ch < 3; ch++)
            {
                int p = idx(x, y, w, c) + ch;

                int sum =
                    in[p - w * c - c] * 1 + in[p - w * c] * 2 + in[p - w * c + c] * 1 +
                    in[p - c] * 2 + in[p] * 4 + in[p + c] * 2 +
                    in[p + w * c - c] * 1 + in[p + w * c] * 2 + in[p + w * c + c] * 1;

                out[p] = sum / 16;
            }
        }
    }
}

void gaussian_multithread(uint8_t* in, uint8_t* out,
    int w, int h, int c,
    int threads)
{
    std::vector<std::thread> th;

    int chunk = (h - 2) / threads;

    for (int i = 0; i < threads; i++)
    {
        int startY = 1 + i * chunk;
        int endY = (i == threads - 1) ? (h - 1) : (startY + chunk);

        th.emplace_back(gaussian_worker,
            in, out,
            w, h, c,
            startY, endY);
    }

    for (auto& t : th)
        t.join();
}