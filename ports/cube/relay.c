#include "main.h"
#include "relay.h"
#include <string.h>
// Configure PB1 and PB10 as active-high outputs, initially low, in CubeMX.
size_t relay_receive(const char *serial,const void *message,size_t length,char *report,size_t capacity){
 AirNginCommand cmd;
 if(!report || capacity<64 || !AirNgin_command(serial,message,length,&cmd))return 0;
 unsigned pin=!strcmp(cmd.key,"ch1")?GPIO_PIN_1:!strcmp(cmd.key,"ch2")?GPIO_PIN_10:0;
 if(!pin || (strcmp(cmd.value,"on") && strcmp(cmd.value,"off")))return 0;
 HAL_GPIO_WritePin(GPIOB,pin,!strcmp(cmd.value,"on")?GPIO_PIN_SET:GPIO_PIN_RESET);
 return AirNgin_report(cmd.key,HAL_GPIO_ReadPin(GPIOB,pin)==GPIO_PIN_SET?"on":"off",report,capacity);
}
