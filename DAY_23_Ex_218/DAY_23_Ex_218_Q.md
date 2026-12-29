Exercise 218 — External Symbols and Separate Compilation

Objective: 
	Implement a calibration module using external declarations, public functions and private static functions.


extern const int cal_offset;

int Cal_Apply(int raw);


Actual symbol inspection:
- Symbol				Type	Meaning
Cal_Apply				T		Global code symbol
cal_offset				R		Read-only data
offset					t		Local code symbol
Cal_Apply in main.o		U		Undefined external reference