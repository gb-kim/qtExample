#ifndef GASFLOWMETERTHREAD_H
#define GASFLOWMETERTHREAD_H

#include "dw_features.h"
#include "base/BaseThread.h"
#include "base/BaseUsb.h"
#include "util/TimeUtil.h"
//#include "util/filter/BPMA.h"
#include <string>
#include <mutex>

#if (F_RUN_ON_WINDOWS)
    #include <QThread>
#endif


#if (F_RUN_ON_WINDOWS)
class GasFlowMeterThread : public BaseThread, public QThread
#else
class GasFlowMeterThread : public BaseThread, public BaseUsb
#endif
{
private:
    const static double    PI;
    const static double    MicroSecToSec;
    const static double    DELAY_METHOD1;
    const static double    DELAY_METHOD2;

    const static double    UP_UPTOF_SPAN;
    const static double    UP_DNTOF_SPAN;
    const static double    UP_VEL_SPAN;
    const static double    UP_TOF_ZERO;

    const static uint16_t  BPMA_WINDOW_SIZE;
    const static double    BPMA_BANDWIDTH;

public:
    typedef enum
    {
        GFM_STARTUP_MODE,
        GFM_INIT_MODE,
        GFM_ZERO_CAL_MODE,
        GFM_SPAN_CAL_MODE,
        GFM_MEASURE_MODE,
        GFM_ZERO_CHECK_MODE,
        GFM_SPAN_CHECK_MODE,
        GFM_MODE_MAX,
    } GfmMode;

private:
    enum
    {
        // usb chip vender & product id for GFM Board
        E_VENDER_ID = 0x0547,
        E_PRODUCT_ID = 0x2101,
    };

    enum
    {
        // USB EndPoint
        E_GFM_WRITE = 0x06,
        E_GFM_READ  = 0x82
    };

    enum { POINT_CNT = 8 };
    enum { ADC_HALF_LEN = 16384 };  // number of up & down ADC data

    enum
    {
        CONVEX  = 0,
        CONCAVE = 1,
    };

private:
    GasFlowMeterThread();

#if (F_RUN_ON_WINDOWS)
    ~GasFlowMeterThread() override;
#else
    ~GasFlowMeterThread();
#endif

public:
    int startThread();

    static GasFlowMeterThread* getInstance();
    static void* thread_fn(void *arg);

private:
#if (F_RUN_ON_WINDOWS)
    void run() override; // qt worker thread func
#endif

    void worker_thread();

private:
    void gfm_proc();
    bool search_stream_delay();
    void dump_adc_data(int32_t data[2][ADC_HALF_LEN], std::string path);

public:
    GfmMode getGfmMode();
    void    setGfmMode(GfmMode mode);

private:
    int32_t usbRead(int32_t addr, uint8_t *data, uint32_t count);
    int32_t usbReadReg(int32_t addr);
    int32_t usbWriteReg(int32_t addr, int32_t data);

    void    usbWrite(int32_t sector, int32_t addrH, int32_t addrL, uint8_t *data);
    void    usbErase(int sector);
    void    usbProtect();
    void    usbUnprotect();
    void    updateFpgaFirmware(std::string path);

    void    gfmStart();
    int32_t gfmReadRunStatus();
    int32_t gfmReadTofUp();
    int32_t gfmReadTofDown();
    void    gfmWriteDelayUp(int32_t data);
    int32_t gfmReadAdcUp();
    void    gfmWriteDelayDown(int32_t data);
    int32_t gfmReadAdcDown();
    void    gfmWriteAdcTest(int32_t data);

    void    gfmReset();
    void    gfmWriteThreshold(double data);
    double  gfmReadThreshold();
    double  gfmReadHumidity();
    double  gfmReadTemperature();
    int32_t gfmReadMID();  // read module ID
    void    gfmReadData(int32_t *data);
    int32_t gfmReadDBG();
    void    gfmWriteDistance(int32_t data);
    int32_t gfmReadDistance();
    void    gfmWriteCoeff(int32_t data);
    int32_t gfmReadCoeff();
    void    gfmWriteFrequency(int32_t data);
    int32_t gfmReadFrequency();

private:
#if (! F_RUN_ON_WINDOWS)
    libusb_device_handle  *m_devHandle;
#endif

    bool           m_bUpdateGfmMode;
    GfmMode        m_gfmMode;
    GfmMode        m_gfmModeNew;
    bool           m_bResetInitModeParams;

    double         m_fAdcDelay;
    double         m_fDevDelayTime[2];
    double         m_fDeadZoneTime;

//    dutil::BPMA    m_bpmaVS;     // BPMA Filter for Velocity Sound
//    dutil::BPMA    m_bpmaDD[2];  // BPMA Filter for Device Delay
//    dutil::BPMA    m_bpmaVC[2];  // BPMA Filter for Velocity Coefficient

    uint32_t       m_nLoopCnt;

private:
    std::mutex     m_lock;
    TimeTick       m_tickInitMode;
    TimeTick       m_tick500ms;
    TimeTick       m_tick1000ms;
};

#endif // GASFLOWMETERTHREAD_H
