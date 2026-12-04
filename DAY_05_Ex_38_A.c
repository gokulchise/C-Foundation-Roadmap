#include <stdio.h>
#include <stdint.h>

#define TOTAL_BITS          8U 

#define WIDTH_OF_MODE       2U 
#define WIDTH_OF_SPEED      3U 
#define WIDTH_OF_PULL       2U 
#define WIDTH_OF_ENABLE     1U 

#define POS_OF_MODE         6U 
#define POS_OF_SPEED        3U 
#define POS_OF_PULL         1U 
#define POS_OF_ENABLE       0U 

typedef enum {
    REGISTER_OK = 0, 
    REGISTER_INVALID_PARAM,
    REGISTER_INVALID_VALUE
    
} eRegisterResult;


// Function declaration:
eRegisterResult Register_SetField(uint8_t *reg, uint8_t position, uint8_t width, uint8_t value);
eRegisterResult Register_ClearField(uint8_t *reg, uint8_t position, uint8_t width);
eRegisterResult Register_GetField(const uint8_t *reg, uint8_t position, uint8_t width, uint8_t *value);


int main(void) {
    
    eRegisterResult result;     // Define the enumerator-type variable..
    
    
    uint8_t configReg = 0x00;   // Declare and initialize configure register to zero..
    
    printf("=============================================== \n");
    printf("       PERIPHERAL REGISTER CONIGURATION         \n");
    printf("=============================================== \n");
    printf("Operation           HEX             BINARY      \n");
    printf("----------------------------------------------- \n");
    printf("Initial Register    0x%02X          0b%08b      \n", configReg, configReg);
    
    // Set MODE = 2:
    result = Register_SetField(&configReg, POS_OF_MODE, WIDTH_OF_MODE, 2);
    if(result != REGISTER_OK) {
        printf("MODE configuration failed: %u \n", (unsigned)result);
        return 1;
    } else {
        printf("MODE = 2            0x%02X          0b%08b      \n", configReg, configReg);
    }
    
    // Set SPEED = 5:
    result = Register_SetField(&configReg, POS_OF_SPEED, WIDTH_OF_SPEED, 5);
    if(result != REGISTER_OK) {
        printf("SPEED configuration failed: %u \n", (unsigned)result);
        return 1;
    } else {
        printf("SPEED = 5           0x%02X          0b%08b      \n", configReg, configReg);
    }
    
    // Set PULL = 1:
    result = Register_SetField(&configReg, POS_OF_PULL, WIDTH_OF_PULL, 1);
    if(result != REGISTER_OK) {
        printf("PULL configuration failed: %u \n", (unsigned)result); 
        return 1;
    } else {
        printf("PULL = 1            0x%02X          0b%08b      \n", configReg, configReg);
    }

    
    // Set ENABLE = 1:
    result = Register_SetField(&configReg, POS_OF_ENABLE, WIDTH_OF_ENABLE, 1);
    if(result != REGISTER_OK) {
        printf("ENABLE configuration failed: %u \n", (unsigned)result);
        return 1;
    } else {
        printf("ENABLE = 1          0x%02X          0b%08b      \n", configReg, configReg);
    }
    
    // Read SPEED:
    uint8_t speedValue = 0x00;
    result = Register_GetField(&configReg, POS_OF_SPEED, WIDTH_OF_SPEED, &speedValue);
    
    if (result == REGISTER_OK) {
        printf("Read SPEED          %u                          \n", (unsigned)speedValue);
    } else {
        printf("Read failed. Error : %d                         \n", (int) result);
        return 1;
    }
    
    // Set SPEED = 3:
    result = Register_SetField(&configReg, POS_OF_SPEED, WIDTH_OF_SPEED, 3);
    if(result != REGISTER_OK) {
        printf("SPEED configuration failed: %u \n", (unsigned)result);
        return 1;
    } else {
        printf("SPEED = 3           0x%02X          0b%08b      \n", configReg, configReg);
    }
    
    // Clear PULL 
    result = Register_ClearField(&configReg, POS_OF_PULL, WIDTH_OF_PULL);
    if(result != REGISTER_OK) {
        printf("PULL configuration failed: %u \n", (unsigned)result);
        return 1;
    } else {
        printf("Clear PULL          0x%02X          0b%08b      \n", configReg, configReg);
    }
    
    printf("\n");
    printf("----------------------------------------------- \n");
    
    printf("Final Register      0x%02X          0b%08b      \n", configReg, configReg);
    
    return 0;                   // Indicate successful exeuction (or) programme completes successfully..
}

// Function definition:
eRegisterResult Register_SetField(uint8_t *reg, uint8_t position, uint8_t width, uint8_t value) {
    
    
    if (reg == NULL) {
        return REGISTER_INVALID_PARAM;
    }
    
    
    // Input validation check (or) Handle validation process..
    if ((position >= TOTAL_BITS) || (width > TOTAL_BITS) || (width == 0U) || (position+width > TOTAL_BITS)) {
        
        return REGISTER_INVALID_PARAM;                    // Reject invalid parameters without modifying the register. 
    } else {
        
        // Generate fieldMask for required width:
        uint8_t fieldMask = (uint8_t)((1U << width) - 1U);  // ((1U << 2) - 1U) => 3 (0000 0011) of MODE 
        
         if (value > fieldMask) {                           // value = 3 & fieldMask = 3 -> It's ok , but value = 5 & fieldMask = 3 -> Error..
             
             return REGISTER_INVALID_VALUE;
             
         } else {
        
            // Move the fieldMask to corresponding position:
            fieldMask = fieldMask << position;                  // (0000 0011) << 6 => (1100 0000) of MODE
        
       
            // Clear a field before setting:
            *reg = *reg & (uint8_t)~(fieldMask);
        
            // Set a field w.r.t value..
            *reg = (*reg | ((value << position) & fieldMask));
        
            return REGISTER_OK;
         }
    }
}

eRegisterResult Register_GetField(const uint8_t *reg, uint8_t position, uint8_t width, uint8_t *value) {
    
    if(reg == NULL || value == NULL) {
        return REGISTER_INVALID_PARAM;
    }
    
    // Input validation:
    if ((position >= TOTAL_BITS) || (width > TOTAL_BITS) || (width == 0U) || (width+position > TOTAL_BITS)) {
        
        return REGISTER_INVALID_PARAM;                              // Reject invalid parameters without modifying the register. 
        
    } else {
        
        uint8_t fieldMask = (uint8_t)((1U << width) - 1U);          // Generate a field mask..                          => fieldMask = (7)  0000 0111 for SPEED..
        fieldMask = fieldMask << position;                          // Move the fieldMask to corresponding position..   => fieldMask =      0011 1000 
        
        *value = ((*reg & fieldMask) >> position);                  // Extract a field                                  => value = (1010 1011) & (0011 100)>> 3 => 5 
        
        return REGISTER_OK;
    }
    
}

eRegisterResult Register_ClearField(uint8_t *reg, uint8_t position, uint8_t width) {
    
    if(reg == NULL) {
        return REGISTER_INVALID_PARAM;
    }
    
    if((position >= TOTAL_BITS) || (width > TOTAL_BITS) || (width == 0U) || (position + width > TOTAL_BITS)) {
        
        return REGISTER_INVALID_PARAM;                              // Reject invalid parameters without modifying the register. 
    } else {
        
        uint8_t fieldMask = ((1U << width) - 1U);                   // Generate field mask..
        fieldMask = fieldMask << position;                          // Move the mask to corresponding position..
        
        *reg = (*reg & (uint8_t)~(fieldMask));                      // Clear that particular masking fields only..
        
        return REGISTER_OK;
    }
}