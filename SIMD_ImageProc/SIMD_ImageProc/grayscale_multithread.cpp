#include <thread>
#include <vector>
#include "imgproc.h"

void grayscale_worker(uint8_t* in, uint8_t* out, int start, int end)
{
    for (int i = start; i < end; i += 3)
    {
        uint8_t r = in[i];
        uint8_t g = in[i + 1];
        uint8_t b = in[i + 2];

        uint8_t gray = (uint8_t)((r + g + b) / 3);

        out[i] = gray;
        out[i + 1] = gray;
        out[i + 2] = gray;
    }
}

void grayscale_multithread(uint8_t* in, uint8_t* out, int size, int threads)
{
    std::vector<std::thread> th;
    int chunk = size / threads;

    for (int i = 0; i < threads; i++)
    {
        int start = i * chunk;
        int end = (i == threads - 1) ? size : (i + 1) * chunk;

        th.emplace_back(grayscale_worker, in, out, start, end);
    }

    for (auto& t : th)
        t.join();
}