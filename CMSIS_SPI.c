#include "F0XX CMSIS/CMSIS_SPI.h"




//void CMSIS_SPI_Init_MasterTxOnly(void){
//	WRITE_REG(SPI1->CR1,0x0000);
//	//2 line unidirectional mode enable
//	SET_BIT(SPI1->CR1,SPI_CR1_BIDIOE);	//transmit only master, output enabled
//	SET_BIT(SPI1->CR1,SPI_CR1_SSM);
//	SET_BIT(SPI1->CR1,SPI_CR1_SSI);
//	//CRC - off
//	//MSB first
//	//boudrate fpclk/2
//	SET_BIT(SPI1->CR1,SPI_CR1_MSTR);	//master mode
//	//CPOL - low
//	//CPHA - 1 edge
//	SET_BIT(SPI1->CR2,0x00000700U);	//data size if 8 bit
//	SET_BIT(SPI1->CR2,SPI_CR2_NSSP); //NSS pulse mode
//	//motorola mode
//	//software CS
//	CMSIS_SPI_ENABLE();
//}

//////////////////////////////////////////////////////////////////////////////////
bool CMSIS_SPI_MasterTransmit(uint8_t *data_ptr,uint8_t size){
	volatile uint32_t spi_timeout_cnt=0;
	
	while(READ_BIT(SPI1->SR,SPI_SR_BSY)){ //wait if bus is busy
			if(spi_timeout_cnt++>=CMSIS_SPI_COUNTER_TIMEOUT){	//timeout handler
				return 0;
			}
		};

	for(volatile uint16_t i=0;i<size;i++){
		while(!READ_BIT(SPI1->SR,SPI_SR_TXE)){ //wait untill empty data register
			if(spi_timeout_cnt++>=CMSIS_SPI_COUNTER_TIMEOUT){	//timeout handler
				return 0;
			}
		};
		*((__IO uint8_t *)&SPI1->DR)=*(data_ptr+i);
	}

	//CLEAR_BIT(SPI1->SR,SPI_SR_OVR);
	return 1;
}
//////////////////////////////////////////////////////////////////////////////////