#pragma once

#include <string>
#include <mutex>

#include <stdint.h>
#include "dw_types.h"
#include "util/filter/SMA.h"
#include "util/filter/Kalman.h"

class ConBufMgr
{
private:
    // the following sampling size should be modified for each equip condition
    // e.g.> if 3 sample data is gathered in 1 second, the sampling size should be 3
    //       and the max sample size should not exceed 4.
    enum { RAW_DATA_SAMPLING_SIZE = 2 };  // raw data sampling size per second

public:
    enum { CON_BUF_SIZE = 15000 };

    enum { INVALID_TIME_TICK = 0 };

public:
    typedef struct tagConData
    {
        double      mval[dwtype::GAS_TYPE_MAX];  // measured value
    } ConData;

    typedef struct tagConInfo
    {
        uint32_t    ts;     // time stamp
        ConData     cdata;  // concentration data
    } ConInfo;

private:
    ConBufMgr();
    ~ConBufMgr();

public:
    static ConBufMgr*   GetInstance();
    static void         DeleteInstance();
    static std::string  GetItemName(dwtype::GAS_TYPE type);

private:
    static ConBufMgr*   m_pInstance;

public:
    void                SetResponseTime(int32_t val);
    void                AddRawConData(ConData data);
    ConData             GetAvgConData(uint32_t nCutTimeSec);

    // the final data will be calbrated or corrected with some coeff before using this function
    // and then use this function to add final data to output concentration buffer which is used
    // to draw the chart graph
    void                AddConDataToOutBuffer(ConData data);
    int32_t             GetOutConBuffer(ConInfo *pConBuf, uint32_t nCutTimeSec);

private:
    void                _add_con_data_to_buffer(ConInfo *pConBuf, ConData data);

    static int          _cmpdoublep(const void *p1, const void *p2);

private:
    int32_t             m_nResponseTime;

    ConInfo             *m_pRawConBuffer;
    ConInfo             *m_pOutConBuffer;

private:
    std::mutex          m_mutex;

    dutil::SMA          m_smaFilter[dwtype::GAS_TYPE_MAX];
    dutil::Kalman       m_kalFilter[dwtype::GAS_TYPE_MAX];

    ConData             m_lastRawConData;


    ////////////////////////////////////////////////////////////////////////////
    // TEST FUNCTION
private:
    // Test Function
    void               AddConDataToOutBuffer(ConData data, uint32_t ts);
public:
    // Test Function
    void               TestConBuf();
};
