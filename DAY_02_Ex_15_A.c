#include <stdio.h>

#define LIMIT   5

int main(void) {
    
    int temperature[LIMIT] = {25, 32, 28, 35, 31};
    int sum = 0;
    float average = 0.0;
    
    int i;
    for (i = 0; i < LIMIT; i++) {
        
        sum += temperature[i];
        
    }
    
    average = (float)sum / LIMIT;
    
    printf("Sum: %d\n", sum);
    printf("Average: %0.2f\n", average);
    
    
    return 0;                       /*! Indicates successful execution (or) Programe completes successfully. */
}