# sim, see ../target.mk
LIB := libsimapplet.so
PKG := duicontrolpanel-simapplet_0.58.0-2+0m8_armhf
UNITS_START := 0xddd4
UNITS_END := 0x232a8
MOC_START := 0x21bdc
SHARED := ../common-cellular
RPATH := /usr/lib
EXTRA := dcpsim
XDEFS := '-DM_LIBRARY_NAME="libsimapplet"'
AFTER_simlogic := dcpsim
