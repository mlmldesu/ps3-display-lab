PS3DEV ?= /usr/local/ps3dev
PSL1GHT ?= $(PS3DEV)
export PS3DEV PSL1GHT
TITLE := Hello world!
APPID := HWLD00004
.DEFAULT_GOAL := all
include $(PSL1GHT)/ppu_rules

.PHONY: all clean
all: hello.pkg

hello.elf: main.c Makefile
	$(CC) $(MACHDEP) -O2 -Wall -Wextra $(LIBPSL1GHT_INC) main.c -o $@ \
		$(LIBPSL1GHT_LIB) -lrsx -lgcm_sys -lsysutil -lio -lrt -llv2

clean:
	rm -rf build hello.elf hello.self hello.fake.self hello.pkg hello.gnpdrm.pkg
