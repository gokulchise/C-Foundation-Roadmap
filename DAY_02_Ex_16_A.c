
#include <stdio.h>

#define READ_SENSOR         1 
#define CHK_BAT             2 
#define EXIT                3

int main(void) {
    
    int option;
   
   do { 
       
    printf("MENU:\n");
    printf("1. Read sensor\n");
    printf("2. Check battery\n");
    printf("3. Exit\n");
    
    printf("Select option: ");
    if(scanf("%d", &option) != 1) {
        
        printf("Invalid input!\n");
        return 1;
        
    }
    
    switch(option) {
        
        case READ_SENSOR:
            printf("Reading sensor...\n");
            break;
            
        case CHK_BAT:   
            printf("Checking battery...\n");
            break;
            
        case EXIT:
            printf("Exiting program...\n");
            break;
            
        default:
            printf("Invalid option!\n");
            
    }
    
   } while(option != EXIT);
    
    return 0;                               /*! Indicates successful exeuction (or) Programme completes successfully. */
}