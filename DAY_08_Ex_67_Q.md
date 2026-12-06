Exercise 67 — Linear Search

Concepts: Arrays, pointers, searching algorithms and time complexity.

1. Objective
Write a C program to search for a specific sensor value in an array using the linear search algorithm and return its index.

2. Input

uint16_t sensor_data[] = {
    120U, 250U, 180U, 320U, 450U, 280U
};

uint16_t search_value = 320U;

3. Visual representation

    Search value: 320 
    [0]     [1]     [2]     [3]     [4]     [5] 
    120     250     180     320     450     280 
    No      No      No      Yes 
    |------------------------->|
        Sequential searching 
    
    - Found index = 3 
    - Comparisons = 4 
    - Status = FOUND 
Search from index '0' and stop immediately when the target value is found. 

4. Programming requirements
- Implement the following function:
int32_t LinearSearch(const uint16_t *arr,
                     uint16_t length,
                     uint16_t target);
                     
Conditions:
- Use a loop to compare each array element.
- Return the index of the first matching element.
- Return -1 if the target is not found.
- Handle NULL pointers and zero-length arrays.
- Do not modify or sort the input array.
- Do not use built-in searching functions.

5. Expected output

Sensor Data:
120 250 180 320 450 280

Search Value : 320
Search Index : 3
Search Status: FOUND

Search Value : 500
Search Index : -1
Search Status: NOT FOUND

6. Boundary test cases

Search value / Condition	Expected index
120 — First element	            0
320 — Middle element	        3
280 — Last element	            5
500 — Not available	            -1
Duplicate values	            First matching index
Empty array	                    -1
NULL pointer	                -1

7. Hints
- Validate the input:
if ((arr == NULL) || (length == 0U))
{
    return -1;
}

- Search each element:
for (uint16_t i = 0U; i < length; i++)
{
    if (arr[i] == target)
    {
        return (int32_t)i;
    }
}

- Return failure when no match exists:
return -1;

8. Key concepts

Parameter	                Description
Searching method	        Sequential comparison
Sorted array required	    No
Best-case complexity	    O(1)
Average-case complexity	    O(n)
Worst-case complexity	    O(n)
Auxiliary space	            O(1)

Practical embedded applications: 
    Fault-code searching, device ID identification, sensor data searching, command lookup and configuration table searching.

Remember: 
    Linear search works on both sorted and unsorted arrays.

Your task: Write the complete C program implementing LinearSearch().
