#include <stdio.h>

#define MIN_READING     100
#define MAX_READING     900

// Function declration..
int isReadingValid(int reading);

int main(void) {
    
    int data;
    
    // Prompt user for input data..
    printf("Input data: ");
    if(scanf("%d", &data) != 1) {
        printf("Invalid input!\n");
        return -1;
    }
    
    if(isReadingValid(data)) {
        printf("This %d is valid data\n", data);
    } else {
        printf("This %d is not-valid data\n", data);
    }
    
    return 0;               // Indicate successful execution (or) programe completes successfully..
}

// Function definition here..
int isReadingValid(int reading) {
    
    return (reading >= MIN_READING && reading <= MAX_READING);
}
