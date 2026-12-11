# Prepare virtual environment and install requirements

ifndef DEBUG
D ?= @
else
D ?=
endif

# Path to current Makefile dir
SCRIPT_KCONFIG := $(dir $(lastword $(MAKEFILE_LIST)))
SCRIPT_KCONFIG_REQUIREMENTS := $(SCRIPT_KCONFIG)/requirements.txt

PYTHON          ?= python
PYTHON_VENV     ?= $(CURDIR)/.venv
PYTHON_VENV_CFG := $(PYTHON_VENV)/pyvenv.cfg

# Aliases for Windows and Linux
ifeq ($(OS),Windows_NT)
    PYTHON_VENV_PYTHON := $(PYTHON_VENV)/Scripts/python.exe
    PYTHON_VENV_PIP    := $(PYTHON_VENV)/Scripts/pip.exe
else
    PYTHON_VENV_PYTHON := $(PYTHON_VENV)/bin/python
    PYTHON_VENV_PIP    := $(PYTHON_VENV)/bin/pip
endif

$(PYTHON_VENV_CFG):
	@echo $@: generating virtual environment...
	$(PYTHON) -m venv $(PYTHON_VENV)

# Alias
venv: $(PYTHON_VENV_CFG)

kconfig_install: venv $(SCRIPT_KCONFIG_REQUIREMENTS)
	@echo $@: upgrading pip...
	$(D)$(PYTHON_VENV_PYTHON) -m pip install -U pip

	@echo $@: installing requirements...
ifeq ($(OS),Windows_NT)
	$(D)$(PYTHON_VENV_PIP) install -U -r $(SCRIPT_KCONFIG_REQUIREMENTS) windows-curses
else
	$(D)$(PYTHON_VENV_PIP) install -U -r $(SCRIPT_KCONFIG_REQUIREMENTS)
endif

# Aliases
menuconfig_install: kconfig_install
guiconfig_install: kconfig_install
oldconfig_install: kconfig_install
config_install: kconfig_install

# Non-file targets declaration
.PHONY += venv kconfig_install menuconfig_install guiconfig_install oldconfig_install config_install