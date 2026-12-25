# Monster Archive - Nintendo DS homebrew
TARGET := MonsterArchive
BUILD := build
SOURCES := source
INCLUDES := include
DATA :=
GRAPHICS :=

ARCH := -mthumb -mthumb-interwork
CFLAGS := -g -Wall -O2 -ffast-math -I$(CURDIR)/$(INCLUDES) -DARM9
CXXFLAGS := $(CFLAGS) -fno-rtti -fno-exceptions
ASFLAGS := -g $(ARCH)
LDFLAGS := -specs=ds_arm9.specs -g $(ARCH) -Wl,-Map,$(notdir $*.map)

LIBS := -lnds9
LIBDIRS :=

include $(DEVKITPRO)/libnds/default_rules
