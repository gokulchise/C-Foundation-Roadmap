Exercise 176 — Capstone: Callback-Driven Multi-Sensor Monitoring Framework

Objective: 
	Integrate function pointers, driver abstraction, periodic scheduling, event notifications and fault-protection callbacks into one modular application.

1. Application requirements
	Sensor			Sampling interval	Upper limit
	Temperature		100 ms				80°C
	Voltage			200 ms				5000 mV

The application must periodically read each sensor, generate measurement events, notify registered observers 
and latch simulated protection faults when a measurement exceeds its limit or communication fails.