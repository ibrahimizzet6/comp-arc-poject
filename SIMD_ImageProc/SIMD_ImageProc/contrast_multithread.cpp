#include <thread>
#include <vector>
#include "imgproc.h"

void contrast_worker(uint8_t* in, uint8_t* out, int start, int end, uint8_t minVal, int range)
{
    for (int i = start; i < end; i++)
    {
        int val = (in[i] - minVal) * 255 / range;

        if (val < 0) val = 0;
        if (val > 255) val = 255;

        out[i] = (uint8_t)val;
    }
}

void contrast_multithread(uint8_t* in, uint8_t* out, int size, int threads)
{
    // ===== MIN-MAX (local safe) =====
    uint8_t minVal = 255;
    uint8_t maxVal = 0;

    for (int i = 0; i < size; i++)
    {
        if (in[i] < minVal) minVal = in[i];
        if (in[i] > maxVal) maxVal = in[i];
    }

    int range = maxVal - minVal;
    if (range == 0) range = 1;

    // ===== THREAD SPLIT =====
    std::vector<std::thread> th;
    int chunk = size / threads;

    for (int t = 0; t < threads; t++)
    {
        int start = t * chunk;
        int end = (t == threads - 1) ? size : (t + 1) * chunk;

        th.emplace_back(contrast_worker, in, out, start, end, minVal, range);
    }

    for (auto& x : th)
        x.join();
}