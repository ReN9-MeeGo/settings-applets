# locksettings, see ../target.mk
LIB := liblocksettingsui.so
PKG := devicelock-settingsui_0.8.2+0m7_armhf
UNITS_START := 0x7474
UNITS_END := 0x14db0
MOC_START := 0x149e4
XFLAGS := -fvisibility=hidden -fvisibility-inlines-hidden
RPATH := /usr/lib
XDEFS := '-DM_LIBRARY_NAME="liblocksettingsui"'
# devicelockif.h of the SDK includes <devicelock.h>
XINC = -I$(I)/devicelock
