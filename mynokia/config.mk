# mynokia, see ../target.mk
LIB := libmynokiaapplet.so
PKG := meegotouch-controlpanelmynokiaapplet_1.0.1-1+0m6_armhf
UNITS_START := 0x5564
UNITS_END := 0x88f4
MOC_START := 0x8288
DCPINC  = $(I)/duicontrolpanel
XFLAGS := -fvisibility=hidden -fvisibility-inlines-hidden
LDFLAGS := -Wl,--as-needed
