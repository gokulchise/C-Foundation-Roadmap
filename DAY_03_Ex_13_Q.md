Day 3 - Exercise 13: Sensor reading validation 

Now let's practise combining functions with defensive programming,
using an embedded-system example.

Task: Write a function that validates a sensor reading.

Requirements:
1. Function declaration:
    int isReadingValid(int reading);

2. Define these thresholds:
    #define MIN_READING 100 
    #define MAX_READING 900 

3. Return '1' if the reading is between "100" and "900", inclusive;
   otherwise, return '0'.

4. In "main()", test the readings "50, 100, 500, 900, and 950".

Expected results:
    Reading     Expected return 
      50              0 
      100             1
      500             1
      900             1 
      950             0