#ifndef BASEUSB_H
#define BASEUSB_H

#include "dw_features.h"

#if (F_RUN_ON_WINDOWS)
class BaseUsb
{
    // dummy class for Windows
public:
    BaseUsb() {}
    ~BaseUsb() {}
};
#else

#include <stdint.h>
#include "dw_types.h"
#include <libusb-1.0/libusb.h>

class BaseUsb
{
private:
    enum
    {
        E_USB_CLIME = 0,
        E_USB_RELEASE,
    };

public:
    BaseUsb();

    void                    setDevId(uint16_t vender_id, uint16_t product_id);
    libusb_device_handle*   openUsb();
    void                    closeUsb();

private:
    uint16_t    m_dev_vender_id;
    uint16_t    m_dev_product_id;

    libusb_device *m_dev;
    libusb_device_handle *m_dev_handle;

};
#endif

#endif // BASEUSB_H
