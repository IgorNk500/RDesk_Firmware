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
	$(call log_pio,$(PROJECT))

	@echo ""
	@echo "$@: all environments built"


# Build only one environment
env_%: set_version
	$(D)$(PIO) run -e $*
	$(call log_pio,$*)


# Clear cache and KConfig current configuration
ifeq ($(OS),Windows_NT)

## Powershell
clean:
	$(D)rm -Force -Confirm .config
	$(call log_rm,.config)

	$(D)rm -Force -Confirm $(INCDIR)/config.h
	$(call log_rm,$(INCDIR)/config.h)

	$(D)rm -Force -Confirm out/
	$(call log_clean,out/)
	$(call log_rmdir,out)

	$(D)rm -Force -Confirm .cache/
	$(call log_clean,.cache/)
	$(call log_rmdir,.cache)

else

## Sh/Bash/ZSH
clean:
	$(D)rm -f .config
	$(call log_rm,.config)

	$(D)rm -f $(INCDIR)/config.h
	$(call log_rm,$(INCDIR)/config.h)

	$(D)rm -rf out/
	$(call log_clean,out/)
	$(call log_rmdir,out)

	$(D)rm -rf .cache/ 
	$(call log_clean,.cache/)
	$(call log_rmdir,.cache)

endif

## Alias
mrproper: clear


# Clear cache, KConfig current configuration, venv, VSCode cache and PlatformIO dir
ifeq ($(OS),Windows_NT)

## Powershell
cleanup: clean
	$(D)rm -Force -Confirm .venv/
	$(call log_clean,.venv/)
	$(call log_rmdir,.venv)

	$(D)rm -Force .pio/
	$(call log_clean,.pio/)
	$(call log_rmdir,.pio)

	$(D)rm -Force -Confirm .vscode\c_cpp_properties.json
	$(call log_rm,.vscode\c_cpp_properties.json)

	$(D)rm -Force -Confirm .vscode\launch.json
	$(call log_rm,.vscode\launch.json)

else

## Sh/Bash/ZSH
cleanup: clean
	$(D)rm -rf .venv/
	$(call log_clean,.venv/)
	$(call log_rmdir,.venv)

	$(D)rm -rf .pio/
	$(call log_clean,.pio/)
	$(call log_rmdir,.pio)

	$(D)rm -f .vscode\c_cpp_properties.json
	$(call log_rm,.vscode\c_cpp_properties.json)

	$(D)rm -f .vscode\launch.json
	$(call log_rm,.vscode\launch.json)

endif

######################
# Non-file targets
.PHONY += all make build env_% clean mrproper cleanup