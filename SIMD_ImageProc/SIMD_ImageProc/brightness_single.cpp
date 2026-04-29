#include "imgproc.h"

void brightness_single(uint8_t* in, uint8_t* out, int size, int val)
{
    for (int i = 0; i < size; i++)
    {
        int tmp = in[i] + val;
        if (tmp > 255) tmp = 255;
        if (tmp < 0) tmp = 0;
        out[i] = tmp;
    }
}