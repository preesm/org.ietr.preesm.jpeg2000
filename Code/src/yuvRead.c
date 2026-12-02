/*
	============================================================================
	Name        : readYUV.c
	Author      : kdesnos
    Author      : mpelcat
	Version     : 1.1
	Copyright   : CECILL-C
	Description :
	============================================================================
*/

#include "yuvRead.h"
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include "clock.h"

/*========================================================================

   Global Variable

   ======================================================================*/
static FILE *ptfile ;

/*========================================================================

   initReadYUV DEFINITION

   ======================================================================*/
void initReadYUV(int width, int height) {
    int fsize;
    if((ptfile = fopen(PATH, "rb")) == NULL )
    {
        fprintf(stderr,"ERROR: Task read cannot open yuv_file '%s'\n", PATH);
        return;
    }

#ifdef PREESM_VERBOSE
    printf("Opened file '%s'\n", PATH);
#endif

    // Obtain file size:
    fseek (ptfile , 0 , SEEK_END);
    fsize = ftell (ptfile);
    rewind (ptfile);
    if(fsize < NB_FRAME*(width*height + width*height/2))
    {
        fprintf(stderr,"ERROR: Task read yuv_file incorrect size");
        return;
    }

#ifdef PREESM_VERBOSE
    printf("Correct size for yuv_file '%s'\n", PATH);
#endif

    // Set initial clock
    startTiming(0);
}

/*========================================================================

   readYUV DEFINITION

   ======================================================================*/
void readYUV(int width, int height, unsigned char *y, unsigned char *u, unsigned char *v) {

    if( ftell(ptfile)/(width*height + width*height/2) >=NB_FRAME){
    	unsigned int time = 0;
        rewind(ptfile);
        time = stopTiming(0);
        printf("\nMain: %d frames in %d us - %f fps\n", NB_FRAME-1 ,time, (NB_FRAME-1.0)/(float)time*1000000);
        startTiming(0);
    }
    int res = fread(y, sizeof(char), width * height, ptfile);
    res += fread(u, sizeof(char), width * height / 4, ptfile);
    res += fread(v, sizeof(char), width * height / 4, ptfile);
    if (res <= 0) {
        fprintf(stderr,"ERROR while reading");
        exit(1);
    }
}

void readYUV_Padding(int width, int height, int WIDTH_N_LEVELS, int HEIGHT_N_LEVELS, unsigned char *y, unsigned char *u, unsigned char *v) {

    if( ftell(ptfile)/(width*height + width*height/2) >=NB_FRAME){
    	unsigned int time = 0;
        rewind(ptfile);
        time = stopTiming(0);
        printf("\nMain: %d frames in %d us - %f fps\n", NB_FRAME-1 ,time, (NB_FRAME-1.0)/(float)time*1000000);
        startTiming(0);
    }

    int res = 0;

    if (width == WIDTH_N_LEVELS && height == HEIGHT_N_LEVELS) //pas de padding
    {
		res += fread(y, sizeof(char), width * height, ptfile);
        res += fread(u, sizeof(char), width * height / 4, ptfile);
        res += fread(v, sizeof(char), width * height / 4, ptfile);
        
	}
	else 
	{
		memset(y, 0, WIDTH_N_LEVELS * HEIGHT_N_LEVELS * sizeof(char));
		memset(u, 0, WIDTH_N_LEVELS * HEIGHT_N_LEVELS * sizeof(char) / 4);
    	memset(v, 0, WIDTH_N_LEVELS * HEIGHT_N_LEVELS * sizeof(char) / 4);
    	

		for (int row = 0; row < height; row++)
		{
			res += fread(&y[row * WIDTH_N_LEVELS], sizeof(char), width, ptfile);
        }
		for (int row = 0; row<height/2; row ++){
			res += fread(&u[row * WIDTH_N_LEVELS/2], sizeof(char), width/2, ptfile);
		}
        for (int row = 0; row<height/2; row ++){
			res += fread(&v[row * WIDTH_N_LEVELS/2], sizeof(char), width/2, ptfile);
		} 
        

	}
    if (res <= 0) {
        fprintf(stderr,"ERROR while reading");
        exit(1);
    }
}
