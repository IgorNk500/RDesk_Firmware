# Scripts includes

# Path to current Makefile dir
SCRIPTS := $(dir $(lastword $(MAKEFILE_LIST)))

# Simple version changer for platformio.ini file
include $(SCRIPTS)/set_version/Makefile

# KConfig for Python (KConfigLib) targets for Makefile
include $(SCRIPTS)/kconfig/Makefile

# logutils.mk
include $(SCRIPTS)/logutils.mk

# logutils.mk addon
include $(SCRIPTS)/logutils_plus.mk

# Locales loader
include $(SCRIPTS)/locales.mk
