Exercise 236 — Capstone: Calibrated ADC Processing Pipeline

Objective: Integrate ADC conversion, integer calibration, fixed-point filtering, threshold detection and input validation.

1. Application requirements
Parameter					Value
ADC resolution				12 bits
ADC reference				3300 mV
Calibration gain			1.02
Calibration offset			−10 mV
Filter coefficient			0.25
Alarm threshold	Above 		3000 mV

2. Complete modular project
ex236/
├── pipeline.h
├── pipeline.c
├── main.c
├── check.h
├── README.md
└── output.txt


3. Software architecture

	12-bit ADC input
		0–4095
			|
	ADC-to-voltage conversion
		Millivolts
			|
	Gain and offset calibration
		Integer ppm calculation
			|
	Q16 low-pass filter
		Noise reduction
			|
	Threshold comparison
	Filtered value > 3000 mV
			|
	Processed measurement and alarm
		Application output

4. Actual application results
ADC input		Voltage		Calibrated		Filtered	Alarm
2048			1650 mV		1673 mV			1673 mV		OFF
4095			3300 mV		3356 mV			2094 mV		OFF
4096			Invalid		—				Preserved	Unchanged
4095, repeated	3300 mV		3356 mV			3356 mV		ON


- Simulated 12-bit ADC value	=> 2048

	ADC voltage			=> 1650 mV
	Calibrated voltage	=> 1673 mV

Alarm after filter settlesINACTIVE
This illustrates the steady-state result, not the transient filter response.

- Actual verification output:
Calibration, filter, alarm and
invalid-input preservation PASS