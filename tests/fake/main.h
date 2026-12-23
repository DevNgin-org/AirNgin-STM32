#define GPIOB 1
#define GPIO_PIN_1 2
#define GPIO_PIN_10 1024
#define GPIO_PIN_SET 1
#define GPIO_PIN_RESET 0
extern unsigned pins;
#define HAL_GPIO_WritePin(p,b,v) ((v)?(pins|=(b)):(pins&=~(b)))
#define HAL_GPIO_ReadPin(p,b) (!!(pins&(b)))
