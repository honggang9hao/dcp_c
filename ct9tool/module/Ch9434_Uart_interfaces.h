#ifndef __CH9434_UART_INTERFACES_H__
#define __CH9434_UART_INTERFACES_H__
#include <linux/kernel.h>
#include <linux/errno.h>

/* 中断IO描述结构体 */
struct irq_spidesc_pin
{
    int gpio;      /* gpio */
    int irqnum;    /* 中断号 */
    char name[10]; /* 名字 */
};

class Ch9434_Uart_interfaces
{
private:
    irq_spidesc_pin Spi_IRQ;

public:
    int Spi_io_init(void);
};

#endif