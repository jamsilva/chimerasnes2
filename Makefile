TARGET_NAME    := chimerasnes2
DEBUG          ?= 0
SANITIZE       ?= 0
GIT_VERSION    ?= "$(shell git rev-parse --short HEAD 2>/dev/null || echo unknown)"
STATIC_LINKING ?= 0
ROOT_DIR       ?= $(CURDIR)
BUILD_DIR      ?= $(ROOT_DIR)/build
INCLUDE_DIR    ?= $(ROOT_DIR)/include
LIBRETRO_DIR   ?= $(ROOT_DIR)/libretro
CORE_DIR       ?= $(ROOT_DIR)/snes

include $(BUILD_DIR)/Makefile.host

# Default platform
ifeq ($(platform),)
  ifeq ($(HOST_PLATFORM),windows)
    platform = win
  else ifeq ($(HOST_PLATFORM),darwin)
    platform = osx
  else
    platform = unix
  endif
endif

# Compatibility aliases
ifeq ($(platform),psl1ght)
  override platform := ps3
endif

# Platform definitions (each file sets platform-specific vars only)
PLATFORM_MAKEFILE := $(BUILD_DIR)/Makefile.$(platform)
# Avoid double-include when invoked as: make -f build/Makefile.<platform>
ifneq ($(PLATFORM_MAKEFILE_LOADED),)
  # platform file already loaded by standalone entrypoint
else ifneq ($(filter %/Makefile.$(platform),$(MAKEFILE_LIST)),)
  # platform file already loaded
else ifneq ($(filter Makefile.$(platform),$(notdir $(MAKEFILE_LIST))),)
  # platform file already loaded (relative path)
else ifneq (,$(wildcard $(PLATFORM_MAKEFILE)))
  include $(PLATFORM_MAKEFILE)
else
  # legacy aliases / fuzzy matches
  ifneq (,$(findstring ios,$(platform)))
    include $(BUILD_DIR)/Makefile.ios
  else ifneq (,$(filter $(platform),ps3 psl1ght))
    include $(BUILD_DIR)/Makefile.ps3
  else ifneq (,$(findstring CortexA73_G12B,$(platform)))
    include $(BUILD_DIR)/Makefile.CortexA73_G12B
  else ifneq (,$(findstring armv,$(platform)))
    include $(BUILD_DIR)/Makefile.armv
  else
    $(error Unsupported platform '$(platform)'. Expected a file: $(PLATFORM_MAKEFILE))
  endif
endif

# Normalize "split-style" platform defs (PLAT*/OBJEXT/SOEXT/LIBEXT) to the common engine vars.
# Split-style defs set OBJEXT/SOEXT/LIBEXT/PLAT*; legacy snippet defs set TARGET/fpic/SHARED/CFLAGS/LDFLAGS directly.
ifneq ($(OBJEXT),)
  ifeq ($(TARGET),)
    ifeq ($(STATIC_LINKING),1)
      TARGET := $(TARGET_NAME)_libretro$(LIBEXT)
    else
      TARGET := $(TARGET_NAME)_libretro$(SOEXT)
    endif
  endif

  DEFINES += $(PLATDEFS)
  CFLAGS  += $(PLATCFLAGS) $(DEFINES) $(INCLUDES)
  LDFLAGS += $(PLATLDFLAGS)

  ifeq ($(DEBUG),1)
    CFLAGS += -O0 -g
  else
    CFLAGS += -O3 -ffast-math -fno-unroll-loops -DNDEBUG
  endif

  ifneq ($(SANITIZE),)
  ifneq ($(SANITIZE),0)
    CFLAGS  += -fsanitize=address
    LDFLAGS += -lasan -fsanitize=address
  endif
  endif

  ifneq ($(LOG_PERFORMANCE),)
    CFLAGS += -DLOG_PERFORMANCE
  endif

  include $(ROOT_DIR)/Makefile.common
else
  # Legacy snippet-style platform defs (TARGET/fpic/SHARED/LDFLAGS/CFLAGS set by platform file)
  ifeq ($(STATIC_LINKING),1)
    fpic=
    SHARED=
  endif

  include $(ROOT_DIR)/Makefile.common

  OBJEXT  := .o
  DEFINES  = $(COREDEFINES)

  ifeq ($(STATIC_LINKING),1)
    DEFINES += -DSTATIC_LINKING
  endif

  WARNINGS_DEFINES = -Wall -Wextra

  ifeq ($(SANITIZE), 1)
    LIBS += -lasan -lubsan
    CODE_DEFINES = -O0 -g -fsanitize=address,undefined -fno-omit-frame-pointer -rdynamic
  else ifeq ($(CACHEGRIND), 1)
    CODE_DEFINES = -O3 -g
  else ifeq ($(DEBUG), 1)
    CODE_DEFINES = -O0 -g
  else ifeq ($(platform), ios)
    CODE_DEFINES = -O3 -DNDEBUG
  else ifneq (,$(findstring msvc,$(platform)))
    WARNINGS_DEFINES =
    CODE_DEFINES = -O2 -DNDEBUG
  else
    CODE_DEFINES = -O3 -ffast-math -fno-unroll-loops -DNDEBUG -fomit-frame-pointer -fstrict-aliasing -fno-stack-protector -fvisibility=protected -fno-ident -fno-unwind-tables -fno-asynchronous-unwind-tables -fdata-sections -ffunction-sections
    LDFLAGS += -Wl,-O1,--sort-common,--gc-sections,--as-needed,-s
  endif
endif

OBJECTS := $(SOURCES_C:.c=$(OBJEXT))
COMMON_DEFINES += $(CODE_DEFINES) $(WARNINGS_DEFINES) $(fpic) $(LTO)
LDFLAGS        += $(LTO)
CFLAGS         += $(DEFINES) $(COMMON_DEFINES) -DGIT_VERSION=\"$(GIT_VERSION)\"
OBJOUT          = -o
LINKOUT         = -o

ifneq (,$(findstring msvc,$(platform)))
  OBJOUT = -Fo
  LINKOUT = -out:

  ifeq ($(STATIC_LINKING),1)
    LD ?= lib.exe
    STATIC_LINKING = 0
  else
    LD = link.exe
  endif
else
  LD = $(CC)
endif

ifeq ($(platform), theos_ios)
  COMMON_FLAGS := -DIOS -DARM $(COMMON_DEFINES) $(INCFLAGS) -I$(THEOS_INCLUDE_PATH) -Wno-error
  $(LIBRARY_NAME)_CFLAGS += $(COMMON_FLAGS)
  ${LIBRARY_NAME}_FILES = $(SOURCES_C)
  include $(THEOS_MAKE_PATH)/library.mk
else
  ifeq ($(STATIC_LINKING), 1)
    LINK_RULE = $(AR) rcs $@ $(OBJECTS)
  else
    LINK_RULE = $(LD) $(LINKOUT)$@ $(SHARED) $(OBJECTS) $(LDFLAGS) $(LIBS)
  endif

  all: $(TARGET)

  $(TARGET): $(OBJECTS)
	$(LINK_RULE)

  %$(OBJEXT): %.c
	$(CC) -c $(OBJOUT)$@ $< $(INCFLAGS) $(CFLAGS)

  clean-objs:
	rm -f $(OBJECTS)

  clean: clean-objs
	rm -f $(TARGET)

  .PHONY: all clean clean-objs
endif
