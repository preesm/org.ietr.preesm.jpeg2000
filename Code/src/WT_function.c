#include "WT_function.h"
#include <stdio.h>
#define DAUBECHIES 1

void downsample_row(int WIDTH, int HEIGHT, IN float* input, OUT float* output)
{
//	writePGM_ASCII(WIDTH, HEIGHT*2, input);
	//WIDTH and HEIGHT correspond to output data size
	for (int i = 0; i < HEIGHT; i++)
	{
		for (int j = 0; j < WIDTH; j++)
		{
			output[i*WIDTH + j] = input[(2*i)*WIDTH + j];
		}
	}
//	writePGM_ASCII(WIDTH, HEIGHT, output);
}

void downsample_row_high(int WIDTH, int HEIGHT, IN float* input, OUT float* output)
{
//	writePGM_ASCII(WIDTH, HEIGHT*2, input);
	//WIDTH and HEIGHT correspond to output data size
	for (int i = 0; i < HEIGHT; i++)
	{
		for (int j = 0; j < WIDTH; j++)
		{
			output[i*WIDTH + j] = input[(2*i+1)*WIDTH + j];
		}
	}
//	writePGM_ASCII(WIDTH, HEIGHT, output);
}

// Not tested for odd WIDTH*2 values (from upper level)
void downsample_col(int WIDTH, int HEIGHT, IN float* input, OUT float* output)
{
	//WIDTH and HEIGHT correspond to output data size
	for (int i = 0; i < HEIGHT; i++){
		for (int j = 0; j < WIDTH; j++){
			output[i*WIDTH + j] = input[(i*WIDTH + j)*2];
		}
	}
}

// Not tested for odd WIDTH*2 values (from upper level)
void downsample_col_high(int WIDTH, int HEIGHT, IN float* input, OUT float* output)
{
	//WIDTH and HEIGHT correspond to output data size
	for (int i = 0; i < HEIGHT; i++){
		for (int j = 0; j < WIDTH; j++){
			output[i*WIDTH + j] = input[(i*WIDTH + j)*2+1]; //garde les impaires
		}
	}
}

// Should be parallelizable along HEIGHT
void upsample_row(int WIDTH, int HEIGHT, IN float* input, OUT float* output)
{
	//WIDTH and HEIGHT correspond to input data size
	for (int i = 0; i < HEIGHT; i++){
		for (int j = 0; j < WIDTH; j++){
			output[2*i*WIDTH + j] = input[i*WIDTH + j];
			output[(2*i+1)*WIDTH + j] = 0;
		}
	}
}

// Should be parallelizable along HEIGHT
void upsample_row_high(int WIDTH, int HEIGHT, IN float* input, OUT float* output)
{
	//WIDTH and HEIGHT correspond to input data size
	for (int i = 0; i < HEIGHT; i++){
		for (int j = 0; j < WIDTH; j++){
			output[(2*i+1)*WIDTH + j] = input[i*WIDTH + j];
			output[2*i*WIDTH + j] = 0;
		}
	}
}

// Should be parallelizable along HEIGHT
void upsample_col(int WIDTH, int HEIGHT, IN float* input, OUT float* output)
{
	//WIDTH and HEIGHT correspond to input data size
	for (int i = 0; i < HEIGHT; i++){
		for (int j = 0; j < WIDTH; j++){
			output[i*WIDTH*2 + j*2] = input[i*WIDTH + j];
			output[i*WIDTH*2 + j*2+1] = 0;
		}
	}
}

// Should be parallelizable along HEIGHT
void upsample_col_high(int WIDTH, int HEIGHT, IN float* input, OUT float* output)
{
	//WIDTH and HEIGHT correspond to input data size
	for (int i = 0; i < HEIGHT; i++){
		for (int j = 0; j < WIDTH; j++){
			output[i*WIDTH*2 + j*2+1] = input[i*WIDTH + j];
			output[i*WIDTH*2 + j*2] = 0;
		}
	}
}

// Should be parallelizable along whatever
void image_add(int WIDTH, int HEIGHT, IN float* input1, IN float* input2, OUT float* output)
{
	for (int i = 0; i < WIDTH*HEIGHT; i++)
		output[i] = input1[i] + input2[i];

}

