Exercise 206 — Capstone: Modular Sensor Service

Objective: 
	Integrate driver abstraction, version validation, configuration management, periodic sampling, diagnostic tracking and resource lifecycle management.

Complete project:
ex206/
├── sensor_service.h
├── sensor_service.c
├── main.c
├── check.h
├── README.md
└── output.txt


- Public APIs:
Status Service_Start(Service *, const SensorOps *,
                     Clock, void *, const Config *);

Status Service_Configure(Service *, const Config *);
Status Service_Poll(Service *);
Status Service_Get(const Service *, int32_t *);
void Service_Stop(Service *);


- Application behavior
Time	Event						Last good reading
0 ms	Initialization				Unavailable
99 ms	Sampling not due			Unavailable
100 ms	Successful reading			36.5°C
200 ms	Communication failure		36.5°C
300 ms	Communication recovered		40.0°C