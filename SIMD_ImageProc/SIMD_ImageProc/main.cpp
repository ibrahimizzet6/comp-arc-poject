#include <iostream>
#include <vector>
#include <immintrin.h>
#include <ctime>
#include "imgproc.h"


#define W 1920
#define H 1080
#define C 3

int main()
{
    srand((unsigned)time(nullptr));

    int size = W * H * C;

    // ================= BASE IMAGE =================
    std::vector<uint8_t> base(size);

    for (int i = 0; i < size; i++)
        base[i] = rand() % 256;

    unsigned long long start, end;

    // =========================================================
    // ================= BRIGHTNESS ============================
    // =========================================================
    {
        std::vector<uint8_t> input = base;
        std::vector<uint8_t> output(size);

        for (int i = 0; i < 5; i++)
            brightness_simd(input.data(), output.data(), size, 30);

        start = __rdtsc();
        brightness_single(input.data(), output.data(), size, 30);
        end = __rdtsc();
        std::cout << "Brightness Single: " << (end - start) << " cycles\n";

        start = __rdtsc();
        brightness_simd(input.data(), output.data(), size, 30);
        end = __rdtsc();
        std::cout << "Brightness SIMD: " << (end - start) << " cycles\n";

        start = __rdtsc();
        brightness_multithread(input.data(), output.data(), size, 30, 6);
        end = __rdtsc();
        std::cout << "Brightness MT: " << (end - start) << " cycles\n";
    }

    // =========================================================
    // ================= GRAYSCALE =============================
    // =========================================================
    {
        std::vector<uint8_t> input = base;
        std::vector<uint8_t> output(size);

        for (int i = 0; i < 5; i++)
            grayscale_simd(input.data(), output.data(), size);

        start = __rdtsc();
        grayscale_single(input.data(), output.data(), size);
        end = __rdtsc();
        std::cout << "Grayscale Single: " << (end - start) << " cycles\n";

        start = __rdtsc();
        grayscale_simd(input.data(), output.data(), size);
        end = __rdtsc();
        std::cout << "Grayscale SIMD: " << (end - start) << " cycles\n";

        start = __rdtsc();
        grayscale_multithread(input.data(), output.data(), size, 6);
        end = __rdtsc();
        std::cout << "Grayscale MT: " << (end - start) << " cycles\n";
    }

    // =========================================================
    // ================= GAUSSIAN BLUR =========================
    // =========================================================
    {
        std::vector<uint8_t> input = base;
        std::vector<uint8_t> output(size);

        for (int i = 0; i < 5; i++)
            gaussian_simd(input.data(), output.data(), W, H, C);

        start = __rdtsc();
        gaussian_single(input.data(), output.data(), W, H, C);
        end = __rdtsc();
        std::cout << "Gaussian Single: " << (end - start) << " cycles\n";

        start = __rdtsc();
        gaussian_simd(input.data(), output.data(), W, H, C);
        end = __rdtsc();
        std::cout << "Gaussian SIMD: " << (end - start) << " cycles\n";

        start = __rdtsc();
        gaussian_multithread(input.data(), output.data(), W, H, C, 6);
        end = __rdtsc();
        std::cout << "Gaussian MT: " << (end - start) << " cycles\n";
    }

    // =========================================================
    // ================= CONTRAST (FIXED SAFE VERSION) =========
    // =========================================================
    {
        std::vector<uint8_t> input = base;
        std::vector<uint8_t> output(size);

        std::cout << "CONTRAST START\n";

        for (int i = 0; i < 5; i++)
            contrast_simd(input.data(), output.data(), size);

        start = __rdtsc();
        contrast_single(input.data(), output.data(), size);
        end = __rdtsc();
        std::cout << "Contrast Single: " << (end - start) << " cycles\n";

        start = __rdtsc();
        contrast_simd(input.data(), output.data(), size);
        end = __rdtsc();
        std::cout << "Contrast SIMD: " << (end - start) << " cycles\n";

        start = __rdtsc();
        contrast_multithread(input.data(), output.data(), size, 6);
        end = __rdtsc();
        std::cout << "Contrast MT: " << (end - start) << " cycles\n";

        std::cout << "CONTRAST END\n";
    }

    {
        std::vector<uint8_t> input = base;
        std::vector<uint8_t> output(size);

        std::cout << "=== SOBEL EDGE ===\n";

        start = __rdtsc();
        sobel_single(input.data(), output.data(), W, H, 3);
        end = __rdtsc();
        std::cout << "Sobel Single: " << (end - start) << "\n";

        start = __rdtsc();
        sobel_simd(input.data(), output.data(), W, H, 3);
        end = __rdtsc();
        std::cout << "Sobel SIMD: " << (end - start) << "\n";

        start = __rdtsc();
        sobel_multithread(input.data(), output.data(), W, H, 3, 6);
        end = __rdtsc();
        std::cout << "Sobel MT: " << (end - start) << "\n";
    }

    return 0;
}