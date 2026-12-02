#include "top.h"
#include "md5.h"
#include <float.h>
#include <math.h>
// http://wavelets.pybytes.com/wavelet/db2/

void Source_Highpass_filter(int FILTER_SIZE, float* filter)
{
	if(FILTER_SIZE != 5)
	{
		printf("Didn't implement filter coef calculation. Use FILTER_SIZE = 5. Sorry\n");
		exit(-1);
	}

	filter[0] = 0;
	filter[1] = -0.12941f;
	filter[2] = -0.22414f;
	filter[3] = 0.83652f;
	filter[4] = -0.48296f;
}

void Source_Lowpass_filter(int FILTER_SIZE, float* filter)
{
	if(FILTER_SIZE != 5)
	{
		printf("Didn't implement filter coef calculation. Use FILTER_SIZE = 5. Sorry\n");
		exit(-1);
	}

	filter[0] = 0;
	filter[1] = 0.48296f;
	filter[2] = 0.83652f;
	filter[3] = 0.22414f;
	filter[4] = -0.12941f;
}

void reverse_filter(int FILTER_SIZE, IN float* input, OUT float* output)
{
	for (int i = 0; i < FILTER_SIZE; i++)
		output[i] = input[FILTER_SIZE-1-i];
}

void reshape_image(int WIDTH, int HEIGHT, unsigned char* in_High_High, unsigned char* in_High_Low, unsigned char* in_Low_High, unsigned char* in_Low_Low, unsigned char* y)
{
	/*
	data retrieved as HH, HL, LH, LL
	need to output them as 

	LL,HL
	LH,HH
	*/

	// Copying lines of LL and HL into y
	for (int i = 0; i < HEIGHT/2; i++)
	{

		// Copying a line of LL into y
		for (int j = 0; j < WIDTH/2; j++)
		{
			y[i*WIDTH + j] = in_Low_Low[i * WIDTH/2 + j];
		}

		int col_index = 0;

		// Copying a line of HL into y
		for (int j = WIDTH/2; j < WIDTH; j++)
		{
			y[i*WIDTH + j] = in_High_Low[i * WIDTH/2 + col_index];
			col_index++;
		}
	}


	int line_index = 0;
	// Copying lines of LH and HH into y
	for (int i = HEIGHT/2; i < HEIGHT; i++)
	{


		// Copying a line of LL into y
		for (int j = 0; j < WIDTH/2; j++)
		{
			y[i*WIDTH + j] = in_Low_High[line_index * WIDTH/2 + j];
		}

		int col_index = 0;

		// Copying a line of HL into y
		for (int j = WIDTH/2; j < WIDTH; j++)
		{
			y[i*WIDTH + j] = in_High_High[line_index * WIDTH/2 + col_index];
			col_index++;
		}

		line_index++;
	}

	//memset(y, 127, WIDTH*HEIGHT);
}

void reshape_image_float(int WIDTH, int HEIGHT, float* in_High_High, float* in_High_Low, float* in_Low_High, float* in_Low_Low, float* y)
{
	/*
	data retrieved as HH, HL, LH, LL
	need to output them as

	LL,HL
	LH,HH
	*/

//	printf("%d %d\n", WIDTH, HEIGHT);
//
//	memset(y, 0, WIDTH*HEIGHT);

//	for (int i = 0; i <= WIDTH/2*HEIGHT/2; i++) {
//		in_High_High[i] = 0.0f;
//		in_High_Low[i] = 64.0f;
//		in_Low_High[i] = 128.0f;
//		in_Low_Low[i] = 255.0f;
//	}

//	MD5_Update(WIDTH/2*HEIGHT/2, in_High_High);
//	MD5_Update(WIDTH/2*HEIGHT/2, in_High_Low);
//	MD5_Update(WIDTH/2*HEIGHT/2, in_Low_High);
//	MD5_Update(WIDTH/2*HEIGHT/2, in_Low_Low);



	// Copying lines of LL and HL into y
	for (int i = 0; i < HEIGHT/2; i++)
	{

		// Copying a line of LL into y
		for (int j = 0; j < WIDTH/2; j++)
		{
			y[i*WIDTH + j] = in_Low_Low[i * WIDTH/2 + j];
		}

		int col_index = 0;

		// Copying a line of HL into y
		for (int j = WIDTH/2; j < WIDTH; j++)
		{
			y[i*WIDTH + j] = in_High_Low[i * WIDTH/2 + col_index];
			col_index++;
		}
	}

	int line_index = 0;
	// Copying lines of LH and HH into y
	for (int i = HEIGHT/2; i < HEIGHT; i++)
	{
		// Copying a line of LL into y
		for (int j = 0; j < WIDTH/2; j++)
		{
			y[i*WIDTH + j] = in_Low_High[line_index * WIDTH/2 + j];
		}

		int col_index = 0;
		// Copying a line of HL into y
		for (int j = WIDTH/2; j < WIDTH; j++)
		{
			y[i*WIDTH + j] = in_High_High[line_index * WIDTH/2 + col_index];
			col_index++;
		}

		line_index++;
	}
}

