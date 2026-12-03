#include <stdio.h>

#define SENSOR_COUNT        3 

// structure declaration..
typedef struct {
    
    char const *name;                   // String data..
    float (*process) (float);          // Function pointer..
    
} Sensor;

// Function declaration..
float processTemperature(float );
float processVoltage(float );
float processPressure(float );


int main(void) {
    
    /*! structure defining */
    Sensor sensors[SENSOR_COUNT] = {
        
        {"Tempeature", processTemperature},
        {"Voltage", processVoltage},
        {"Pressure", processPressure}
    };
    
    int iCount;
    
    /*! display user selection dashboard */
    for(iCount = 0; iCount < SENSOR_COUNT; iCount ++) {
        
        printf("%d. %s\n", iCount+1, sensors[iCount].name);
    }
    
    int opMode;
    float value;
    
    // Promt data from user..
    printf("Enter the operation Mode: ");
    if (scanf("%d", &opMode) != 1) {

        printf("Invalid operation mode! \n");
        return 1;
    }

    if (opMode < 1 || opMode > 3) {

        printf("Invalid sensor selection!\n");
        return 2;
    }

    opMode --;
    
    printf("Enter the respective value: ");
    if (scanf("%f", &value) != 1) {

        printf("Invalid sensor value!\n");
        return 3; 
    }

    
    float result = sensors[opMode].process(value);
    
    // Display output on the console window..
    printf("Result : %0.2f", result);
    
    return 0;               // Indicate successful exeuction..
}

// Function definition..
float processTemperature(float value) {
    
    return (value / 10.0f);
}

float processVoltage(float value) {
    
    return (value * 3.3f);
}

float processPressure(float value) {
    
    return (value * 0.5f);
}