#include <stdio.h>

/*! Function declaration */
int add(int , int);

int main(void) {

    int result = add(10, 20);       //< Call and execute the add(argument_1, argument_2). >      [ Note: Arguments are actual values ] 
    printf("Sum = %d\n", result);   //< displays the output on the console window. >
 
    return 0;                       //< Indicate successful execution (or) programme completes successfully. >
}


/*! Function definition */
int add(int n1, int n2) {          //< int add(parameter_1, parameter_2) >                      [ Note: Parameters are place-holders ]           
    
    return (n1 + n2);
}
