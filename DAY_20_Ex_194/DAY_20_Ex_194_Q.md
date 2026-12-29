Exercise 194 — Critical-Section Hooks and Coherent Snapshots

Objective: 
	Read multiple shared variables consistently using reusable critical-section hooks.


typedef uintptr_t (*Enter)(void *);
typedef void (*Leave)(void *, uintptr_t);

typedef struct
{
    Enter enter;
    Leave leave;
    void *ctx;

} Critical;


Explanation: 
	- Both writer and reader use the same synchronization mechanism. 
	- The reader copies the complete shared structure before leaving the critical section.