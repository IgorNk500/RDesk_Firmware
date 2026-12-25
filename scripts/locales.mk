# Locales loader (see locales/README.md)
LOCALES_DIR    := locales
INCDIR         ?= include
LOCALES_TARGET := $(INCDIR)/locale.h
LOCALES_EMPTY  := empty.h

# Includes
#include scripts/locales.mk

# Locale select template
setlocale_empty:
	@echo $@: cannot set template locale!
	@exit 1

setlocale_%:
ifeq ($(OS),Windows_NT)
	$(D)copy /V /Y "$(CURDIR)/$(LOCALES_DIR)\$*.h" "$(CURDIR)/$(LOCALES_TARGET)" > nul
else
	$(D)cp $(CURDIR)/$(LOCALES_DIR)/$*.h $(CURDIR)/$(LOCALES_TARGET)
endif
	$(call log_cp,$(LOCALES_DIR)/$*.h,$(LOCALES_TARGET))
	@echo $@: Changed to $* locale

# Default locale: en_US
setlocale: setlocale_en_US

# Locale generation
genlocale_en_US:
	@echo $@: you cannot overwrite default locale!
	@exit 1

genlocale_%:
ifeq ($(OS),Windows_NT)
	$(D)copy /V /-Y "$(LOCALES_DIR)\$(LOCALES_EMPTY)" "$(LOCALES_DIR)/$*.h"
else
	$(D)cp $(LOCALES_DIR)/$(LOCALES_EMPTY).h $(LOCALES_DIR)/$*.h
endif
	$(call log_cp,$(LOCALES_DIR)/$(LOCALES_EMPTY).h,$(LOCALES_DIR)/$*.h)
	@echo $@: locale generated
	@echo $@: see in $(LOCALES_DIR)/$*.h
ifeq ($(OS),Windows_NT)
	@echo.
else
	@echo ""
endif
	@echo == TIP ==============================================================
	@echo ! See Contributing_Guides/translation.md for translation setup guide
	@echo =====================================================================

# Non-file targets declaration
.PHONY += setlocale genlocales

# Non-file targets declaration for templates
ifneq ($(filter setlocale_%,$(MAKECMDGOALS)),)
.PHONY += $(filter setlocale_%,$(MAKECMDGOALS))
endif

ifneq ($(filter genlocale_%,$(MAKECMDGOALS)),)
.PHONY += $(filter genlocale_%,$(MAKECMDGOALS))
endif
