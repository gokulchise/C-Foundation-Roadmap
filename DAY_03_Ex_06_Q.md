Day 3 - Exercise 6: Check two sensor conditions 

Scenario: 
    An embedded device should report normal operation only when both its temperature and 
voltage are within their operating limits. 

Requirements:
    Write a complete C program defining this function:
    int isSystemNormal(int temperature, int voltage_mV);

The function must return '1' only when "both" conditions are true:
    - Temperature: 10 C to 50 C, inclusive.
    - Voltage: 3000 mV to 3600 mV, inclusive. 
    Otherwise, return '0'.

Test these three combinations:
        Temperature    Voltage     Expected result 
            25 C       3300 mV      1 -> NORMAL 
            55 C       3300 mV      0 -> Not normal 
            25 C       3700 mV      0 -> Not normal 