Exercise 232 — Integer Affine Calibration Using Gain in PPM

Objective: 
	Calibrate sensor measurements using integer gain and offset calculations.

	y = round ( x * Gppm / 10^6 ) + offset;

- Input:
int32_t raw      = 1000;
int32_t gain_ppm = 1020000;
int32_t offset   = -10;


- Actual output:
Calibrated=1010
Signed rounding and overflow rejection PASS


Explanation: 
	A gain of 1,020,000 ppm represents a multiplier of 1.02. A 64-bit intermediate prevents overflow during multiplication of the 32-bit operands.