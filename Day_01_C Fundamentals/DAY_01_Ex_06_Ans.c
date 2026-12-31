#include <stdio.h>

int main(void) {
    
    int n1, n2, n3;                         // Declare three integer variables.
    
    /*! Ask user to enter three numbers */
    printf("Enter three numbers : \n");
    /*! Read, store and validate the inputs */
    if (scanf("%d %d %d", &n1, &n2, &n3) != 3) {
        
        printf("Invalid inputs!\n");
        return 1;
        
    }
    
    /*! Find-out larger among three numbers */
    if (n1 >= n2) {
        
        if (n1 > n3) {
            
            printf("n1 = %d is larger. \n", n1);
            
        } else {
            
            printf("n3 = %d is larger. \n", n3);
            
        }
        
    } else {
        
        printf("n2 = %d is larger. \n", n2);
        
    }
    
    return 0;                               // Indicate successful execution..
}