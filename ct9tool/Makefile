#include env.mk
TARGET=bin/ct9tool


LFLAG =-lpthread -lm -Wall -lstdc++ -std=c++11   #-I/home/nxp_arm/cdromData/04-Source/MYiR-iMX-Linux/include   libskfjw.so

CC = arm-openwrt-linux-uclibcgnueabi-gcc 



#source /opt/myir-imx-fb/4.1.15-2.0.1/environment-setup-cortexa7hf-neon-poky-linux-gnueabi  

BASIC_DIR=./basic
FRAME_DIR=./frame
MODULE_DIR=./module
CWIN_DIR=./CWin
ZGSM_DIR=./module/zgsm4

#all dir for delete *.o
ALL_DIR = $(BASIC_DIR)  $(FRAME_DIR) $(MODULE_DIR)$(CWIN_DIR)$(ZGSM_DIR)

OBJS =  $(patsubst %.c ,%.o ,$(shell ls $(FRAME_DIR)/*.cpp)) 
OBJS += $(patsubst %.c ,%.o,$(shell ls $(BASIC_DIR)/*.cpp))
#OBJS += $(BASIC_DIR)/basic_function.o $(BASIC_DIR)/basic_thread.o $(BASIC_DIR)/uart_lib.o  $(BASIC_DIR)/udp_lib.o
OBJS +=  $(patsubst %.c ,%.o ,$(shell ls $(MODULE_DIR)/*.cpp))  #$(MODULE_DIR)/commander.o
OBJS +=  $(patsubst %.c ,%.o ,$(shell ls $(CWIN_DIR)/*.cpp))  #$(CWIN_DIR)/commander.o
#OBJS +=  $(patsubst %.c ,%.o ,$(shell ls $(FRAME_DIR)/*.c)) $(ALL_LINKS)$(ALL_INCLUDES)
OBJS +=  $(patsubst %.c ,%.o ,$(shell ls $(MODULE_DIR)/*.c))
OBJS +=  $(patsubst %.c ,%.o ,$(shell ls $(ZGSM_DIR)/*.c))


.PHONY: all
all: $(TARGET) 
$(TARGET) : $(OBJS) 
	echo "start compile....\r\n"
	$(CXX)  -o $@ $^  $(LFLAG)  


%.o : %.c 
	$(CXX)  -c $< -o $@  
	echo $< $@

clean:
	$(RM)  $(TARGET) $(BASIC_DIR)/*.o $(FRAME_DIR)/*.o $(MODULE_DIR)/*.o $(CWIN_DIR)/*.o $(ZGSM_DIR)/*.o