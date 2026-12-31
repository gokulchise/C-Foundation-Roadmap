Day 3 - Exercise 15: Convert ADC voltage to temperature 

Now let's combine a conversion formula wiht an embedded sensor example.

Assume a hypothetical temeprature sensor has this linear output:
    - "500 mV" corresponds to "0 C".
    - Every additional "10 mV" corresponds to a "1 C" increase.
    
The conversion formula is: 
    Tc = VmV - 500 / 10 
    
Task is to write this function:
    float millivoltsToTemperature(float voltage_mV);
    
Requirements:
    1. Define "SENSOR_ZERO_MV" as "500.0f".
    2. Define "MV_PER_DEGREE_C" as "10.0f".
    3. Convert the input voltage to temperature and return it. 
    4. Test "500 mV, 750 mV, and 1000 mV".
    5. Print the temeprature to two decimal places. 
    
Expected temepratures: "0.00 C, 25.00 C, and 50.00 C".