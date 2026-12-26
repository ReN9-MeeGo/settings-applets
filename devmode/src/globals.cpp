#include "devmode.h"

const QString DevMode::gconfkey("/Meego/System/DeveloperMode");
const char *DevMode::command = "/usr/lib/developer-mode/bin/devmodeapplet.pl";
const char *DevMode::pkgsfile = "/usr/lib/developer-mode/developer-mode.pkglist";
const char *DevMode::pidfile = "/var/lib/developer-mode/devmode.pid";
