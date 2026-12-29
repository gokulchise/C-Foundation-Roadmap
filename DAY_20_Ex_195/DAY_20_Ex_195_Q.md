Exercise 195 — Nonblocking Transaction with a Deadline

Objective: 
	Implement a non-blocking peripheral transaction supporting successful completion, timeout and communication failure.


typedef enum
{
    IDLE,
    BUSY,
    DONE,
    TIMEOUT,
    IO_ERROR

} TxState;


Explanation: 
	- Start the transaction, return control to the application, and periodically poll the transaction status. 
	- Timeout takes precedence when the deadline is reached.