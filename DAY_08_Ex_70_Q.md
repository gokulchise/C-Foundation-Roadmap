Day 8 — Exercise 70: Selection Sort

Concepts: Arrays, nested loops, minimum element selection, swapping and sorting algorithms.

1. Objective
Write a C program to sort an array of sensor readings in ascending order using the Selection Sort algorithm.

Selection Sort finds the minimum element in the unsorted portion and places it at the beginning of that portion during each pass.

2. Input
uint16_t sensor_data[] = {
    320U, 120U, 450U, 180U, 280U, 250U
};

3. Visual representation
    
    Original array 
    320     120     450     180     280     250 
    
    Pass 1 - Select 120 
    120     320     450     180     280     250 
    ---
    Pass 2 - Select 180 
    120     180     450     320     280     250 
    -----------
    Pass 3 - Select 250 
    120     180     250     320     280     450 
    -------------------
    Pass 4 - Select 280 
    120     180     250     280     320     450 
    ---------------------------
    Pass 5 - Already in position 
    120     180     250     280     320     450 
    -------------------------------------------
    
-> " " -> Unsorted region 
-> '-' -> Sorted region 

4. Programming requirements
- Implement the following functions:
void SelectionSort(uint16_t *arr, uint16_t length);
void PrintArray(const uint16_t *arr, uint16_t length);

Function	        Purpose
SelectionSort()	    Sort the array in ascending order
PrintArray()	    Display array elements

Conditions:
- Use nested loops.
- Find the minimum element in the unsorted region.
- Use min_index to track the minimum element.
- Swap only when min_index != i.
- Handle NULL pointers and arrays containing fewer than two elements.
- Do not use qsort(), additional arrays or dynamic memory allocation.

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

- Initialize the minimum index for each pass:
min_index = i;

- Find the minimum element:
for (uint16_t j = i + 1U; j < length; j++)
{
    if (arr[j] < arr[min_index])
    {
        min_index = j;
    }
}

- Swap the minimum element into its correct position:
if (min_index != i)
{
    temp = arr[i];
    arr[i] = arr[min_index];
    arr[min_index] = temp;
}

7. Boundary test cases

Input array	        Expected result
30, 10, 20	        10, 20, 30
10, 20, 30	        10, 20, 30
30, 20, 10	        10, 20, 30
20, 10, 20	        10, 20, 20
50	                50
Zero-length array	No operation
NULL pointer	    No operation

8. Bubble Sort vs. Selection Sort

Parameter	        Bubble Sort	        Selection Sort
Method	            Adjacent swapping	Minimum selection
Best case	        O(n), optimized	    O(n²)
Average case	    O(n²)	            O(n²)
Worst case	        O(n²)	            O(n²)
Maximum swaps	    O(n²)	            O(n)
Auxiliary space	    O(1)	            O(1)
Stable sorting	    Yes	                No, standard implementation
In-place sorting	Yes	                Yes

Practical embedded applications: 
    Sorting small sensor datasets, ranking measurements and applications requiring fewer memory write operations.

Remember: 
    Selection Sort performs at most one swap per pass, but still scans the remaining unsorted elements even when the array is already sorted.

9. Bubble sort vs Selection sort 
    
    Performance for the given sensor array:
    - Total comparison:
        Bubble Sort     => 14 
        Selection Sort  => 15 
    
    - Total swaps:
        Bubble Sort     => 8 
        Selection Sort  => 4 
        
Selection Sort performs "50%" fewer swaps for this particular input array. 


Your task: 
    Write the complete C program implementing SelectionSort() and PrintArray().
