#include "scanresultprovider.h"

namespace ConnUi {

class ScanResultProviderPrivate    // sizeof 0x2
{
public:
    ScanResultProviderPrivate() : paused(false), started(false) {}

    bool paused;    // 0x0
    bool started;    // 0x1
};

ScanResultProvider::ScanResultProvider(QObject *parent)
    : QObject(parent),
      d_ptr(new ScanResultProviderPrivate)
{
}

ScanResultProvider::~ScanResultProvider()
{
    delete d_ptr;
}

void ScanResultProvider::start()
{
    if (!d_ptr->started) {
        d_ptr->started = true;
        if (!d_ptr->paused) {
            scanStarted();
        }
    }
}

void ScanResultProvider::stop()
{
    if (d_ptr->started) {
        if (!d_ptr->paused) {
            scanStopped();
        }
        d_ptr->started = false;
        d_ptr->paused = false;
    }
}

void ScanResultProvider::pause()
{
    if (!d_ptr->paused && d_ptr->started) {
        scanStopped();
        d_ptr->paused = true;
    }
}

void ScanResultProvider::resume()
{
    if (d_ptr->paused && d_ptr->started) {
        d_ptr->paused = false;
        scanStarted();
    }
}

}
