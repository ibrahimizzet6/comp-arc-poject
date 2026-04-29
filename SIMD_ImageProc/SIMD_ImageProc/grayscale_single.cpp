#include "imgproc.h"

void grayscale_single(uint8_t* in, uint8_t* out, int size)
{
    for (int i = 0; i < size; i += 3)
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