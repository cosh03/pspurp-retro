TARGET = EBOOT
OBJS = main.o rpgp_launch.o
CFLAGS = -Os -G0 -Wall
ASFLAGS = $(CFLAGS)
LIBS = -lpspctrl
EXTRA_TARGETS = EBOOT.PBP
PSP_EBOOT_TITLE = RPG Pocket Retro
PSP_FW_VERSION = 500
PSPSDK := $(shell psp-config --pspsdk-path)
include $(PSPSDK)/lib/build.mak
