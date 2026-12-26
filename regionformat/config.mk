# regionformat, see ../target.mk
LIB := libregionformat.so
PKG := duicontrolpanel-regionformatapplet_0.5.3+0m7_armhf
UNITS_START := 0x1116c
UNITS_END := 0x1f594
MOC_START := 0x1e6a8
# textid has only data
EXTRA := textid
AFTER_businesslogic := textid
XDEFS := '-DM_LIBRARY_NAME="libregionformat"'
XFLAGS := -fno-strict-overflow
