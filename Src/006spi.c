/*
 * 006spi.c
 *
 *  Created on: Dec 15, 2025
 *      Author: shubh
 */


/*
 * 006spi_tx_texting.c
 *
 *  Created on: Dec 10, 2025
 *      Author: shubh
 */

/*
 * PB2 --> SPI2_MISO
 * PB3 --> SPI2_MOSI
 * PB10 --> SPI2_SCLK
 * PB9 --> SPI2_NSS
 * ALT function mode:5

 */



#include "stm32f446_spi_driver.h"
#include "stm32f446_gpio_driver.h"
#include "stm32f446xx.h"




#include <string.h>

void SPI2_GPIOInits(void)
{
	GPIO_Handle_t SPIPins;
	SPIPins.pGPIOx=GPIOB;
	SPIPins.GPIO_PinConfig.GPIO_PinMode = GPIO_MODE_ALTFN;
	SPIPins.GPIO_PinConfig.GPIO_PinAltFunMode = 5;
	SPIPins.GPIO_PinConfig.GPIO_PinOPType = GPIO_OP_TYPE_PP;
	SPIPins.GPIO_PinConfig.GPIO_PinPuPdControl=GPIO_NO_PUPD;
	SPIPins.GPIO_PinConfig.GPIO_PinSpeed = GPIO_SPEED_FAST;
	//sclk
	SPIPins.GPIO_PinConfig.GPIO_PinNumber = GPIO_PIN_NO_10;
	GPIO_Init(&SPIPins);
	//mosi
	SPIPins.GPIO_PinConfig.GPIO_PinNumber = GPIO_PIN_NO_3;
	GPIO_Init(&SPIPins);
	//miso
	SPIPins.GPIO_PinConfig.GPIO_PinNumber = GPIO_PIN_NO_2;
	GPIO_Init(&SPIPins);
	//nss
	SPIPins.GPIO_PinConfig.GPIO_PinNumber = GPIO_PIN_NO_9;
	GPIO_Init(&SPIPins);

}
// In ../Src/006spi.c
// ... (after including headers and defining structures)

// Declare the handle globally so other functions can access the configuration
SPI_Handle_t SPI2handle; // <--- FIX: This resolves the 'SPI2handle' undeclared error
                         // (If you want it restricted to this file, use 'static SPI_Handle_t SPI2handle;')


void SPI2_Inits(void)
{
	SPI2handle.pSPIx=SPI2;
	SPI2handle.SPIConfig.SPI_BusConfig=SPI_BUS_CONFIG_FD;
	SPI2handle.SPIConfig.SPI_DeviceMode=SPI_DEVICE_MODE_MASTER;
	SPI2handle.SPIConfig.SPI_SclkSpeed=SPI_SCLK_SPEED_DIV2;//GENRATRE SCLK OF 8HZ
	SPI2handle.SPIConfig.SPI_DFF = SPI_DFF_8BITS;
	SPI2handle.SPIConfig.SPI_CPOL=SPI_CPOL_HIGH;
	SPI2handle.SPIConfig.SPI_CPHA=SPI_CPHA_LOW;
	SPI2handle.SPIConfig.SPI_SSM=SPI_SSM_EN;
	SPI_Init(&SPI2handle);
	// Inside your SPI_Init function:

}
int main(void){

	char user_data[]="hello world";
	//this function is used t initialiszie the gpio pins to behan as spi2 pin
	SPI2_GPIOInits();
	//this function is used t initialiszie the SPI2 peripheral parameters
	SPI2_Inits();
	//this makes NSS signal internally high and avoid MODF error
	SPI_SSIConfig(SPI2,ENABLE);
	//enable the spi2 peripheral
	SPI_PeriClockControl(SPI2,ENABLE);
	//to send data

    SPI_SendData(SPI2,(uint8_t*)user_data,strlen(user_data));
    SPI_PeriClockControl(SPI2,DISABLE);
	while(1);
	return 0;
}
