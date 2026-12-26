# datetime, see ../target.mk
LIB := libdatetimeapplet.so
PKG := duicontrolpanel-datetimeapplet_0.10.8+0m7_armhf
UNITS_START := 0x145fc
UNITS_END := 0x2c018
MOC_START := 0x2aef8
XINC := -I$(CURDIR)/../datepicker2/src -I$(CURDIR)/../timepicker/src

# textid has only data
EXTRA := textid
FIRST := textid

XDEFS := '-DM_LIBRARY_NAME="libdatetimeapplet"'
XFLAGS := -fno-strict-overflow
