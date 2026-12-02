#include <stdio.h>

/*! Function declaration */
void displayWelcome(void);

int main(void) {
    
    /*! Function call happens here.. */
    displayWelcome();
    
    return 0;                       //< Indicate successful execution (or) program executes successfully.. >
}

/*!  Function definition */
void displayWelcome(void) {
    
    printf("Welcome to Embedded C\n");
    
}