void conv_row_high(int WIDTH, int HEIGHT, IN float* input, OUT float* output) {
#if DAUBECHIES
	const int FILTER_SIZE = 7;
	const float filter[] = {0.091271763114, -0.057543526229, -0.591271763114, 1.115087052457, 
							-0.591271763114, -0.057543526229, 0.091271763114};
#else //Le Gall
    const int FILTER_SIZE = 3;
	const float filter[] = {-1.0f/2.0f, 1.0f, -1.0f/2.0f};
#endif

	for (int i = 0; i < HEIGHT; i++){
		for (int j = 0; j < WIDTH; j++){
			float sum = 0.0f;

			for (int kIndex = -FILTER_SIZE/2; kIndex <= FILTER_SIZE/2; kIndex++){
				sum += input[i*WIDTH + ((j + kIndex + WIDTH) % WIDTH)] * filter[kIndex + FILTER_SIZE/2];
				
			}
			output[i*WIDTH + j] = sum;
		}
	}
}
void conv_row_low(int WIDTH, int HEIGHT, IN float* input, OUT float* output) {
#if DAUBECHIES
	const int FILTER_SIZE = 9;
	const float filter[] = {0.026748757411, -0.016864118443, -0.078223266529, 0.266864118443, 0.602949018236, 
							0.266864118443, -0.078223266529, -0.016864118443, 0.026748757411};
#else //le gall
    const int FILTER_SIZE = 5;
	const float filter[] = {-1.0f/8.0f, 2.0f/8.0f, 6.0f/8.0f, 2.0f/8.0f, -1.0f/8.0f};
#endif
	for (int i = 0; i < HEIGHT; i++){
		for (int j = 0; j < WIDTH; j++){
			float sum = 0.0f;

			for (int kIndex = -FILTER_SIZE/2; kIndex <= FILTER_SIZE/2; kIndex++){
				sum += input[i*WIDTH + ((j + kIndex + WIDTH) % WIDTH)] * filter[kIndex + FILTER_SIZE/2];
			}
			output[i*WIDTH + j] = sum;
		}
	}
}
void conv_col_high(int WIDTH, int HEIGHT, IN float* input, OUT float* output) {
#if DAUBECHIES
	const int FILTER_SIZE = 7;
	const float filter[] = {0.091271763114, -0.057543526229, -0.591271763114, 1.115087052457, 
							-0.591271763114, -0.057543526229, 0.091271763114};
#else //Le Gall
    const int FILTER_SIZE = 3;
	const float filter[] = {-1.0f/2.0f, 1.0f, -1.0f/2.0f};
#endif

	for (int j = 0; j < WIDTH; j++){
		for (int i = 0; i < HEIGHT; i++){
			float sum = 0.0f;

			for (int kIndex = -FILTER_SIZE/2; kIndex <= FILTER_SIZE/2; kIndex++){
				sum += input[((i+kIndex+HEIGHT)%HEIGHT)*WIDTH + j] * filter[kIndex + FILTER_SIZE/2];
			}
			output[i*WIDTH + j] = sum;
		}
	}
}
void conv_col_low(int WIDTH, int HEIGHT, IN float* input, OUT float* output) {
#if DAUBECHIES
	const int FILTER_SIZE = 9;
	const float filter[] = {0.026748757411, -0.016864118443, -0.078223266529, 0.266864118443, 0.602949018236, 
							0.266864118443, -0.078223266529, -0.016864118443, 0.026748757411};
#else //Le Gall
    const int FILTER_SIZE = 5;
	const float filter[] = {-1.0f/8.0f, 2.0f/8.0f, 6.0f/8.0f, 2.0f/8.0f, -1.0f/8.0f};
#endif
		
	for (int j = 0; j < WIDTH; j++){
		for (int i = 0; i < HEIGHT; i++){
			float sum = 0.0f;

			for (int kIndex = -FILTER_SIZE/2; kIndex <= FILTER_SIZE/2; kIndex++){
				sum += input[((i+kIndex+HEIGHT)%HEIGHT)*WIDTH + j] * filter[kIndex + FILTER_SIZE/2];
			}
			output[i*WIDTH + j] = sum;
		}
	}
}


