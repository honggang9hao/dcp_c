
#pragma once

#include 	   <string>
#include 	   <stdint.h>
#include 	   <sys/ipc.h>
#include 	   <sys/signal.h>
#include	   <sys/msg.h>
#include 		<stdio.h>
#include 		<unistd.h>
#include 		<signal.h>
#include 		<pthread.h>	
#include 		<stdlib.h>
#include 		<inttypes.h>
#include 		<string.h>
#include 		<errno.h>

#include <termios.h> /* POSIX terminal control definitions */
#include <fcntl.h> /* File control definitions */
#include<iostream>

#include "../basic/basic_thread.h"
#include "../basic/basic_function.h"  
#include "../frame/sys_init.h"  

#ifndef ON
#define ON 1
#endif
#ifndef OFF
#define OFF 0
#endif

#ifndef IN
#define IN 1
#endif
#ifndef OUT
#define OUT 0
#endif

#ifndef HIGH
#define HIGH 1
#endif
#ifndef LOW
#define LOW 0
#endif

#define MAX_LED_NUM 5
enum{
	LED_OFF=0,
	LED_ON,
	LED_SLOW_FLASH,



	LED_RJ45=0,
	LED_4G=1,
	LED_FREQ_SCANER,
	LED_RECEIVER,
	LED_RUN,
};
typedef struct _ledstate{
	int state;
	int counter;
}s_led_state;

class io_ctrl:public thread  ,public basiclibfunc 
{
public:
		virtual void _run() ; //  
explicit	io_ctrl();
	       ~io_ctrl();

 public: 

private:
  


 public:
 
void init(); 
int gpio_export(int pin);
int gpio_unexport(int pin);
int gpio_direction(int pin, int dir);
int gpio_write(int pin, int value);

int gpio_read(int pin);

void led_on(int no);
void led_off(int no);
void led_on_all();
void led_off_all();

void g4_power_on();
void g4_power_off();

void usb_power_on();
void usb_power_off();

void gpio_DO1_output(int sta);
void gpio_DO2_output(int sta);
int gpio_DI1_read(void);
int gpio_DI2_read(void);

  void check_led_state();
  void set_led_state(int no,int state);

 
};


