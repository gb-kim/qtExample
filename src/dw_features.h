#pragma once


///////////////////////////////////////////////////////////////////////////////////////////////////
// HOST OS FEATURE (should be disabled)
///////////////////////////////////////////////////////////////////////////////////////////////////
#define F_RUN_ON_WINDOWS                     (1)


///////////////////////////////////////////////////////////////////////////////////////////////////
// Site Dependant Feature
///////////////////////////////////////////////////////////////////////////////////////////////////
#define F_SITE_XXXX                          (0)


///////////////////////////////////////////////////////////////////////////////////////////////////
// FEATURE DEFINITION
///////////////////////////////////////////////////////////////////////////////////////////////////
#define F_USE_BPMA_FILTER_FOR_SIG_DATA       (0)
#define F_USE_KALMAN_FILTER_FOR_SIG_DATA     (0)

#define F_USE_IOBOARD_8CH_ADC                (1)
#define F_USE_DCP_PROBE                      (1)
#define F_USE_CONBUF_FILTER                  (0)
#define F_USE_QSERIAL_READY_READ_SIGNAL      (1)
#define F_SHOW_NEGATIVE_CON_TREND            (1)  // show negative concentration value on trend chart

#define F_USE_ICPCON_8CH_ANALOG_OUT          (0)
#define F_USE_ICPCON_MODEL_I7024             (0)  // use IcpCon I7024 for 4ch Analog-Out
#define F_USE_ICPCON_MODEL_7055D             (0)  // use IcpCon I7055D

///////////////////////////////////////////////////////////////////////////////////////////////////
// DEBUGGING FEATURE DEFINITION
///////////////////////////////////////////////////////////////////////////////////////////////////
#define F_USE_RELIABILITY_FUNCTION_TEST      (0)  // io-board function test
#define F_USE_THREAD_MONITORING              (0)  // thread loop monitoring log for debugging
#define F_USE_THREAD_TICK_CHECK              (1)  // thread tick check for debugging
#define F_USE_DEBUG_MSG_FOR_DBC              (0)
#define F_USE_DBC_ACHK_LOG                   (0)  // DBC ACHK log
#define F_USE_RS485_MASTER_DEBUG_MSG         (0)  // rs485 master thread debug message

#define F_USE_TEMPORARY_DEBUG_MSG            (0)


// use this only for exhibition purpose
#define F_RUN_ON_SIMULATION_MODE             (0)


///////////////////////////////////////////////////////////////////////////////////////////////////
// Program Version
///////////////////////////////////////////////////////////////////////////////////////////////////
#define CERTIFIED_VERSION  "10000-1"  // can be changed after getting a new certificate from authorigity
#define PROGRAM_VERSION    "1.0.0"    // real sw version which should be hidden on the program UI
#define PROGRAM_NAME       "DWAppExam1"

