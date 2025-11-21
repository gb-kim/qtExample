#include "BaseUsb.h"
#include <string.h>
#include <fcntl.h>
#include <unistd.h>
#include <QDebug>
#include "dw_types.h"
#include "util/LogUtil.h"


#if (!F_RUN_ON_WINDOWS)

BaseUsb::BaseUsb()
    : m_dev(nullptr)
{
}

void BaseUsb::setDevId(uint16_t vender_id, uint16_t product_id)
{
    m_dev_vender_id = vender_id;
    m_dev_product_id = product_id;
}

libusb_device_handle* BaseUsb::openUsb()
{
    libusb_device  **devs = nullptr;
    libusb_device_handle *ret = nullptr;

    int i=0;

    if(libusb_init(0) < 0)
    {
        qDebug("failed, usb init!!!\n");
    }
    else
    {
        if (libusb_get_device_list(0, &devs) <= 0)
        {
            qDebug("Failed, not exist dev list!!!\n");
        }
        else
        {
            while(1)
            {
                m_dev = devs[i++];
                if (m_dev == nullptr)
                {
                    break;
                }

                libusb_device_descriptor desc;
                if(libusb_get_device_descriptor(m_dev, &desc) < 0)
                {
                    qDebug("Failed, get device descriptor!!!\n");
                    continue;
                }

                if((desc.idVendor == m_dev_vender_id) && (desc.idProduct == m_dev_product_id))
                {
                    const char *speed;
                    switch (libusb_get_device_speed(m_dev)) {
                    case LIBUSB_SPEED_LOW:		speed = "1.5M"; break;
                    case LIBUSB_SPEED_FULL:		speed = "12M"; break;
                    case LIBUSB_SPEED_HIGH:		speed = "480M"; break;
                    case LIBUSB_SPEED_SUPER:	speed = "5G"; break;
//                    case LIBUSB_SPEED_SUPER_PLUS:	speed = "10G"; break;
                    default:                    speed = "Unknown";
                    }

                    qDebug("usb speed : %s", speed);

                    if(libusb_open(m_dev, &m_dev_handle) < 0)
                    {
                        qDebug("Failed, usb open!!!\n");
                    }

                    if(libusb_claim_interface(m_dev_handle, E_USB_CLIME) < 0)
                        qDebug("could not claim interface (%d)", E_USB_CLIME);

                    ret = m_dev_handle;
                    break;
                }
            } // end of while
        }

        libusb_free_device_list(devs, 1);
    }

    return ret;
}

void BaseUsb::closeUsb()
{
    if (m_dev_handle == nullptr) return;

    if(libusb_claim_interface(m_dev_handle, E_USB_CLIME) >= 0)
    {
        if(libusb_release_interface(m_dev_handle, E_USB_RELEASE) < 0)
            qDebug("could not release interface (%d)", E_USB_RELEASE);
        libusb_close(m_dev_handle);
//        libusb_exit(0);
    }
}

#endif
