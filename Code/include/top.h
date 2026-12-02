#ifndef TOP
#define TOP

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "preesm.h"

void Source_Highpass_filter(int FILTER_SIZE, OUT float* filter);
void Source_Lowpass_filter(int FILTER_SIZE, OUT float* filter);

void reverse_filter(int FILTER_SIZE, float* IN input, float* OUT output);

void reshape_image(int WIDTH, int HEIGHT, IN unsigned char* in_High_High, IN unsigned char* in_High_Low, IN unsigned char* in_Low_High, IN unsigned char* in_Low_Low, OUT unsigned char* y);

void reshape_image_float(int WIDTH, int HEIGHT, IN float* in_High_High, IN float* in_High_Low, IN float* in_Low_High, IN float* in_Low_Low, OUT float* out);

void reshape_uv(int WIDTH, int HEIGHT, IN unsigned char* input, OUT unsigned char* output);

void writePGM_ASCII(IN int WIDTH, IN int HEIGHT, IN unsigned char* data);

void uchar_to_float(int WIDTH, int HEIGHT, IN unsigned char* input, OUT float* output);

void float_to_uchar(int WIDTH, int HEIGHT, IN float* input, OUT unsigned char* output);

void passthrough(int WIDTH, int HEIGHT, IN unsigned char* input, OUT unsigned char* output);

void normalize_LL(int SIZE, float* IN in, unsigned char* OUT out);

void normalize_sub(int SIZE, float* IN in, unsigned char* OUT out);

/**
 * @brief Calculates the PSNR of a compressed yuv image.
 */
void PSNR(int WIDTH, int HEIGHT, float* IN in_read_y,float* IN in_jpeg_y, float* IN in_read_u,float* IN in_jpeg_u, float* IN in_read_v,float* IN in_jpeg_v);

/**
 * @brief Pad the input image planes with zeros to match the target dimensions.
 *
 * Copies the Y, U, and V image planes into output buffers whose dimensions
 * may be larger than those of the input buffers.
 * If the input and target dimensions are identical, the input planes are
 * copied directly to the output buffers.
 * Otherwise, the output buffers are initialized to zero, and the input
 * image data is copied into the top-left corner of each output plane.
 *
 * The Y plane uses full resolution, while the U and V planes use half
 * the width and height of the Y plane. 
 */
void Padding(int WIDTH, int HEIGHT, int WIDTH_N_LEVELS, int HEIGHT_N_LEVELS, float* IN in_u, float* IN in_v, float* IN in_y, float* OUT out_u, float* OUT out_v, float* OUT out_y);
/**
 * @brief Remove padding from the Y, U, and V image planes.
 *
 * Copies the original image region from the padded input planes
 * into output buffers of the original dimensions.
 *
 * The Y plane is copied using WIDTH elements per row, while the
 * U and V chroma planes are copied using WIDTH / 2 elements per row.
 * The input planes are assumed to have a padded width of
 * WIDTH_N_LEVELS for Y and WIDTH_N_LEVELS / 2 for U and V.
 */
void UnPadding(int WIDTH, int HEIGHT, int WIDTH_N_LEVELS, float* IN in_u, float* IN in_v, float* IN in_y, float* OUT out_u, float* OUT out_v, float* OUT out_y);
#endif
