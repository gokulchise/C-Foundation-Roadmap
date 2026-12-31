#include <stdio.h>

#define MIN_TEMP_C      0.0f
#define MAX_TEMP_C      100.0f

// Function delcaratoin..
int isTemperatureNormal(float temp);

int main(void) {
    
    int expected[] = {0, 1, 1, 1, 0};
    float testTemps[] = {-5.0f, 0.0f, 50.0f, 100.0f, 105.0f};
    int len = sizeof(testTemps) / sizeof(testTemps[0]);
    int iCount;
    
   
    
    for(iCount = 0; iCount < len; iCount ++) {
         int actual = isTemperatureNormal(testTemps[iCount]);
        // Output could be: -5.00C -> OUT-OF-RANGE | PASS
        printf("%7.2fC -> %12s | %s\n", testTemps[iCount], actual ? "NORMAL" : "OUT OF RANGE", actual == expected[iCount] ? "PASS" : "FAIL");
        
    }
    
    return 0;                   // Indicate successful execution (or) programme completes successfully.
}

//Function definition.
int isTemperatureNormal(float temp) {
    
    return (temp >= MIN_TEMP_C && temp <= MAX_TEMP_C);
}