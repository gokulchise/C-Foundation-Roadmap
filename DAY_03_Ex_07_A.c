
#include <stdio.h>


/*! Function declaration */
int findMaximum(int , int);

int main(void) {
    
    int num1, num2;                          //< Declare two integer variables..
    
    //! Prompt user to get input data.
    printf("Enter two integers: \n");
    //! Read input with input validation..
    if(scanf("%d%d", &num1, &num2) != 2) {
        
        printf("Invalid inputs!\n");
        return 1;
        
    }
    
    //! Call function to findout maximum between two..
    int max = findMaximum(num1, num2);
    
    //! Display the output value on the console window..
    printf("Max : %d\n", max);
    
    return 0;                   //< Indicate successful exeuction (or) programme completes successfully..
}

/*! Function definition */
int findMaximum(int n1, int n2) {
    
    return (n1 >= n2) ? n1 : n2;
}

