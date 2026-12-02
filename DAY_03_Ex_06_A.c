#include <stdio.h>

#define MIN_TEMP_THRESHOLD      10 
#define MAX_TEMP_THRESHOLD      50
#define MIN_VOLT_THRESHOLD      3000 
#define MAX_VOLT_THRESHOLD      3600 


/*! Function declaration */
int isSystemNormal(int temp, int v_mV);

int main(void) {
    
    int temperature, volt_mV;
    
    /*! Ask user to enter input data */
    printf("Enter the temperature: ");
    if(scanf("%d", &temperature) != 1) {      //! Validate the input data
        printf("Invalid input\n");
        return 1;
    }

    /*! Ask user to enter input data */
    printf("Enter the Voltage (in mV) : ");
    if(scanf("%d", &volt_mV) != 1) {         //! Validate the input data
        printf("Invalid input\n");
        return 2; 
    }

    /*! display the results based on isSystemNormal() execution */
    if(isSystemNormal(temperature, volt_mV))
        printf("System under NORMAL condition\n");
    else 
        printf("System operating outside normal limits\n");
    
    
    return 0;                   //! Indicate successful execution (or) Programe completes successfully.
}


/*! Function definition */
int isSystemNormal(int temp, int v_mV) {
    
    return ((temp >= MIN_TEMP_THRESHOLD && temp <= MAX_TEMP_THRESHOLD) && (v_mV >= MIN_VOLT_THRESHOLD && v_mV <= MAX_VOLT_THRESHOLD));
    
}
