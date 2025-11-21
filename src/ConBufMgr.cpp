#include <string.h>
#include <stdlib.h>
#include <time.h>
#include "dw_features.h"
#include "ConBufMgr.h"


ConBufMgr* ConBufMgr::m_pInstance = nullptr;

ConBufMgr::ConBufMgr()
{
    m_pRawConBuffer = reinterpret_cast<ConBufMgr::ConInfo*>(calloc(ConBufMgr::CON_BUF_SIZE, sizeof(ConBufMgr::ConInfo)));
    m_pOutConBuffer = reinterpret_cast<ConBufMgr::ConInfo*>(calloc(ConBufMgr::CON_BUF_SIZE, sizeof(ConBufMgr::ConInfo)));

    m_nResponseTime = 30; // default 30 sec

    for (int32_t i = 0; i < dwtype::GAS_TYPE_MAX; i++)
    {
        m_smaFilter[i].Reset(static_cast<uint32_t>(RAW_DATA_SAMPLING_SIZE * m_nResponseTime));
        m_kalFilter[i].SetPQR(1.0, 0.005, 0.08);
    }

    memset(&m_lastRawConData, 0x00, sizeof(ConData));
}

ConBufMgr::~ConBufMgr()
{
    free(m_pRawConBuffer);
    free(m_pOutConBuffer);
}

ConBufMgr* ConBufMgr::GetInstance()
{
    if (m_pInstance == nullptr)
    {
        m_pInstance = new ConBufMgr();
    }
    return m_pInstance;
}

void ConBufMgr::DeleteInstance()
{
    if (m_pInstance != nullptr)
    {
        delete m_pInstance;
        m_pInstance = nullptr;
    }
}

std::string ConBufMgr::GetItemName(dwtype::GAS_TYPE type)
{
    std::string  str;
    switch (type)
    {
    case dwtype::GAS_FL1: str = "FL1"; break;
    case dwtype::GAS_O2b: str = "O2" ; break;
    default: break;
    }
    return str;
}

void ConBufMgr::SetResponseTime(int32_t val)
{
    m_nResponseTime = val;
    for (int32_t i = 0; i < dwtype::GAS_TYPE_MAX; i++)
    {
        m_smaFilter[i].Reset(static_cast<uint32_t>(RAW_DATA_SAMPLING_SIZE * m_nResponseTime));
    }
}

void ConBufMgr::AddRawConData(ConData data)
{
    std::lock_guard<std::mutex>  lg(m_mutex);

    m_lastRawConData = data;

#if (F_USE_CONBUF_FILTER)
    for (int32_t i = 0; i < dwtype::GAS_TYPE_MAX; i++)
    {
        data.mval[i] = m_smaFilter[i].GetAvg(data.mval[i]);
        //data.mval[i] = m_kalFilter[i].GetAvg(data.mval[i]);
    }
#endif

    _add_con_data_to_buffer(m_pRawConBuffer, data);
}

ConBufMgr::ConData ConBufMgr::GetAvgConData(uint32_t nCutTimeSec)
{
    std::lock_guard<std::mutex>  lg(m_mutex);

    int32_t   cnt = 0, sumCnt = 0;
    double    conVal[dwtype::GAS_TYPE_MAX][CON_BUF_SIZE];
    double    sumVal[dwtype::GAS_TYPE_MAX];
    ConData   avgCon;
    int32_t   start, end;

    uint32_t  now = static_cast<uint32_t>(time(nullptr));

    for (int32_t i = 0; i < CON_BUF_SIZE; i++)
    {
        if (m_pRawConBuffer[i].ts != INVALID_TIME_TICK)
        {
            if ((now - m_pRawConBuffer[i].ts) < nCutTimeSec)
            {
                for (int j = 0; j < dwtype::GAS_TYPE_MAX; j++)
                {
                    conVal[j][cnt] = m_pRawConBuffer[i].cdata.mval[j];
                }
                cnt++;
            }
        }
    }

    memset(&avgCon, 0x00, sizeof(avgCon));
    memset(sumVal, 0x00, sizeof(sumVal));

    if (cnt == 0)
    {
        return m_lastRawConData;
    }

    for (int i = 0; i < dwtype::GAS_TYPE_MAX; i++)
    {
        qsort(reinterpret_cast<void*>(conVal[i]), static_cast<size_t>(cnt), sizeof(double), _cmpdoublep);
    }
    start = static_cast<int>(cnt * 0.3);
    end   = static_cast<int>(cnt * 0.7);

    for (int i = start; i <= end; i++)
    {
        for (int j = 0; j < dwtype::GAS_TYPE_MAX; j++)
        {
            sumVal[j] += conVal[j][i];
        }
        sumCnt++;
    }

    if (sumCnt > 0)
    {
        for (int i = 0; i < dwtype::GAS_TYPE_MAX; i++)
        {
            avgCon.mval[i] = sumVal[i] / sumCnt;
        }
    }

    return avgCon;
}

void ConBufMgr::AddConDataToOutBuffer(ConData data)
{
    // obsolete function

    // add conData to output buffer to draw the chart on the screen
    _add_con_data_to_buffer(m_pOutConBuffer, data);
}

