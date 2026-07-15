#include "CMSIS_I2C.h"

/**
 *@brief I2C master transmission less or equal 255 bytes
 *@param addrWR-->address of slave << 1
 *@param[in] data_ptr-->pointer to array,value
 *@param data_size-->quantity of bytes to be sent
 *@retval table  below:
 * 0 - secces
 * 1 - empty data ptr
 * 2 - busy bus
 * 3 - start sequence error
 * 4 - error:data tx, NACK, address
 * 5 - no stop condition
 */
uint8_t CMSIS_I2C_MasterTx(uint8_t addr, uint8_t *data_ptr, uint8_t data_size) {
    if (data_ptr == 0)
        return 1;

    if (READ_BIT(I2C1->ISR, I2C_ISR_BUSY)) // if line is busy
        return 2;                          // BUSY error

    volatile uint32_t i2c_timeout_counter = 0; // emegrency exit counter

    // MASTER INIT/////////////////////////////////// p 548
    WRITE_REG(I2C1->CR2, 0x00000000); // clear CR2 register

    I2C1->TXDR = *(data_ptr); // in HAL they use preloading, me too.

    // MASTER INIT + START + ADDRESS/////////////////////////////////// p 550
    // if you try to change reg one bit by one, you will spend time bad way !!!
    SET_BIT(I2C1->CR2,
            data_size << 16 | I2C_CR2_AUTOEND | addr | I2C_CR2_START);

    while (READ_BIT(I2C1->CR1, I2C_CR2_START)) { // cleared by hardware after
                                                 // start+address has been sent
        if (i2c_timeout_counter++ >=
            I2C_TIMEOUT_CNT_BREAK) { // increase timeout counter untill
                                     // threshold, then em exit
            SET_BIT(I2C1->ICR, I2C_ICR_ADDRCF); // clear manually start flag
            SET_BIT(I2C1->CR1, I2C_CR2_STOP); // emergency stop I2C transmission

            return 3; // start error
        }
    };
    i2c_timeout_counter = 0;

    // DATA///////////////////////////////////
    for (volatile uint16_t i = 1; i < data_size; i++) {
        while ((READ_BIT(I2C1->ISR, I2C_ISR_TXIS) == 0)) {
            if (i2c_timeout_counter++ >=
                I2C_TIMEOUT_CNT_BREAK) { // increase timeout counter untill
                                         // threshold, then em exit
                SET_BIT(I2C1->CR1,
                        I2C_CR2_STOP); // emergency stop I2C transmission
                return 4; // data transfer error, NACK, wrong address
            }
        };
        I2C1->TXDR = *(data_ptr + i);
        i2c_timeout_counter = 0; // clear timeout counter
    }

    // STOP///////////////////////////////////
    while (!READ_BIT(I2C1->ISR, I2C_ISR_STOPF)) {
        if (i2c_timeout_counter++ >=
            I2C_TIMEOUT_CNT_BREAK) {          // increase timeout counter untill
                                              // threshold, then em exit
            SET_BIT(I2C1->CR1, I2C_CR2_STOP); // emergency stop I2C transmission
            return 5;                         // no stop condition
        }
    };
    SET_BIT(I2C1->ICR, I2C_ICR_STOPCF); // clear stop flag STOPF

    return 0; // success
}
////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

/**
 * @brief I2C byte array reception blocking function
 * @param[out] data_ptr-->pointer for data array
 * @param size-->quantity of bytes
 * @retval table  below:
 * 0 - secces
 * 1 - empty data ptr
 * 2 - busy bus
 * 3 - data reception error, NACK, wrong address
 * 4 - no stop condition
 */
uint8_t CMSIS_I2C_MasterRx(uint8_t addr, uint8_t *data_ptr, uint8_t data_size) {
    if (data_ptr == 0)
        return 1;

    if (READ_BIT(I2C1->ISR, I2C_ISR_BUSY))
        return 2; // BUSY error

    volatile uint32_t i2c_timeout_counter = 0; // emegrency exit counter

    // MASTER INIT/////////////////////////////////// p 548
    WRITE_REG(I2C1->CR2, 0x00000000); // clear CR2 register

    // MASTER INIT + START + ADDRESS/////////////////////////////////// p 554
    // if you try to change reg one bit by one, you will spend time bad way !!!
    SET_BIT(I2C1->CR2, data_size << 16 | I2C_CR2_AUTOEND | addr |
                           I2C_CR2_RD_WRN | I2C_CR2_START);

    // DATA RECEPTION///////////////////////////////////////////////////
    for (volatile uint16_t i = 0; i < data_size; i++) {
        while (!READ_BIT(I2C1->ISR, I2C_ISR_RXNE)) {
            if (i2c_timeout_counter++ >=
                I2C_TIMEOUT_CNT_BREAK) { // increase timeout counter untill
                                         // threshold, then em exit
                SET_BIT(I2C1->CR1,
                        I2C_CR2_STOP); // emergency stop I2C transmission
                return 3; // data reception error, NACK, wrong address
            }
        };
        *(data_ptr + i) = I2C1->RXDR;
        i2c_timeout_counter = 0;
    }
    // STOP///////////////////////////////////
    while (!READ_BIT(I2C1->ISR, I2C_ISR_STOPF)) {
        if (i2c_timeout_counter++ >=
            I2C_TIMEOUT_CNT_BREAK) {          // increase timeout counter untill
                                              // threshold, then em exit
            SET_BIT(I2C1->CR1, I2C_CR2_STOP); // emergency stop I2C transmission
            return 4;
        }
    };
    SET_BIT(I2C1->ICR, I2C_ICR_STOPCF); // clear stop flag STOPF

    return 0; // data reception successful
}

//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
/////@brief I2C bus scanning fucntion \n
/////Only 1 slave address might be found
/////@return slave address, if it was found
// uint8_t CMSIS_I2C_Scan(void) {
//	for (uint8_t addr=1;addr<=127;addr++) {	//in STM32F103C8T6 something is
// connected to 0 address, maybe it's the general call
//		if(CMSIS_I2C_MasterAddrPoll(addr)) {
//			CLEAR_BIT(cmsis_i2c_error_mask,0x04); //clear wrong address error in
// global var 			return addr;
//		}
//	}
//	return 0;
// }
