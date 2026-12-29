Exercise 234 — Streaming Mean and Variance Using Welford Updates

Objective: 
	Calculate the mean and sample variance without storing all previous sensor measurements.

typedef struct
{
    uint32_t count;
    double mean;
    double m2;

} Stats;


- Input:
2, 4, 4, 4, 5, 5, 7, 9


- Mean				=>	5.000
- Sample variance	=> 	4.571429


- Complexity: 
	O(1) per sample and O(1) storage.

- Application: 
	Sensor noise analysis, predictive maintenance and measurement statistics.