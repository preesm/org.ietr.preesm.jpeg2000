#include "quantif.h"

/**
 * Uniform Deadzone Quantization
 * with standard deviation
 */
void quantification(int WIDTH, int HEIGHT, float Q_PARAM, float* input, float* output){
    for (int i = 0; i < WIDTH*HEIGHT; i++){
        if (Q_PARAM==0){
            output[i] = input[i];
        }
        else {
            float q = trunc(input[i]/Q_PARAM);
            output[i] = q*Q_PARAM; //to retrive the image
        }
    }
}