void iconv_row_high(int WIDTH, int HEIGHT, IN float* input, OUT float* output) {
#if DAUBECHIES
	const int FILTER_SIZE = 9;
	const float filter[] = {0.026748757411, 0.016864118443, -0.078223266529, -0.266864118443, 0.602949018236, 
							-0.266864118443, -0.078223266529, 0.016864118443, 0.026748757411};
#else //le gall
    const int FILTER_SIZE = 5;
	const float filter[] = {-1.0f/8.0f, -2.0f/8.0f, 6.0f/8.0f, -2.0f/8.0f, -1.0f/8.0f};
#endif

	for (int i = 0; i < HEIGHT; i++){
		for (int j = 0; j < WIDTH; j++){
			float sum = 0.0f;

			for (int kIndex = -FILTER_SIZE/2; kIndex <= FILTER_SIZE/2; kIndex++){
				sum += input[i*WIDTH + ((j + kIndex + WIDTH) % WIDTH)] * filter[kIndex + FILTER_SIZE/2];
			}
			output[i*WIDTH + j] = sum;
		}
	}
}
void iconv_row_low(int WIDTH, int HEIGHT, IN float* input, OUT float* output) {
#if DAUBECHIES
	const int FILTER_SIZE = 7;
	const float filter[] = {-0.091271763114, -0.057543526229, 0.591271763114, 1.115087052457, 
							0.591271763114, -0.057543526229, -0.091271763114};
#else //Le Gall
    const int FILTER_SIZE = 3;
	const float filter[] = {1.0f/2.0f, 1.0f, 1.0f/2.0f};
#endif

	for (int i = 0; i < HEIGHT; i++){
		for (int j = 0; j < WIDTH; j++){
			float sum = 0.0f;

			for (int kIndex = -FILTER_SIZE/2; kIndex <= FILTER_SIZE/2; kIndex++){
				sum += input[i*WIDTH + ((j + kIndex + WIDTH) % WIDTH)] * filter[kIndex + FILTER_SIZE/2];
			}
			output[i*WIDTH + j] = sum;
		}
	}
}
void iconv_col_high(int WIDTH, int HEIGHT, IN float* input, OUT float* output) {
#if DAUBECHIES
	const int FILTER_SIZE = 9;
	const float filter[] = {0.026748757411, 0.016864118443, -0.078223266529, -0.266864118443, 0.602949018236, 
							-0.266864118443, -0.078223266529, 0.016864118443, 0.026748757411};
#else //le gall
    const int FILTER_SIZE = 5;
	const float filter[] = {-1.0f/8.0f, -2.0f/8.0f, 6.0f/8.0f, -2.0f/8.0f, -1.0f/8.0f};
#endif

	for (int j = 0; j < WIDTH; j++){
		for (int i = 0; i < HEIGHT; i++){
			float sum = 0.0f;

			for (int kIndex = -FILTER_SIZE/2; kIndex <= FILTER_SIZE/2; kIndex++){
				sum += input[((i+kIndex+HEIGHT)%HEIGHT)*WIDTH + j] * filter[kIndex + FILTER_SIZE/2];
			}
			output[i*WIDTH + j] = sum;
		}
	}
}
void iconv_col_low(int WIDTH, int HEIGHT, IN float* input, OUT float* output) {
#if DAUBECHIES
	const int FILTER_SIZE = 7;
	const float filter[] = {-0.091271763114, -0.057543526229, 0.591271763114, 1.115087052457, 
							0.591271763114, -0.057543526229, -0.091271763114};
#else //Le Gall
    const int FILTER_SIZE = 3;
	const float filter[] = {1.0f/2.0f, 1.0f, 1.0f/2.0f};
#endif

	for (int j = 0; j < WIDTH; j++){
		for (int i = 0; i < HEIGHT; i++){
			float sum = 0.0f;

			for (int kIndex = -FILTER_SIZE/2; kIndex <= FILTER_SIZE/2; kIndex++){
				sum += input[((i+kIndex+HEIGHT)%HEIGHT)*WIDTH + j] * filter[kIndex + FILTER_SIZE/2];
			}
			output[i*WIDTH + j] = sum;
		}
	}
}
