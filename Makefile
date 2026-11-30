TARGET = EBOOT
OBJS = main.o pspurp_launch.o
CFLAGS = -Os -G0 -Wall
ASFLAGS = $(CFLAGS)
LIBS = -lpspctrl
EXTRA_TARGETS = EBOOT.PBP
PSP_EBOOT_TITLE = PSPURP Retro
PSP_FW_VERSION = 500
PSPSDK := $(shell psp-config --pspsdk-path)
include $(PSPSDK)/lib/build.mak
