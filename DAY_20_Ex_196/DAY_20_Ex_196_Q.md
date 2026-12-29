Exercise 196 — Capstone: Event-Driven Freshness Supervisor

Objective: 
	Develop an industrial sensor freshness monitoring system using event notifications, wrap-safe timing and simulated protection control.

- Application requirements

Sensor				Maximum measurement age
Temperature			150 ms
Voltage				250 ms

- The relay must remain OFF until both sensors have provided valid measurements. 
- A stale measurement or communication failure switches the relay OFF. 
- A new valid measurement can restore the corresponding channel.