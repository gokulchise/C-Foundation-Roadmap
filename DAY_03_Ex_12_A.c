#include <stdio.h>
#include <stddef.h>

#define ZERO_LEN_ERR        -1
#define NULL_ERR            -2
#define NO_ERROR            1

/*! Function declaration */
int calculateAverage(const int data[], int length, float *avg);

int main(void) {
    
    int readings[5] = {10, 20, 30, 40, 50};
    float average = 0.0;

    /*! find-out the length of an reading[] array.. */
    int len = (sizeof(readings) / sizeof(readings[0]));
    int status = 0;
    
    //! Call the average function..
    status = calculateAverage(readings, len, &average);

    //!  Display the output on the console window..
    if(status > 0)
        printf("Average: %0.2f\n", average);
    else 
        printf("Invalid parameters!\n");
    
    return 0;                   //< Indicate successful exeuciton (or) programme completes successfully..
}

int calculateAverage(const int data[], int length, float *avg) {
    
    int iCount;
    int sum = 0;

    /*! inputs checking condition */
    if (length <= 0)
        return ZERO_LEN_ERR;
        
    if(avg == NULL) 
        return NULL_ERR;

    /*! iterate the for-loop to do "sum" operation */
    for (iCount = 0; iCount < length; iCount ++) {
        
        sum += data[iCount];
    }

    /*! Do averaging and store in &average by using pointer *avg */
    *avg = (float)sum / (float) length;
 
    return NO_ERROR;
    
}