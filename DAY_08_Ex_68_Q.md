Day 8 — Exercise 68: Binary Search

Concepts: Sorted arrays, searching algorithms, midpoint calculation and divide-and-conquer techniques.

1. Objective
Write a C program to search for a specific sensor value in a sorted array using the binary search algorithm and return its index.

2. Input

uint16_t sensor_data[] = {
    100U, 150U, 200U, 250U, 300U,
    350U, 400U, 450U, 500U
};

uint16_t search_value = 400U;

3. Visual representation
Binary search repeatedly divides the search interval into two halves and eliminates the half that cannot contain the target.

- Target value: 400 
    Iteration 1 
    [0]     [1]     [2]     [3]     [4]     [5]     [6]     [7]     [8]
    100     150     200     250     300     350     400     450     500 
    Low                             Mid                             High 
        -> 400 > 300 -> Search right half 
    
    Iteration 2
    [0]     [1]     [2]     [3]     [4]     [5]     [6]     [7]     [8] 
    100     150     200     250     300     350     400     450     500 
                                            Low     Mid             High 
        -> 400 == 400 -> Found at index '6'.
    - Found index = 6 
    - Comparisons = 2 
    - Status = FOUND 
    
4. Programming requirements
- Implement the following function:

int32_t BinarySearch(const uint16_t *arr,
                     uint16_t length,
                     uint16_t target);
                     
Conditions:
- Assume the input array is sorted in ascending order.
- Use an iterative while loop.
- Use low, high and mid indices.
- Return a matching index when the target is found.
- Return -1 if the target is not found.
- Handle NULL pointers and zero-length arrays.
- Do not modify the input array or use built-in search functions.

5. Expected output

Sorted Sensor Data:
100 150 200 250 300 350 400 450 500

Search Value : 400
Search Index : 6
Search Status: FOUND

Search Value : 425
Search Index : -1
Search Status: NOT FOUND

6. Hints
- Initialize search boundaries after input validation:
int32_t low = 0;
int32_t high = (int32_t)length - 1;

- Calculate the midpoint safely:
mid = low + (high - low) / 2;

Search conditions:
Condition	            Action
arr[mid] == target	    Return mid
arr[mid] < target	    low = mid + 1
arr[mid] > target	    high = mid - 1
low > high	            Return -1

Use signed indices to prevent unsigned underflow when calculating mid - 1.

7. Boundary test cases
Search value / Condition	Expected index
100 — First element	            0
300 — Middle element	        4
400 — Existing element      	6
500 — Last element	            8
425 — Not available	            -1
50 — Below minimum	            -1
600 — Above maximum	            -1
Empty array	                    -1
NULL pointer	                -1

8. Linear search vs. Binary search
Parameter	                    Linear search	    Binary search
Searching method	            Sequential	        Divide into halves
Sorted array required	        No	                Yes
Best-case complexity	        O(1)	            O(1)
Average-case complexity	        O(n)	            O(log n)
Worst-case complexity	        O(n)	            O(log n)
Auxiliary space (iterative)	    O(1)	            O(1)

Practical embedded applications: 
    Calibration tables, sorted fault-code tables, temperature lookup tables, device identification and configuration searching.

Remember: 
    Binary search requires sorted data. If duplicate values exist, this implementation may return any matching index.

9. Program dry run

- Case 1 — Target = 400

Iteration	Low	    High	Mid	    arr[mid]	Action
    1	    0	    8	    4	    300	        Search right
    2	    5	    8	    6	    400	        Return 6

- Case 2 — Target = 425

Iteration	Low	    High	Mid	    arr[mid]	Action
    1	    0	    8	    4	    300	        Search right
    2	    5	    8	    6	    400	        Search right
    3	    7	    8	    7	    450	        Search left
    Exit	7	    6	    —	    —	        Return -1

10. Linear search vs. Binary search
Worst-case element comparisons

Comparison counts for different array sizes
- 10 elements:
    Linear => 10 
    Binary => 4 
    
- 100 elements:
    Linear => 100 
    Binary => 7 

- 1000 elements:
    Linear => 1000 
    Binary => 10 
    
- 10000 elements:
    Linear => 10000 
    Binary => 14 
    

Your task: 
    Write the complete C program implementing BinarySearch()

