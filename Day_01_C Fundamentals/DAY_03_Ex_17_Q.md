Day 3 - Exercise 17: Add a sensor-status function .

Now let's add a third function to classify the calculated temperature. 

Use these limits:
    #define MIN_TEMP_C  0.0f 
    #define MAX_TEMP_C  100.0f 
    
Write the function:
    int isTemperatureNormal(float temperature);
    
Requirements:
    1. Return '1' if temperature is between "0 C and 100 C", inclusive.
    2. Return '0' otherwise. 
    3. Reuse your ADC-to-voltage and voltage-to-temperature functions from Exercise 16.
    4. Print the calculated temperature and whether it is "NORMAL" or "OUT OF RANGE".
    
Expected results:
    adc Count: 1050 -> Temperature is NORMAL = 34.62C, ADC value : 1050, voltage in milliVolts: 846.15mV

TEST_CASE_EN:    
Test these temepratures directly using the new function:
    "-5.0f, 0.0f, 50.0f, 100.0f, and 105.0f".
    
Expected return values: "0, 1, 1, 1, 0".