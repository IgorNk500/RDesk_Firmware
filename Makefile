# Reticulum Bridge Makefile
# Use for fast setup, build and version change

ifndef DEBUG
D := @
else
D :=
endif

######################
# Project information
PROJECT        ?= Reticulum Bridge # Project name
VERSION        ?= 0.1              # Version for version changer. Change this version, not in platformio.ini
PLATFORMIO_INI ?= platformio.ini   # Path to PlatformIO configuration file
PLATFORMIO_INI_ENCODING ?= utf-8   # PlatformIO configuration file encoding (for set_version)
ROOT           ?= .                # Project dir

ifndef PIO

######################
# PlatformIO setup

ifdef USE_PYTHON
# Access PIO via Python module
PYTHON ?= python
PIO := $(PYTHON) -m platformio
else
PIO := pio
endif # USE_PYTHON

endif # PIO

######################
# Includes
# Base include
include scripts/Makefile

######################
# Targets
all: build
make: build

# Prepare required files
#ifeq ($(wildcard $(GENCONFIG_HEADER)),)
#_prepare := genconfig
#endif

ifeq ($(wildcard $(LOCALES_TARGET)),)
#_prepare += setlocale
_prepare_setlocale := setlocale
endif

prepare: genconfig $(_prepare_setlocale)


# Build all environments
build: set_version prepare
	$(D)$(PIO) run
	$(call log_pio,$(PROJECT))

	@echo ""
	@echo "$@: all environments built"


# Build only one environment
env_%: set_version prepare
	$(D)$(PIO) run -e $*
	$(call log_pio,$*)


# Clear cache and KConfig current configuration
ifeq ($(OS),Windows_NT)

clean:
ifneq ($(wildcard .config),)
	$(D)del /F /Q .config
	$(call log_rm,.config)
endif

ifneq ($(wildcard .config.old),)
	$(D)del /F /Q .config.old
	$(call log_rm,.config.old)
endif

ifneq ($(wildcard $(INCDIR)/config.h),)
	$(D)del /F /Q $(INCDIR)\config.h
	$(call log_rm,$(INCDIR)/config.h)
endif

ifneq ($(wildcard $(INCDIR)/locale.h),)
	$(D)del /F /Q $(INCDIR)\locale.h
	$(call log_rm,$(INCDIR)/locale.h)
endif

ifneq ($(wildcard out),)
	$(D)del /F /Q out\\
	$(call log_clean,out/)
	$(call log_rmdir,out)
endif

ifneq ($(wildcard .cache),)
	$(D)del /F /Q .cache\\
	$(call log_clean,.cache/)
	$(call log_rmdir,.cache)
endif

else # ifeq ($(OS),Windows_NT)

## Sh/Bash/ZSH
clean:
ifneq ($(wildcard .config),)
	$(D)rm -f .config
	$(call log_rm,.config)
endif

ifneq ($(wildcard .config.old),)
	$(D)rm -f .config.old
	$(call log_rm,.config.old)
endif

ifneq ($(wildcard $(INCDIR)/config.h),)
	$(D)rm -f $(INCDIR)/config.h
	$(call log_rm,$(INCDIR)/config.h)
endif

ifneq ($(wildcard $(INCDIR)/locale.h),)
	$(D)rm -f $(INCDIR)/locale.h
	$(call log_rm,$(INCDIR)/locale.h)
endif

ifneq ($(wildcard out),)
	$(D)rm -rf out/
	$(call log_clean,out/)
	$(call log_rmdir,out)
endif

ifneq ($(wildcard .cache),)
	$(D)rm -rf .cache/
	$(call log_clean,.cache/)
	$(call log_rmdir,.cache)
endif

endif # ifeq ($(OS),Windows_NT)

## Alias
mrproper: clean


# Clear cache, KConfig current configuration, venv, VSCode cache and PlatformIO dir
ifeq ($(OS),Windows_NT)

cleanup: clean
ifneq ($(wildcard .venv),)
	$(D)del /F /Q .venv\\
	$(call log_clean,.venv/)
	$(call log_rmdir,.venv)
endif

ifneq ($(wildcard .pio),)
	$(D)del /F .pio\\
	$(call log_clean,.pio/)
	$(call log_rmdir,.pio)
endif

ifneq ($(wildcard .vscode/c_cpp_properties.json),)
	$(D)del /F /Q .vscode\c_cpp_properties.json
	$(call log_rm,.vscode/c_cpp_properties.json)
endif

ifneq ($(wildcard .vscode/launch.json),)
	$(D)del /F /Q include\config.h
	$(call log_rm,.vscode/launch.json)
endif

else # ifeq ($(OS),Windows_NT)

## Sh/Bash/ZSH
cleanup: clean
ifneq ($(wildcard .venv),)
	$(D)rm -rf .venv/
	$(call log_clean,.venv/)
	$(call log_rmdir,.venv)
endif

ifneq ($(wildcard .pio),)
	$(D)rm -rf .pio/
	$(call log_clean,.pio/)
	$(call log_rmdir,.pio)
endif

ifneq ($(wildcard .vscode\c_cpp_properties.json),)
	$(D)rm -f .vscode\c_cpp_properties.json
	$(call log_rm,.vscode\c_cpp_properties.json)
endif

ifneq ($(wildcard .vscode\launch.json),)
	$(D)rm -f .vscode\launch.json
	$(call log_rm,.vscode\launch.json)
endif

endif # ifeq ($(OS),Windows_NT)

######################
# Non-file targets
.PHONY += all make prepare build clean mrproper cleanup

# Non-file targets for templates
ifneq ($(filter env_%,$(MAKECMDGOALS)),)
.PHONY += $(filter env_%,$(MAKECMDGOALS))
endif
