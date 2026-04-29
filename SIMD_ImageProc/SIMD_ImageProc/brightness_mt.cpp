#include "imgproc.h"
#include <thread>
#include <vector>

void worker(uint8_t* in, uint8_t* out, int start, int end, int val)
{
    for (int i = start; i < end; i++)
    {
        int tmp = in[i] + val;
        if (tmp > 255) tmp = 255;
        if (tmp < 0) tmp = 0;
        out[i] = tmp;
    }
}

void brightness_multithread(uint8_t* in, uint8_t* out, int size, int val, int threads)
{
    std::vector<std::thread> th;

    int chunk = size / threads;

    for (int i = 0; i < threads; i++)
    {
        int start = i * chunk;
        int end = (i == threads - 1) ? size : (i + 1) * chunk;

        th.emplace_back(worker, in, out, start, end, val);
    }

    for (auto& t : th)
        t.join();
}