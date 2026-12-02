#ifndef WT_FUNCTION
#define WT_FUNCTION

#include <string.h>
#include <math.h>
#include "preesm.h"

/**
 * @brief Downsample the image by removing rows with odd indices.
 *
 * Rows with even indices (0, 2, 4, ...) are preserved.
 *
 * @param WIDTH
 *        The width of the output image
 * @param HEIGHT
 *        The height of the output image
 * @param input
 *        The input image of size WIDTH*HEIGHT/2
 * @param output
 *        The output image of size WIDTH*HEIGHT
 */
void downsample_row(int WIDTH, int HEIGHT, IN float* input, OUT float* output);
/**
 * @brief Downsample the image by removing rows with even indices.
 *
 * Rows with odd indices (1, 3, 5, ...) are preserved.
 *
 * @param WIDTH
 *        The width of the output image
 * @param HEIGHT
 *        The height of the output image
 * @param input
 *        The input image of size WIDTH*HEIGHT/2
 * @param output
 *        The output image of size WIDTH*HEIGHT
 */
void downsample_row_high(int WIDTH, int HEIGHT, IN float* input, OUT float* output);

/**
 * @brief Downsample the image by removing columns with odd indices.
 *
 * Columns with even indices (0, 2, 4, ...) are preserved.
 *
 * @param WIDTH
 *        The width of the output image
 * @param HEIGHT
 *        The height of the output image
 * @param input
 *        The input image of size WIDTH*HEIGHT
 * @param output
 *        The output image of size WIDTH/2*HEIGHT
 */
void downsample_col(int WIDTH, int HEIGHT, IN float* input, OUT float* output);
/**
 * @brief Downsample the image by removing columns with even indices.
 *
 * Columns with odd indices (1, 3, 5, ...) are preserved.
 *
 * @param WIDTH
 *        The width of the output image
 * @param HEIGHT
 *        The height of the output image
 * @param input
 *        The input image of size WIDTH*HEIGHT
 * @param output
 *        The output image of size WIDTH/2*HEIGHT
 */
void downsample_col_high(int WIDTH, int HEIGHT, IN float* input, OUT float* output);

/**
 * @brief Upsample the image by inserting rows at odd indices.
 *
 * @param WIDTH
 *        The width of the input image
 * @param HEIGHT
 *        The height of the input image
 * @param input
 *        The input image of size WIDTH*HEIGHT
 * @param output
 *        The output image of size WIDTH*HEIGHT*2
 */
void upsample_row(int WIDTH, int HEIGHT, IN float* input, OUT float* output);
/**
 * @brief Upsample the image by inserting rows at even indices.
 *
 * @param WIDTH
 *        The width of the input image
 * @param HEIGHT
 *        The height of the input image
 * @param input
 *        The input image of size WIDTH*HEIGHT
 * @param output
 *        The output image of size WIDTH*HEIGHT*2
 */
void upsample_row_high(int WIDTH, int HEIGHT, IN float* input, OUT float* output);

/**
 * @brief Upsample the image by inserting columns at odd indices.
 *
 * @param WIDTH
 *        The width of the input image
 * @param HEIGHT
 *        The height of the input image
 * @param input
 *        The input image of size WIDTH*HEIGHT
 * @param output
 *        The output image of size WIDTH*2*HEIGHT
 */
void upsample_col(int WIDTH, int HEIGHT, IN float* input, OUT float* output);
/**
 * @brief Upsample the image by inserting columns at even indices.
 *
 * @param WIDTH
 *        The width of the input image
 * @param HEIGHT
 *        The height of the input image
 * @param input
 *        The input image of size WIDTH*HEIGHT
 * @param output
 *        The output image of size WIDTH*2*HEIGHT
 */
void upsample_col_high(int WIDTH, int HEIGHT, IN float* input, OUT float* output);

/**
 * @brief Add two images
 */
void image_add(int WIDTH, int HEIGHT, IN float* input1, IN float* input2, OUT float* output);

/**
 * @brief Apply a high-pass filter horizontally to the input image.
 *
 * Performs a row-wise convolution using a high-pass filter.
 * The filter coefficients depend on the selected wavelet
 * (Daubechies or Le Gall).
 * Periodic boundary conditions are used horizontally.
 *
 * @param WIDTH  Width of the input and output images.
 * @param HEIGHT Height of the input and output images.
 * @param input  Input image containing WIDTH * HEIGHT elements.
 * @param output Output image containing WIDTH * HEIGHT elements.
 */
void conv_row_high(int WIDTH, int HEIGHT, IN float* input, OUT float* output);
/**
 * @brief Apply a low-pass filter horizontally to the input image.
 *
 * Performs a row-wise convolution using a low-pass filter.
 * The filter coefficients depend on the selected wavelet
 * (Daubechies or Le Gall).
 * Periodic boundary conditions are used horizontally.
 *
 * @param WIDTH  Width of the input and output images.
 * @param HEIGHT Height of the input and output images.
 * @param input  Input image containing WIDTH * HEIGHT elements.
 * @param output Output image containing WIDTH * HEIGHT elements.
 */
void conv_row_low(int WIDTH, int HEIGHT, IN float* input, OUT float* output);
void conv_col_high(int WIDTH, int HEIGHT, IN float* input, OUT float* output);
void conv_col_low(int WIDTH, int HEIGHT, IN float* input, OUT float* output);

/**
 * @brief Apply a high-pass filter horizontally to the input image.
 *
 * Performs a row-wise convolution inverse using a high-pass filter.
 * The filter coefficients depend on the selected wavelet
 * (Daubechies or Le Gall).
 * Periodic boundary conditions are used horizontally.
 *
 * @param WIDTH  Width of the input and output images.
 * @param HEIGHT Height of the input and output images.
 * @param input  Input image containing WIDTH * HEIGHT elements.
 * @param output Output image containing WIDTH * HEIGHT elements.
 */
void iconv_row_high(int WIDTH, int HEIGHT, IN float* input, OUT float* output);
/**
 * @brief Apply a low-pass filter horizontally to the input image.
 *
 * Performs a row-wise convolution inverse using a low-pass filter.
 * The filter coefficients depend on the selected wavelet
 * (Daubechies or Le Gall).
 * Periodic boundary conditions are used horizontally.
 *
 * @param WIDTH  Width of the input and output images.
 * @param HEIGHT Height of the input and output images.
 * @param input  Input image containing WIDTH * HEIGHT elements.
 * @param output Output image containing WIDTH * HEIGHT elements.
 */
void iconv_row_low(int WIDTH, int HEIGHT, IN float* input, OUT float* output);
void iconv_col_high(int WIDTH, int HEIGHT, IN float* input, OUT float* output);
void iconv_col_low(int WIDTH, int HEIGHT, IN float* input, OUT float* output);


#endif