void reshape_uv(int WIDTH, int HEIGHT, unsigned char* input, unsigned char* output)
{
	/*
	reshape u or v component as 
	
	u,0
	0,0

	sizeof(input) = WIDTH*HEIGHT
	sizeof(output) = WIDTH*2*HEIGHT*2
	*/

	// memset(output, 0, WIDTH*2*HEIGHT*2);

	// for (int i = 0; i < HEIGHT; i++)
	// {

	// 	// Copying a line of LL into y
	// 	for (int j = 0; j < WIDTH; j++)
	// 	{
	// 		output[i*WIDTH*2 + j] = input[i * WIDTH + j];
	// 	}
	// }

	#if 0

	memset(output, 127, WIDTH*2*HEIGHT*2);

	#else
	for (int i = 0; i < HEIGHT; i++)
	{

		// Copying a line of LL into y
		for (int j = 0; j < WIDTH; j++)
		{
			output[i*WIDTH + j] = input[i * WIDTH/2 + j];
		}

		int col_index = 0;
		for (int j = WIDTH; j < WIDTH*2; j++)
		{
			output[i*WIDTH + j] = input[i * WIDTH/2 + col_index];
			col_index++;
		}
	}


	int line_index = 0;
	// Copying lines of LH and HH into y
	for (int i = HEIGHT; i < HEIGHT*2; i++)
	{


		// Copying a line of LL into y
		for (int j = 0; j < WIDTH; j++)
		{
			output[i*WIDTH + j] = input[line_index * WIDTH/2 + j];
		}

		int col_index = 0;
		for (int j = WIDTH; j < WIDTH*2; j++)
		{
			output[i*WIDTH + j] = input[line_index * WIDTH/2 + col_index];
			col_index++;
		}

		line_index++;
	}

	#endif
}

void writePGM_ASCII(int WIDTH, int HEIGHT, unsigned char* data)
{

	FILE * pgm_img = NULL;
	pgm_img = fopen("test.pgm", "wb");

	// Writing Magic Number to the File
	fprintf(pgm_img, "P2\n");

	// Writing Width and Height
	fprintf(pgm_img, "%d %d\n", WIDTH, HEIGHT);

	// Writing the maximum gray value
	fprintf(pgm_img, "255\n");

//	int count = 0;
	for (int i = 0; i < HEIGHT; i++) {
		for (int j = 0; j < WIDTH; j++) {
			// Writing the gray values in the 2D array to the file
			fprintf(pgm_img, "%d ", data[i*WIDTH + j]);
		}
		fprintf(pgm_img, "\n");
	}
	fclose(pgm_img);

	asm("nop");
}

void uchar_to_float(int WIDTH, int HEIGHT, unsigned char* input, float* output)
{
	for (int i = 0; i < WIDTH*HEIGHT; i++)
		output[i] = (float) input[i];
}

void float_to_uchar(int WIDTH, int HEIGHT, float* input, unsigned char* output) {

/*	float min = FLT_MAX, max = FLT_MIN;

	for (int i = 0; i < WIDTH*HEIGHT; i++) {

		if (input[i] < min) min = input[i];
		if (input[i] > max) max = input[i];
	}

	for (int i = 0; i < WIDTH*HEIGHT; i++) {
		output[i] = (unsigned char) (input[i] - min) / max * 255.0f;
	}

	return;*/


	for (int i = 0; i < WIDTH*HEIGHT; i++) {
		unsigned char temp;

		if (input[i] < 0) {
		    temp = 0;
		} else if (input[i] > 255) {
		    temp = 255;
		} else {
		    temp = (unsigned char) input[i];
		}

		output[i] = temp;
	}
}

void normalize_sub(int SIZE, float* in, unsigned char* out) {

//	memset(out, 127, SIZE);
//	return;

	float max_abs = 0;

	for (int i = 0; i < SIZE; i++) {

		float in_abs = fabsf(in[i]);

		if (in_abs > max_abs) {
			max_abs = in_abs;
		}
	}

//	printf("maxabs:%f\n", max_abs);

	for (int i = 0; i < SIZE; i++) {

		float normalized = 128.0f + 127.0f * in[i] / max_abs;

		if (normalized > 255.0f) {
			normalized = 255.0f;
		} else if (normalized < 0.0f) {
			normalized = 0.0f;
		}

		out[i] = (unsigned char) (normalized + 0.5f);
	}
}

void normalize_LL(int SIZE, float* in, unsigned char* out) {

//	static float min = FLT_MAX, max = FLT_MIN;
//
//	for (int i = 0; i < SIZE; i++) {
//
//		if (in[i] > max) {
//			max = in[i];
//		}
//
//		if (in[i] < min) {
//			min = in[i];
//		}
//	}

//	printf("min:%f, max:%f\n", min, max);

	float min = -10.0f, max = 255.0f;

	float diff = max - min;

	for (int i = 0; i < SIZE; i++) {

		float normalized = 255.0f * (in[i] - min) / diff;

		if (normalized > 255.0f) {
			normalized = 255.0f;
		} else if (normalized < 0.0f) {
			normalized = 0.0f;
		}

		out[i] = (unsigned char) (normalized + 0.5f);
	}
}

