Exercise 203 — Versioned Interface and Capability Checks

Objective: 
	Validate driver interface compatibility using version numbers, capability masks and required callbacks.


#define ABI_VERSION 1U
#define CAP_READ    UINT32_C(1)
#define CAP_WRITE   UINT32_C(2)


Explanation: 
	Reject incompatible interface versions, unavailable capabilities and missing function pointers before using a driver.