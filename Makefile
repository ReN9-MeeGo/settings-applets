# Matching builds of the closed settings applets (Harmattan PR1.3), one directory per target.
#
#   make T=<target> [GOAL]    a goal of target.mk for one target, default: build its units
#   make all-targets          split and build everything
#   make check-all            the checks of every target (tools/status.py)
#   make originals            copy the original libraries into <target>/target/
TARGETS := $(patsubst %/config.mk,%,$(wildcard */config.mk))
PKGS    ?= $(HOME)/MeeGo/settings-targets/pkg $(HOME)/MeeGo/telephony-targets

ifdef T
GOALS := $(or $(MAKECMDGOALS),all)
.DEFAULT_GOAL := all
.PHONY: $(GOALS)
$(firstword $(GOALS)):
	+@$(MAKE) --no-print-directory -C $(T) -f ../target.mk $(GOALS)
$(wordlist 2,99,$(GOALS)): $(firstword $(GOALS)) ; @:
else
.DEFAULT_GOAL := help
help:
	@sed -n "s/^#//p" Makefile target.mk
	@echo " targets: $(TARGETS)"
all-targets:
	+@set -e; for t in $(TARGETS); do echo "== $$t"; $(MAKE) --no-print-directory -s -C $$t -f ../target.mk target all; done
check-all:
	@python3 tools/status.py $(TARGETS)
originals:
	@sh tools/originals.sh "$(PKGS)" $(TARGETS)
.PHONY: help all-targets check-all originals
endif
