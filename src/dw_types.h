#ifndef DW_TYPES_H
#define DW_TYPES_H


#include <stdint.h>
#include "dw_features.h"


#define DW_UNUSED(x) (void)x

#define DW_MODEL_PREFIX        "scd90_"


namespace dwtype
{
    enum { INVALID_TEMPERATURE = 100000 };
    enum { INVALID_HUMIDITY    =    999 };

#if (F_USE_IOBOARD_8CH_ADC)
    enum { AI_CH_MAX    =  8 };
#else
    enum { AI_CH_MAX    =  2 };
#endif

    enum { AO_CH_MAX    =  8 };
    enum { DI_CH_MAX    =  4 };
    enum { DO_CH_MAX    = 10 };
    enum { DLOOP_CH_MAX =  2 };

    /////////////////////////////////////////////////
    // Analog-Out channel for each concentration
    /////////////////////////////////////////////////
    enum { ANALOG_OUT_CHANNEL_FL1 = 0 };  // ch_0
    enum { ANALOG_OUT_CHANNEL_O2b = 1 };  // ch_1

    /////////////////////////////////////////////////
    // Digital-In channel name
    /////////////////////////////////////////////////
    enum { DIN_REMOTE_SIG = 0 };  // ch_0
    enum { DIN_PURGE_BLOW = 1 };  // ch_1

    /////////////////////////////////////////////////
    // Digital-Out channel name
    /////////////////////////////////////////////////
    enum { DOUT_CHANNEL_CAL   = 0 };  // ch_0
    enum { DOUT_CHANNEL_MALF  = 1 };  // ch_1

    enum { DOUT_DCP_VALVE_CO  = 7 };  // ch_7
    enum { DOUT_DCP_VALVE_N2  = 8 };  // ch_8
    enum { DOUT_DCP_VALVE_AIR = 9 };  // ch_9

    /////////////////////////////////////////////////
    // Gas Type
    /////////////////////////////////////////////////
    typedef	enum {
        GAS_FL1,
        GAS_O2b,
        GAS_TYPE_MAX,
    } GAS_TYPE;

    typedef enum
    {
        PPM,
        MG
    } GAS_UNIT;


    /////////////////////////////////////////////////
    // Serial Communication Parameter
    /////////////////////////////////////////////////
    typedef enum
    {
        COM_TYPE_232,
        COM_TYPE_422,
        COM_TYPE_485,
    } COM_TYPE;

    typedef enum
    {
        //BPS_2400   = 2400,
        //BPS_4800   = 4800,
        BPS_9600   = 9600,
        BPS_19200  = 19200,
        BPS_38400  = 38400,
        BPS_57600  = 57600,
        BPS_115200 = 115200,
        BPS_230400 = 230400,
        BPS_460800 = 460800,
        BPS_921600 = 921600,
    } COM_BPS;

    typedef enum
    {
        PARITYBITS_NONE = 0,
        PARITYBITS_EVEN = 1,
        PARITYBITS_ODD  = 2
    } COM_PARITYBITS;

    typedef enum
    {
        DATABITS_CS_7 = 7,
        DATABITS_CS_8 = 8,
    } COM_DATABITS;

    typedef enum
    {
        STOPBITS_A = 1,
        STOPBITS_B = 2,
    } COM_STOPBITS;

} // end of name space


#endif // DW_TYPES_H
