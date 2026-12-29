Exercise 210 — State-Transition Matrix Verification
Objective: 
	Verify every state-event combination of a motor-control state machine.


State		START		STOP		TRIP		RESET
IDLE		RUNNING		Reject		FAULT		Reject
RUNNING		Reject		IDLE		FAULT		Reject
FAULT		Reject		Reject		FAULT		IDLE

Explanation: 
	Compare the actual transition against an independently defined specification matrix.