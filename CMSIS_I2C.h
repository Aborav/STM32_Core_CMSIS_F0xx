#ifndef _CMSIS_I2C_H_
#define _CMSIS_I2C_H_

// Includes
///////////////////////////////////////////////////////
#include "main.h"

///////////////////////////////////////////////////////
#define CMSIS_I2C_Enable()                                                     \
    do {                                                                       \
        SET_BIT(I2C1->CR1, I2C_CR1_PE);                                        \
        WRITE_REG(I2C1->CR2, 0x00000000);                                      \
    } while (0)

#define I2C_TIMEOUT_CNT_BREAK 10000UL


// Functions prototypes
///////////////////////////////////////////////////////

uint8_t CMSIS_I2C_MasterTx(uint8_t addr,uint8_t *data_ptr,uint8_t data_size);
uint8_t CMSIS_I2C_MasterRx(uint8_t addr,uint8_t *data_ptr,uint8_t data_size);

#endif