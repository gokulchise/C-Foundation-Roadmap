Day 8 — Exercise 71: Insertion Sort

Concepts: Arrays, nested loops, element shifting, sorting algorithms and index management.

1. Objective
Write a C program to sort an array of sensor readings in ascending order using the Insertion Sort algorithm.

Insertion Sort selects an element, shifts larger elements towards the right and inserts the selected element into its correct position within the sorted portion.

2. Input
uint16_t sensor_data[] = {
    320U, 120U, 450U, 180U, 280U, 250U
};

3. Visual representation

    Orginal array:
    320     120     450     180     280     250 
    ---
    Pass 1 - Insert 120 
    120     320     450     180     280     250 
    -----------
    Pass 2 - Insert 450 
    120     320     450     180     280     250 
    -------------------
    Pass 3 - Insert 180 
    120     180     320     450     280     250 
    ---------------------------
    Pass 4 - Insert 280 
    120     180     280     320     450     250 
    -----------------------------------
    Pass 5 - Insert 250 
    120     180     250     280     320     450 
    -------------------------------------------
-> '-' -> Sorted portion 
-> " " -> Unsorted portion 

4. Programming requirements
- Implement the following functions:
void InsertionSort(uint16_t *arr, uint16_t length);
void PrintArray(const uint16_t *arr, uint16_t length);

Function	        Purpose
InsertionSort()	    Sort the array in ascending order
PrintArray()	    Display array elements

Conditions:
- Start sorting from index 1.
- Use a key variable to store the current element.
- Shift larger elements one position towards the right.
- Insert the key into its correct position.
- Prevent unsigned index underflow.
- Handle NULL pointers and arrays with fewer than two elements.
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

- Select the current element:
key = arr[i];
j = i;

- Shift larger elements towards the right:
while ((j > 0U) && (arr[j - 1U] > key))
{
    arr[j] = arr[j - 1U];
    j--;
}

- Insert the key:
arr[j] = key;

The "j > 0U" condition prevents accessing an invalid negative array index.

7. Boundary test cases
Input array	        Expected result
30, 10, 20	        10, 20, 30
10, 20, 30	        10, 20, 30
30, 20, 10	        10, 20, 30
20, 10, 20	        10, 20, 20
50	                50
Zero-length array	No operation
NULL pointer	    No operation

8. Sorting algorithm comparison

Parameter	        Bubble Sort	        Selection Sort	    Insertion Sort
Method	            Swapping	        Minimum selection	Shifting and insertion
Best case	        O(n), optimized	    O(n²)	            O(n)
Average case	    O(n²)	            O(n²)	            O(n²)
Worst case	        O(n²)	            O(n²)	            O(n²)
Auxiliary space	    O(1)	            O(1)	            O(1)
Stable sorting	    Yes	                No	                Yes
In-place sorting	Yes	                Yes	                Yes

- Element comparisons for our sensor array:
    - Bubble Sort         => 14 
    - Selection Sort      => 15 
    - Insertion Sort      => 12 
- Insertion Sort requires fewer element comparisons for this particular dataset. 
- This does not necessarily mean lower execution time on every MCU. 

Practical embedded applications: 
    Sorting sensor readings, median filtering, organizing small datasets and sorting nearly sorted measurement data.

Remember: 
    Bubble Sort swaps, Selection Sort selects, and Insertion Sort shifts and inserts.


Your task: 
    Write the complete C program implementing InsertionSort() and PrintArray().
