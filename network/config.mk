# network, see ../target.mk
LIB := libnetworkapplet.so
PKG := duicontrolpanel-networkapplet_0.58.0-2+0m8_armhf
UNITS_START := 0x18f5c
UNITS_END := 0x52f90
MOC_START := 0x502e8
EXTRA := dcpnetwork
XDEFS := '-DM_LIBRARY_NAME="libnetworkapplet"'
SHARED := ../common-cellular
XINC := -I$(CURDIR)/../datacounterdialog/src
AFTER_networkwidget := dcpnetwork