int32_t ConBufMgr::GetOutConBuffer(ConInfo *pConBuf, uint32_t nCutTimeSec)
{
    // obsolete function

    int32_t   cnt = 0;
    uint32_t  now = static_cast<uint32_t>(time(nullptr));

    for (int32_t i = 0; i < CON_BUF_SIZE; i++)
    {
        if (m_pOutConBuffer[i].ts != INVALID_TIME_TICK)
        {
            if ((now - m_pOutConBuffer[i].ts) < nCutTimeSec)
            {
                pConBuf[cnt] = m_pOutConBuffer[i];

                    for (int32_t i = 0; i < dwtype::GAS_TYPE_MAX; i++)
                    {
                        if (pConBuf[cnt].cdata.mval[i] < 0.0)
                        {
                            pConBuf[cnt].cdata.mval[i] = 0.0;
                        }
                    }

                cnt++;
            }
        }
    }

    // sorting
    for (int32_t i = 0; i < cnt; i++)
    {
        ConInfo  *ptr1 = &pConBuf[i];

        for (int32_t j = i; j < cnt; j++)
        {
            ConInfo  tmp;
            ConInfo  *ptr2 = &pConBuf[j];
            if (ptr1->ts > ptr2->ts)
            {
                tmp = *ptr1;
                *ptr1 = *ptr2;
                *ptr2 = tmp;
            }
        }
    }
    return cnt;
}

void ConBufMgr::_add_con_data_to_buffer(ConInfo *pConBuf, ConData data)
{
    uint32_t  timeout = 3600;  // 60 minute
    uint32_t  now;
    now = static_cast<uint32_t>(time(nullptr));

    // check ts value to find empty slot or timeout slot
    for (int i = 0; i < CON_BUF_SIZE; i++)
    {
        if ((pConBuf[i].ts == INVALID_TIME_TICK) || ((now - pConBuf[i].ts) > timeout))
        {
            pConBuf[i].ts = now;
            pConBuf[i].cdata = data;
            //printf("[add] mval[0]: %.2f, i: %d \r\n", data.mval[0], i); // dbg...
            break;
        }
    }
}

int ConBufMgr::_cmpdoublep(const void *p1, const void *p2)
{
    double *v1 = static_cast<double*>(const_cast<void*>(p1));
    double *v2 = static_cast<double*>(const_cast<void*>(p2));

    if (*v1 < *v2)
    {
        return(-1);
    }
    else if (*v1 > *v2)
    {
        return (1);
    }
    else
    {
        return(0);
    }
}


////////////////////////////////////////////////////////////////////////////
// Test Function
void ConBufMgr::AddConDataToOutBuffer(ConData data, uint32_t ts)
{
    uint32_t  timeout = 3600;  // 60 minute
    uint32_t  now;
    now = ts; // (uint32_t)time(nullptr);

    // check ts value to find empty slot or timeout slot
    for (int i = 0; i < CON_BUF_SIZE; i++)
    {
        if ((m_pOutConBuffer[i].ts == INVALID_TIME_TICK) || ((now - m_pOutConBuffer[i].ts) > timeout))
        {
            m_pOutConBuffer[i].ts = now;
            m_pOutConBuffer[i].cdata = data;
            break;
        }
    }
}

// Test Function
void ConBufMgr::TestConBuf()
{
    int32_t   nBufLen;
    uint32_t  start = static_cast<uint32_t>(time(nullptr));
    uint32_t  ts = start - 15000;
    ConBufMgr *pConBufMgr = ConBufMgr::GetInstance();
    ConBufMgr::ConData  conData, avgConData;

    // [Note] should use malloc or calloc to prevent stack overflow
    // ConBufMgr::ConInfo  pConBuf[CON_BUF_SIZE];
    ConBufMgr::ConInfo*  pConBuf = reinterpret_cast<ConBufMgr::ConInfo*>(calloc(CON_BUF_SIZE, sizeof(ConBufMgr::ConInfo)));


    conData.mval[0] = 1.1;
    conData.mval[1] = 1.2;
    //conData.mval[2] = 1.3;
    pConBufMgr->AddRawConData(conData);

    for (int32_t i = 0; i < 15000; i++)
    {
        pConBufMgr->AddConDataToOutBuffer(conData, ts);
        ts++;
    }

    avgConData = GetAvgConData(300);

    memset(pConBuf, 0x00, CON_BUF_SIZE * sizeof(ConBufMgr::ConInfo));
    nBufLen = pConBufMgr->GetOutConBuffer(pConBuf, 5);

    memset(pConBuf, 0x00, CON_BUF_SIZE * sizeof(ConBufMgr::ConInfo)); nBufLen = pConBufMgr->GetOutConBuffer(pConBuf, 10);
    memset(pConBuf, 0x00, CON_BUF_SIZE * sizeof(ConBufMgr::ConInfo)); nBufLen = pConBufMgr->GetOutConBuffer(pConBuf, 20);
    memset(pConBuf, 0x00, CON_BUF_SIZE * sizeof(ConBufMgr::ConInfo)); nBufLen = pConBufMgr->GetOutConBuffer(pConBuf, 100);
    memset(pConBuf, 0x00, CON_BUF_SIZE * sizeof(ConBufMgr::ConInfo)); nBufLen = pConBufMgr->GetOutConBuffer(pConBuf, 3599);
    memset(pConBuf, 0x00, CON_BUF_SIZE * sizeof(ConBufMgr::ConInfo)); nBufLen = pConBufMgr->GetOutConBuffer(pConBuf, 3602);
    memset(pConBuf, 0x00, CON_BUF_SIZE * sizeof(ConBufMgr::ConInfo)); nBufLen = pConBufMgr->GetOutConBuffer(pConBuf, 3603);

    free(pConBuf);

    DW_UNUSED(nBufLen);
    return;
}
