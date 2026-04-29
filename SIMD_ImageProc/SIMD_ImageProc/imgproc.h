#pragma once
#include <stdint.h>

void brightness_single(uint8_t* in, uint8_t* out, int size, int val);
void brightness_simd(uint8_t* in, uint8_t* out, int size, int val);
void brightness_multithread(uint8_t* in, uint8_t* out, int size, int val, int threads);


void grayscale_single(uint8_t* in, uint8_t* out, int size);
void grayscale_simd(uint8_t* in, uint8_t* out, int size);
void grayscale_multithread(uint8_t* in, uint8_t* out, int size, int threads);

void gaussian_single(uint8_t* in, uint8_t* out, int w, int h, int c);
void gaussian_simd(uint8_t* in, uint8_t* out, int w, int h, int c);
void gaussian_multithread(uint8_t* in, uint8_t* out,int w, int h, int c,int threads);

void contrast_multithread(uint8_t* in, uint8_t* out, int size, int threads);
void contrast_single(uint8_t* in, uint8_t* out, int size);
void contrast_simd(uint8_t* in, uint8_t* out, int size);

void sobel_single(uint8_t*, uint8_t*, int, int, int);
void sobel_simd(uint8_t*, uint8_t*, int, int, int);
void sobel_multithread(uint8_t*, uint8_t*, int, int, int, int);