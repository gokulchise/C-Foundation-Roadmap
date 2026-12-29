Exercise 190 — Edge Detection with a Defined Initial State

Objective: 
	Detect rising and falling digital input edges without generating a false startup event.


typedef enum
{
    NO_EDGE,
    RISING,
    FALLING

} Edge;


Pictorial explanation:

											  Rising
	1	------------------------|			  |---------
								|			  |
	0 							|_____________|
		Initial sample			Falling