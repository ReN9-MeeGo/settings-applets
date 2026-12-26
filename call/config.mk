# call, see ../target.mk
LIB := libcallapplet.so
PKG := duicontrolpanel-callapplet_0.58.0-2+0m8_armhf
UNITS_START := 0x186c8
UNITS_END := 0x5681c
MOC_START := 0x519f8
SHARED := ../common-cellular
RPATH := /usr/lib
XINC := -I$(CURDIR)/../datacounterdialog/src
XDEFS := '-DM_LIBRARY_NAME="libcallapplet"'
EXTRA := dcpcall
EXTRA_BEFORE_clirhandler := dcpcall
