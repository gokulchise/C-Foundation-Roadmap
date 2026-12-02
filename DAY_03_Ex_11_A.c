#include <stdio.h>

#define LIMIT       5 

/*! Function declarations */
int calculateSum(const int data[], int length);
float calculateAvg(int sum, int len);

int main(void) {
    
    int readings[LIMIT] = {10, 20, 30, 40, 50};
    int len = (sizeof(readings) / sizeof(readings[0]));
    
    int sum = calculateSum(readings, len);
    float average = calculateAvg(sum, len);
    
    printf("Sum : %d\n", sum);
    printf("Average: %.2f\n", average);
    
    return 0;               
}

/*! Function definitions */
int calculateSum(const int data[], int length) {
    
    int iCount; 
    int sValue =0;
    
    for (iCount = 0; iCount < length; iCount ++) {
        
        sValue += data[iCount];
    }
    
    return sValue;
}

float calculateAvg(int sum, int len) {
    
    float aValue = 0.0f;

    /*! To avoid unconditional-behaviour by dividing len may have '0' */
    if (len == 0) {

        printf("Length should be != 0..\n");
        return aValue;
    }

    aValue = (float)sum / (float)len;
        
    return aValue;
}

