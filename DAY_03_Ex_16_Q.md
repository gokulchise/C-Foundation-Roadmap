
Day 3 - Exercise 16: Combine ADC conversion and temperature calculation 

Now let's combine the previous two exercise into one small embedded-style program.

Assume the ADC measures a temperature sensor with the same model:
    - ADC resolution: 12-bit, maximum count "4095".
    - Reference voltage: 3300 mV 
    - Sensor output at "0 C: 500 mV".
    - Sensor sensitivity: 10 mV/C 
    
Write these two functions:
    float adcToMillivolts(unsigned int adcCount);
    float millivoltsToTemperature(float voltage_mV);
    
In main():
    1. Read one ADC count from the user. 
    2. Reject values greater than "4095".
    3. Convert the ADC count to millivolts. 
    4. Convert the millivolts to temperature. 
    5. Print the ADC count, voltage, and temperature. 
    
Test case:
    ADC count "2048" should produce approximately "1650.40 mV and 115.04 C".