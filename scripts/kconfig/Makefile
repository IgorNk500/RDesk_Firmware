# KConfig for Python (KConfigLib) targets for Makefile

# Path to current Makefile dir
SCRIPT_KCONFIG := $(dir $(lastword $(MAKEFILE_LIST)))

ifndef DEBUG
D ?= @
else
D ?=
endif

######################
# Configuration
## Path to KConfig file from current working dir (CURDIR)
KCONFIG ?= Kconfig

# Add Python optimization flag (-OO) for memory saving
# Set to 1 for enable and any value for disable
# Default 1, because we use ONLY main function (menu, gui and etc.) without argparse help (-h) with __doc__ var.
#			__doc__ variable not used for main function. We can enable optimization
KCONFIG_OPTIM ?= 1

ifeq ($(KCONFIG_OPTIM),1)
_KCONFIG_OPTIM := -OO
else
_KCONFIG_OPTIM :=
endif

######################
# Includes
include $(SCRIPT_KCONFIG)/prepare.mk
include $(SCRIPT_KCONFIG)/genconfig.mk
include $(SCRIPT_KCONFIG)/defconfig.mk

include scripts/logutils.mk

######################
# Targets

## Main targets:
### Config in terminal
oldconfig: kconfig_install
	$(D)$(PYTHON_VENV_PYTHON) $(_KCONFIG_OPTIM) -m oldconfig $(KCONFIG)

#### Alias
config: oldconfig


### Config in ncurses menu
menuconfig: kconfig_install
	$(D)$(PYTHON_VENV_PYTHON) $(_KCONFIG_OPTIM) -m menuconfig $(KCONFIG)


### Config in GUI
guiconfig: kconfig_install
	$(D)$(PYTHON_VENV_PYTHON) $(_KCONFIG_OPTIM) -m guiconfig $(KCONFIG)


### Header generator
include $(SCRIPT_KCONFIG)/genconfig_prepare.mk
genconfig: kconfig_install _genconfig_prepare
	$(D)$(PYTHON_VENV_PYTHON) $(_KCONFIG_OPTIM) -m genconfig --header-path $(GENCONFIG_HEADER) $(KCONFIG)
	$(call logsolo_gen,$(INCDIR)/$(CONFIG_HEADER))


### Default configs loader template (via %)
defconfig_%: kconfig_install
	$(D)$(PYTHON_VENV_PYTHON) $(_KCONFIG_OPTIM) -m defconfig --kconfig $(KCONFIG) $(DEFCONFIGS_PATH)/$*

#### Alias
def_%: kconfig_install
	$(D)$(PYTHON_VENV_PYTHON) $(_KCONFIG_OPTIM) -m defconfig --kconfig $(KCONFIG) $(DEFCONFIGS_PATH)/$*

### Default (empty) config loader
defconfig: defconfig_defconfig

#### Alias
def: defconfig


### Default configs saver template (via %)
savedefconfig_%: kconfig_install
	$(D)$(PYTHON_VENV_PYTHON) $(_KCONFIG_OPTIM) -m savedefconfig --kconfig $(KCONFIG) --out $(DEFCONFIGS_PATH)/$*

#### Alias
savedef_%: kconfig_install
	$(D)$(PYTHON_VENV_PYTHON) $(_KCONFIG_OPTIM) -m savedefconfig --kconfig $(KCONFIG) --out $(DEFCONFIGS_PATH)/$*


### Default (empty) config saver
savedefconfig: savedefconfig_defconfig

#### Alias
savedef: savedefconfig

#####


## Usage targets (without optim - __doc__ used):
### Config in terminal
oldconfig_usage: kconfig_install
	$(PYTHON_VENV_PYTHON) -m oldconfig --help

#### Alias
config_usage: oldconfig_usage


### Config in ncurses menu
menuconfig_usage: kconfig_install
	$(PYTHON_VENV_PYTHON) -m menuconfig --help


### Config in GUI
guiconfig_usage: kconfig_install
	$(PYTHON_VENV_PYTHON) -m guiconfig --help


### Header generator
genconfig_usage: kconfig_install
	$(PYTHON_VENV_PYTHON) -m genconfig --help


### Default configs loader
defconfig_usage: kconfig_install
	$(PYTHON_VENV_PYTHON) -m defconfig --help

#### Alias
def_usage: defconfig_usage


### Default configs saver
savedefconfig_usage: kconfig_install
	$(PYTHON_VENV_PYTHON) -m savedefconfig --help

#### Alias
savedef_usage: savedefconfig_usage

### Aliases:
oldconfig_help: oldconfig_usage
config_help: config_usage
menuconfig_help: menuconfig_usage
guiconfig_help: guiconfig_usage
genconfig_help: genconfig_usage
defconfig_help: defconfig_usage
def_help: def_usage
savedefconfig_help: savedefconfig_usage
savedef_help: savedef_usage



######################
# Non-file targets
.PHONY += oldconfig config menuconfig guiconfig genconfig defconfig def savedefconfig savedef
.PHONY += oldconfig_usage config_usage menuconfig_usage guiconfig_usage genconfig_usage defconfig_usage def_usage savedefconfig_usage savedef_usage
.PHONY += oldconfig_help config_help menuconfig_help guiconfig_help genconfig_help defconfig_help def_help savedefconfig_help savedef_help

# Non-file targets for templates
ifneq ($(filter defconfig_%,$(MAKECMDGOALS)),)
.PHONY += $(filter defconfig_%,$(MAKECMDGOALS))
endif

ifneq ($(filter def_%,$(MAKECMDGOALS)),)
.PHONY += $(filter def_%,$(MAKECMDGOALS))
endif

ifneq ($(filter savedefconfig_%,$(MAKECMDGOALS)),)
.PHONY += $(filter savedefconfig_%,$(MAKECMDGOALS))
endif

ifneq ($(filter savedef_%,$(MAKECMDGOALS)),)
.PHONY += $(filter savedef_%,$(MAKECMDGOALS))
endif
