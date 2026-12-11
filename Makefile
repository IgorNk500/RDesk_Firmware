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

# Build all environments
build: set_version
	$(D)$(PIO) run
	@echo " PIO    $(PROJECT)"

	@echo ""
	@echo "$@: all environments built"


# Build only one environment
env_%: set_version
	$(D)$(PIO) run -e $*
	@echo " PIO    $*"


# Clear cache and KConfig current configuration
ifeq ($(OS),Windows_NT)

## Powershell
clean:
	$(D)rm -Force -Confirm .config
	$(D)rm -Force -Confirm $(INCDIR)/config.h
	$(D)rm -Force -Confirm out/
	$(D)rm -Force -Confirm .cache/

else

## Sh/Bash/ZSH
clean:
	$(D)rm -f .config
	$(D)rm -f $(INCDIR)/config.h
	$(D)rm -rf out/
	$(D)rm -rf .cache/ 

endif

## Alias
mrproper: clear


# Clear cache, KConfig current configuration, venv, VSCode cache and PlatformIO dir
ifeq ($(OS),Windows_NT)

## Powershell
cleanup: clean
	$(D)rm -Force -Confirm .venv/
	$(D)rm -Force .pio/
	$(D)rm -Force -Confirm .vscode\c_cpp_properties.json
	$(D)rm -Force -Confirm .vscode\launch.json

else

## Sh/Bash/ZSH
cleanup: clean
	$(D)rm -rf .venv/
	$(D)rm -rf .pio/
	$(D)rm -f .vscode\c_cpp_properties.json
	$(D)rm -f .vscode\launch.json

endif

######################
# Non-file targets
.PHONY += all make build env_% clean mrproper cleanup