/*

void make_dwt_image(
    const uint8_t *LL,
    const uint8_t *LH,
    const uint8_t *HL,
    const uint8_t *HH,
    uint8_t *out,
    int sw,
    int sh
)
{
    int W = 2 * sw;

    for (int y = 0; y < sh; y++) {
        for (int x = 0; x < sw; x++) {

            // LL: top-left
            out[y * W + x] =
                LL[y * sw + x];

            // LH: top-right
            out[y * W + (x + sw)] =
                LH[y * sw + x];

            // HL: bottom-left
            out[(y + sh) * W + x] =
                HL[y * sw + x];

            // HH: bottom-right
            out[(y + sh) * W + (x + sw)] =
                HH[y * sw + x];
        }
    }
}

 */

void passthrough(int WIDTH, int HEIGHT, unsigned char* input, unsigned char* output)
{

}

void PSNR(int WIDTH, int HEIGHT, float* IN in_read_y,float* IN in_jpeg_y, float* IN in_read_u,float* IN in_jpeg_u, float* IN in_read_v,float* IN in_jpeg_v){
	static int nbFrames = 0;
	nbFrames ++;
	static float psnr_tot = 0;

	float mse = 0.0;
	float msey = 0.0;
	float mseu = 0.0;
	float msev = 0.0;
	int size = WIDTH*HEIGHT;
	for (int i = 0; i < size; i++)
    {
        double diff = in_read_y[i] - in_jpeg_y[i];
        msey += diff * diff;
    }
	for (int i = 0; i < size/4; i++){
		double diff = in_read_u[i]- in_jpeg_u[i];
		mseu += diff*diff;
		diff = in_read_v[i] - in_jpeg_v[i];
		msev += diff*diff;
	}

	mse = (msey + mseu + msev) / (size + size / 4 + size / 4);

	if (mse!=0.0){
		psnr_tot += 10.0*log10((255.0*255.0)/mse);//image sur 8bits
	}


	if (nbFrames>=NB_FRAME){
		printf("PSNR (on %d frames): %f", nbFrames, psnr_tot/nbFrames );
		nbFrames=0;
		psnr_tot = 0;
	}
}

void Padding(int WIDTH, int HEIGHT, int WIDTH_N_LEVELS, int HEIGHT_N_LEVELS, float* IN in_u, float* IN in_v, float* IN in_y, float* OUT out_u, float* OUT out_v, float* OUT out_y){
	int UV_WIDTH = WIDTH / 2;
    int UV_HEIGHT = HEIGHT / 2;

    int UV_WIDTH_N_LEVELS = WIDTH_N_LEVELS / 2;
    int UV_HEIGHT_N_LEVELS = HEIGHT_N_LEVELS / 2;

	if (WIDTH == WIDTH_N_LEVELS && HEIGHT == HEIGHT_N_LEVELS)
    {
		memcpy(out_y, in_y, WIDTH * HEIGHT * sizeof(float));
		memcpy(out_u, in_u, UV_WIDTH * UV_HEIGHT * sizeof(float));
		memcpy(out_v, in_v, UV_WIDTH * UV_HEIGHT * sizeof(float));
	}
	else 
	{
		memset(out_y, 0, WIDTH_N_LEVELS * HEIGHT_N_LEVELS * sizeof(float));
		memset(out_u, 0, UV_WIDTH_N_LEVELS * UV_HEIGHT_N_LEVELS * sizeof(float));
    	memset(out_v, 0, UV_WIDTH_N_LEVELS * UV_HEIGHT_N_LEVELS * sizeof(float));
    	

		for (int y = 0; y < HEIGHT; y++)
		{
			memcpy(
				&out_y[y * WIDTH_N_LEVELS],
				&in_y[y * WIDTH],
				WIDTH * sizeof(float)
			);
		}

		for (int y = 0; y<HEIGHT/2; y ++){
			memcpy(
				&out_v[y * UV_WIDTH_N_LEVELS],
				&in_v[y * UV_WIDTH],
				UV_WIDTH * sizeof(float)
			);

			memcpy(
				&out_u[y * UV_WIDTH_N_LEVELS],
				&in_u[y * UV_WIDTH],
				UV_WIDTH * sizeof(float)
			);
		} 
	}
}

void UnPadding(int WIDTH, int HEIGHT, int WIDTH_N_LEVELS, float* IN in_u, float* IN in_v, float* IN in_y, float* OUT out_u, float* OUT out_v, float* OUT out_y){
	for (int y = 0; y < HEIGHT; y++)
	{
		memcpy(
			&out_y[y * WIDTH],
			&in_y[y * WIDTH_N_LEVELS],
			WIDTH * sizeof(float)
		);
	
		if (y<HEIGHT/2)
		{
			memcpy(
				&out_v[y * WIDTH/2],
				&in_v[y * WIDTH_N_LEVELS/2],
				WIDTH/2 * sizeof(float)
			);

			memcpy(
				&out_u[y * WIDTH/2],
				&in_u[y * WIDTH_N_LEVELS/2],
				WIDTH/2 * sizeof(float)
			);
		}
	} 
}
