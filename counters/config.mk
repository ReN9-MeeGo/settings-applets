# counters, see ../target.mk
LIB := libcountersapplet.so
PKG := duicontrolpanel-countersapplet_0.58.0-2+0m8_armhf
UNITS_START := 0x2704
UNITS_END := 0x3cec
MOC_START := 0x3984
SHARED := ../common-cellular
RPATH := /usr/lib
XINC := -I$(CURDIR)/../datacounterdialog/src
XDEFS := '-DM_LIBRARY_NAME="libcountersapplet"'
