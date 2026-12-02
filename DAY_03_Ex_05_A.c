#include <stdio.h>

#define MIN_VOLTAGE_MV       3000 
#define MAX_VOLTAGE_MV       3600 

#define MV_2900         2900 
#define MV_3000         3000 
#define MV_3300         3300 
#define MV_3600         3600 
#define MV_3700         3700 

/*! Function declarations */
int isVoltageNormal(int volt_mV);
void display_message(int status);

int main(void) {
    
    int volt_status;
    
    volt_status = isVoltageNormal(MV_2900);         //! Call and execute the isVoltageNormal().
    display_message(volt_status);                   //! display the status of VOLTAGE_MV 
    
    volt_status = isVoltageNormal(MV_3000);         
    display_message(volt_status);
    
    volt_status = isVoltageNormal(MV_3300);
    display_message(volt_status);
    
    volt_status = isVoltageNormal(MV_3600);
    display_message(volt_status);
        
    volt_status = isVoltageNormal(MV_3700);
    display_message(volt_status);    
    
    return 0;                   //< Indicates successful execution (or) programe completes successfully. >
}

/*! Function definitions */
int isVoltageNormal(int volt_mV) {
    
    return (volt_mV >= MIN_VOLTAGE_MV && volt_mV <= MAX_VOLTAGE_MV);
}

void display_message(int status) {

    if (status) {

        printf("Voltage NORMAL\n");
        
    } else {

        printf("Voltage OUT-OF-RANGE\n");
        
    }
    
}
