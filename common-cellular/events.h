#ifndef EVENTS_H
#define EVENTS_H

#include <QString>

// notification types
static const QString SimError = "sim.error";
static const QString SimRejected = "sim.rejected";
static const QString SimAdded = "sim.added";
static const QString SimRemoved = "sim.removed";
static const QString ProvisioningQuery = "provisioning.query";
static const QString PinQueryType = "pin.query";
static const QString CellularPositive = "cellular.positive";
static const QString CellularDisconnected = "cellular.disconnected";
static const QString SimErrorSound = "sim.error.sound";
static const QString SimErrorStrong = "sim.error.strong";

static const QString IconNoSim = "icon-m-common-no-simcard";
static const QString IconSim = "icon-m-common-simcard";

// NGF events
static const QString EventPinQuery = "pin_query";
static const QString EventQueryStrong = "query_strong";
static const QString EventWarningTacticon = "warning_tacticon";
static const QString EventWarningStrong = "warning_strong";
static const QString EventWarningSound = "warning_snd";

#endif
