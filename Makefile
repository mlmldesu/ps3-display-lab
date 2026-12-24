PS3DEV ?= /usr/local/ps3dev
PSL1GHT ?= $(PS3DEV)
export PS3DEV PSL1GHT
TITLE := PS3 Display Lab
APPID := HWLD00004
.DEFAULT_GOAL := all
include $(PSL1GHT)/ppu_rules

.PHONY: all pkg prepare-package clean
all: pkg
pkg: ps3-display-lab.pkg
	@test -s ps3-display-lab.gnpdrm.pkg

# PSL1GHT creates the distribution package as a side effect of the .pkg rule.
# Refresh the stripped ELF and staging directory on every packaging run.
.PHONY: force-self
ps3-display-lab.self: force-self
ps3-display-lab.pkg: prepare-package
prepare-package:
	mkdir -p "$(BUILDDIR)"
	CDPATH= cd -- "$(BUILDDIR)" && rm -rf ./pkg
	rm -f ps3-display-lab.pkg ps3-display-lab.gnpdrm.pkg

ps3-display-lab.elf: main.c Makefile
	$(CC) $(MACHDEP) -O2 -Wall -Wextra $(LIBPSL1GHT_INC) main.c -o $@ \
		$(LIBPSL1GHT_LIB) -lrsx -lgcm_sys -lsysutil -lio -lrt -llv2

clean:
	rm -rf build ps3-display-lab.elf ps3-display-lab.self ps3-display-lab.fake.self \
		ps3-display-lab.pkg ps3-display-lab.gnpdrm.pkg
