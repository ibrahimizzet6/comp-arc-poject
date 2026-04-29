#include "imgproc.h"

void contrast_single(uint8_t* in, uint8_t* out, int size)
{
    uint8_t minVal = 255;
    uint8_t maxVal = 0;

    // ================= MIN-MAX =================
    for (int i = 0; i < size; i++)
    {
        if (in[i] < minVal) minVal = in[i];
        if (in[i] > maxVal) maxVal = in[i];
    }

    int range = maxVal - minVal;
    if (range == 0) range = 1;

    // ================= STRETCH =================
    for (int i = 0; i < size; i++)
    {
        int val = (in[i] - minVal) * 255 / range;

        // manual clamp (C++ safe)
        if (val < 0) val = 0;
        if (val > 255) val = 255;

        out[i] = (uint8_t)val;
    }
}