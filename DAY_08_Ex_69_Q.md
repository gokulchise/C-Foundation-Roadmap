Day 8 — Exercise 69: Bubble Sort

Concepts: Arrays, nested loops, swapping, sorting algorithms and early termination.

1. Objective
Write a C program to sort an array of sensor readings in ascending order using the Bubble Sort algorithm.

Bubble Sort compares adjacent elements and swaps them if they are in the wrong order. 
After each complete pass, the largest remaining unsorted element reaches its correct position.

2. Input
uint16_t sensor_data[] = {
    320U, 120U, 450U, 180U, 280U, 250U
};

3. Visual representation

    Original array
    320     120     450     180     280     250 
    
    Pass 1 
    120     320     180     280     250     450 
                                            ---
    Pass 2 
    120     180     280     250     320     450 
                                    -----------
    Pass 3 
    120     180     250     280     320     450 
                            -------------------
    Pass 4 
    120     180     250     280     320     450 
    -------------------------------------------
- " " -> Unsorted region 
- "-" -> Confirmed sorted.

4. Programming requirements
- Implement the following functions:

void BubbleSort(uint16_t *arr, uint16_t length);

void PrintArray(const uint16_t *arr, uint16_t length);

Function	    Purpose
BubbleSort()	Sort the array in ascending order
PrintArray()	Display array elements

Conditions:
- Use nested loops.
- Compare and swap adjacent elements.
- Use a swapped flag for early termination.
- Handle NULL pointers and arrays containing fewer than two elements.
- Modify the original array without using an additional array.
- Do not use qsort() or dynamic memory allocation.

5. Expected output

Original Sensor Data:
320 120 450 180 280 250

Sorted Sensor Data:
120 180 250 280 320 450

Sorting Status: COMPLETED

6. Hints
- Validate input:
if ((arr == NULL) || (length < 2U))
{
    return;
}

- Compare adjacent elements:
if (arr[j] > arr[j + 1U])

- Swap elements:
uint16_t temp = arr[j];

arr[j] = arr[j + 1U];
arr[j + 1U] = temp;

swapped = 1U;

- Reduce comparisons after each pass:
j < (length - i - 1U)

- Early termination:
if (swapped == 0U)
{
    break;
}

Reset swapped to zero before every new pass.

7. Boundary test cases
Input array	        Expected result
30, 10, 20	        10, 20, 30
10, 20, 30	        10, 20, 30
30, 20, 10	        10, 20, 30
20, 10, 20	        10, 20, 20
50	                50
Zero-length array	No operation
NULL pointer	    No operation

8. Key concepts

Parameter	                Description
Sorting order	            Ascending
Best-case complexity	    O(n) with early termination
Average-case complexity	    O(n²)
Worst-case complexity	    O(n²)
Auxiliary space	            O(1)
In-place sorting	        Yes
Stable sorting	            Yes, when swapping only greater elements
Dynamic allocation	        Not required

Practical embedded applications: 
    Sorting small sensor datasets, ranking ADC samples, preparing median filters and organizing measurement data.

Remember: 
    Bubble Sort is simple and memory-efficient, but inefficient for large datasets.

Your task: 
    Write the complete C program implementing BubbleSort() and PrintArray(). 
