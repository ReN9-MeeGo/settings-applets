#
# Goals for one target (through the top Makefile, or in <target>/ with -f ../target.mk):
#   all        compile every unit that has a source into build/base/
#   target     split the original into build/target/<unit>.o
#   rescan     the same after a change of data/*.json by hand
#   quick      per-function report; V=-v lists every function that differs, U==<unit> only one unit
#   report     the same with objdiff
#   lib        link build/<library>; checklib compares it with the original
#   check      all checks of tools/status.py
include config.mk

MADDE    ?= $(HOME)/QtSDK/Madde
TC       ?= $(MADDE)/toolchains/arm-2009q3-67-arm-none-linux-gnueabi-x86_64-unknown-linux-gnu/arm-2009q3-67/bin/arm-none-linux-gnueabi-
SYSROOT  ?= $(MADDE)/sysroots/harmattan_sysroot_10.2011.34-1_slim
QTTOOLS  ?= $(MADDE)/tools/qt-tools_linux_2011-10-07_x86-64_qt4.7.4_mt0.22.12/bin
MOC      ?= $(QTTOOLS)/moc
MMOC     ?= $(QTTOOLS)/mmoc.pl
MGEN     ?= $(QTTOOLS)/mgen
OBJDIFF  ?= $(HOME)/MeeGo/libnokiaswipeextension/objdiff/target/release/objdiff-cli
TELHDRS  ?= $(HOME)/MeeGo/telephony-headers/include
SETTINGS ?= $(HOME)/MeeGo/settings-targets
LIBDIRS  ?= $(HOME)/MeeGo/pr13-baselibs/usr/lib $(HOME)/MeeGo/pr13-baselibs/lib $(wildcard $(SETTINGS)/pkg/lib*/usr/lib) \
            $(wildcard $(HOME)/MeeGo/telephony-targets/*/usr/lib) $(HOME)/MeeGo/arm-qemu-rm680-chroot/usr/lib \
            $(HOME)/MeeGo/arm-qemu-rm680-chroot/lib
TOOLS    := ../tools
ORIG     := target/$(LIB)
COMMA    := ,

.DEFAULT_GOAL := all

CXX      := $(TC)g++
DEFINES  := -D_REENTRANT -DQT_NO_DEBUG $(or $(QTDEFS),-DQT_GUI_LIB -DQT_CORE_LIB) -DQT_SHARED $(XDEFS)
OPT      ?= -O2
CXXFLAGS := --sysroot=$(SYSROOT) -pipe $(OPT) -g -fno-omit-frame-pointer -fPIC $(XFLAGS) -Wno-psabi -Wall -W $(DEFINES)
Q        := $(SYSROOT)/usr/include/qt4
I        := $(SYSROOT)/usr/include
DIRS     := src include $(SHARED)
DCPINC   ?= $(SETTINGS)/src/duicontrolpanel_0.14.7.1+0m7/duicontrolpanel-0.14.7.1+0m7/lib/src/include
INCLUDES := $(foreach d,$(DIRS),-I$(CURDIR)/$(d)) $(SDKHDRS:%=-I%) -I$(CURDIR)/build/moc $(XINC) -I$(CURDIR)/../include/compat \
            -I$(Q) $(foreach m,QtCore QtGui QtDBus QtXml QtNetwork QtDeclarative QtSql QtSystemInfo QtMobility QtContacts,-I$(Q)/$(m)) \
            -I$(DCPINC) -I$(I)/meegotouch -I$(I)/qmsystem2 -I$(I)/cellular-qt -I$(TELHDRS) -I$(I)/telepathy-1.0 -I$(I)

# unit -> source: <dir>/<unit>.cpp; gen_<x>data comes from mgen on <x>.h
UNITS    := $(shell python3 $(TOOLS)/unitlist.py)
# SDKHDRS: a directory of the sysroot whose headers go through moc too; they are not copied into git
find1     = $(firstword $(wildcard $(foreach d,$(DIRS) $(SDKHDRS),$(d)/$(1))))
SRCS     := $(filter-out moc_% gen_%,$(UNITS)) $(EXTRA)
HAVE     := $(foreach u,$(SRCS),$(if $(call find1,$(u).cpp),$(u)))
MOCS     := $(foreach u,$(patsubst moc_%,%,$(filter moc_%,$(UNITS))),$(if $(call find1,$(u).h),$(u)))
GENS     := $(foreach u,$(patsubst gen_%data,%,$(filter gen_%,$(UNITS))),$(if $(call find1,$(u).h),$(u)))
HDRS     := $(foreach d,$(DIRS) ../include/compat $(patsubst -I%,%,$(filter -I$(CURDIR)/../%,$(XINC))),$(wildcard $(d)/*.h))
BASE     := $(HAVE:%=build/base/%.o) $(GENS:%=build/base/gen_%data.o) $(MOCS:%=build/base/moc_%.o)

all: $(BASE)

# "// objdiff-rename: OLD NEW" lines in a source rename gcc-local symbols afterwards.
define SRC_RULE
build/base/$(1).o: $(2) $$(HDRS) ../target.mk config.mk
	@mkdir -p build/base
	@echo CXX $(1)
	@cd $(dir $(2)) && $$(CXX) -c $$(CXXFLAGS) $$(INCLUDES) -o $$(CURDIR)/$$@ $(notdir $(2))
	@python3 $$(TOOLS)/rename.py $$(TC)objcopy $$@ $(2)
endef
$(foreach u,$(HAVE),$(eval $(call SRC_RULE,$(u),$(call find1,$(u).cpp))))

# a source that ends with #include "<unit>.moc" has classes with Q_OBJECT of its own
INMOC    := $(foreach u,$(HAVE),$(if $(shell grep -l '^.include "$(u).moc"' $(call find1,$(u).cpp)),$(u)))
define INMOC_RULE
build/moc/$(1).moc: $(2) $$(TOOLS)/mocorder.py ../target.mk config.mk
	@mkdir -p build/moc
	@cd $(dir $(2)) && $$(MOC) $$(DEFINES) $$(INCLUDES) $(notdir $(2)) -o $$(CURDIR)/$$@
	@python3 $$(TOOLS)/mocorder.py $$@
build/base/$(1).o: build/moc/$(1).moc
endef
$(foreach u,$(INMOC),$(eval $(call INMOC_RULE,$(u),$(call find1,$(u).cpp))))

define MOC_RULE
build/moc/moc_$(1).cpp: $(2) $$(TOOLS)/mocorder.py ../target.mk config.mk
	@mkdir -p build/moc
	@cd $(dir $(2)) && $(if $(filter %style %model,$(1)),$$(MMOC),$$(MOC)) $$(DEFINES) $$(INCLUDES) $(notdir $(2)) -o $$(CURDIR)/$$@
	@python3 $$(TOOLS)/mocorder.py $$@
endef
$(foreach u,$(MOCS),$(eval $(call MOC_RULE,$(u),$(call find1,$(u).h))))

define GEN_RULE
build/moc/gen_$(1)data.cpp: $(2)
	@mkdir -p build/moc
	@cd $(dir $(2)) && $$(MGEN) $(if $(filter %style,$(1)),--style,--model) $(notdir $(2)) $$(CURDIR)/build/moc/
endef
$(foreach u,$(GENS),$(eval $(call GEN_RULE,$(u),$(call find1,$(u).h))))

$(MOCS:%=build/base/moc_%.o) $(GENS:%=build/base/gen_%data.o): build/base/%.o: build/moc/%.cpp $(HDRS)
	@mkdir -p build/base
	@echo CXX $*
	@$(CXX) -c $(CXXFLAGS) $(INCLUDES) -o $@ $<

target:
	@mkdir -p build
	@python3 $(TOOLS)/gen_target.py $(ORIG) data/units.json build/target > build/target.log
	@grep -h "unknown.: [1-9]\|text pointer" build/target.log || true

rescan:
	@mkdir -p build
	@python3 $(TOOLS)/funcscan.py $(ORIG) > build/funcscan.log
	@python3 $(TOOLS)/mkunits.py > build/mkunits.log
	@$(MAKE) --no-print-directory -s -f ../target.mk target

quick: all
	@python3 $(TOOLS)/quickreport.py $(V) $(U)

report: all
	@python3 $(TOOLS)/objdiff_json.py
	$(OBJDIFF) report generate -p . -o build/report.json
	@python3 $(TOOLS)/report.py build/report.json $(V)

# Link order = .text order of the original; EXTRA units have no code there. They come last,
# behind the unit U with `AFTER_U := unit` in config.mk, or first with `FIRST := unit`
# (see the order of their strings).
PLACED   := $(FIRST) $(foreach u,$(UNITS),$(AFTER_$(u)))
LIBOBJS  := $(FIRST:%=build/base/%.o) $(foreach u,$(UNITS),$(filter build/base/$(u).o,$(BASE)) $(AFTER_$(u):%=build/base/%.o)) \
  $(patsubst %,build/base/%.o,$(filter-out $(PLACED),$(EXTRA)))
lib: build/$(LIB)
build/$(LIB): $(BASE) $(TOOLS)/linklibs.py config.mk
	@echo link $@
	@$(CXX) --sysroot=$(SYSROOT) -shared $(if $(SONAME),-Wl$(COMMA)-soname$(COMMA)$(SONAME)) $(if $(RPATH),-Wl$(COMMA)-rpath$(COMMA)$(RPATH)) \
	  -Wl,--allow-shlib-undefined $(LDFLAGS) -o $@ $(LIBOBJS) \
	  $$(python3 $(TOOLS)/linklibs.py $(ORIG) $(LIBDIRS)) -L$(SYSROOT)/usr/lib $(foreach d,$(LIBDIRS),-Wl,-rpath-link,$(d))

checklib: build/$(LIB)
	@python3 $(TOOLS)/cmplib.py $(ORIG) $< $(LIBDIRS) $(SYSROOT)/usr/lib $(SYSROOT)/lib
	@python3 $(TOOLS)/strdiff.py $(ORIG) $<

check: all
	@python3 $(TOOLS)/status.py -v .

printcmd:
	@true $(info $(CXX) -c $(CXXFLAGS) $(INCLUDES))$(info MOC $(MOC) $(DEFINES) $(INCLUDES))

.PHONY: all target rescan quick report lib checklib check printcmd
.PRECIOUS: build/moc/%.cpp
