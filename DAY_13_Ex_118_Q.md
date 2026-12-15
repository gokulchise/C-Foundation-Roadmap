Exercise 118: Local and Global Variable Scope

Concepts: File scope, block scope, function parameters, variable shadowing and variable visibility.

1. Objective
Write a C program to demonstrate global variables, local variables, nested block variables, function parameter scope and variable shadowing.

2. Input
int32_t global_value = 100;

- Inside main():
int32_t local_value = 200;

- Inside a nested block:
int32_t local_value = 300;

3. Programming requirements
- Implement the following functions:
void Global_Display(void);

void Global_Update(int32_t value);

void Local_Demonstrate(void);

void Block_Demonstrate(void);

void Shadow_Demonstrate(void);

void Parameter_Demonstrate(int32_t value);

Conditions:
- Access the global variable from multiple functions.
- Update the global variable from 100 to 500.
- Demonstrate independent local variables in different functions.
- Demonstrate nested block scope.
- Demonstrate local variables shadowing global variables.
- Verify that modifying a function parameter does not modify the caller's integer variable.
- Verify that shadowing does not modify the original variable.
- Do not use dynamic memory allocation.

4. Variable scope concept

     ___________________________________________________
    |                                                   |
    |   File scope:                                     |
    |   global_value = 100                              |
    |    ___________________________________________    |
    |   |                                           |   |   
    |   |   main() block scope:                     |   |
    |   |   local_value = 200                       |   |
    |   |    ___________________________________    |   |
    |   |   |                                   |   |   |
    |   |   |   Nested block scope:             |   |   |
    |   |   |   local_value = 300               |   |   |
    |   |   |   "Shadows the outer local_value" |   |   |
    |   |   |___________________________________|   |   |
    |   |___________________________________________|   |
    |___________________________________________________|

    The innermost visible declaration takes precedence when identifiers have the same name.

5. Expected output
--- Local and Global Variable Scope ---

Global Variable:

Initial Global Value : 100
Updated Global Value : 500

Local Variables:

main() Local Value   : 200
Function Local Value : 250
main() Local Value   : 200

Nested Block Scope:

Before Block         : 200
Inside Block         : 300
After Block          : 200

Variable Shadowing:

Local Shadow Value   : 999
Actual Global Value  : 500

Function Parameter:

Caller Value Before  : 50
Parameter Before     : 50
Parameter After      : 100
Caller Value After   : 50

--- Verification ---

Global Access Test         : PASSED
Local Independence Test    : PASSED
Block Scope Test           : PASSED
Shadowing Test             : PASSED
Pass-by-Value Test         : PASSED

Variable Scope Status: COMPLETED

6. Test cases
Operation	                                Expected result
Read global variable	                    100
Update global variable	                    500
Declare independent function variable	    250
Access nested block variable	            300
Exit nested block	                        Outer value = 200
Shadow global variable	                    Local value = 999
Access original global after shadowing	    500
Modify function parameter	                Caller value remains 50

7. Hints
- Global variable access:
int32_t global_value = 100;

void Global_Update(int32_t value)
{
    global_value = value;
}

- Nested block scope:
int32_t value = 200;

{
    int32_t value = 300;
    // Inner block variable 
}

// Outer value remains 200 

- Variable shadowing:
void Shadow_Demonstrate(void)
{
    int32_t global_value = 999;

    // Accesses the local variable 
}

8. Practical embedded applications
Application	                Purpose
Sensor drivers	            Local measurement variables
System configuration	    Shared global parameters
State machines	            System state management
Communication drivers	    Temporary processing variables
Firmware debugging	        Identify unintended variable shadowing

Time complexity: O(1).
Auxiliary space: O(1).

Implementation note: 
    Variable shadowing is intentionally demonstrated for learning. Avoid unnecessary shadowing in production firmware and use the GCC -Wshadow warning to detect it. In standard C, function parameters in a function definition have block scope; function scope specifically applies to labels.

Remember: 
    Scope determines where an identifier is visible, not how long its object exists.