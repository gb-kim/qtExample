#include "GasFlowMeterThread.h"
#include <cstdint>
#include <string>

#include <unistd.h>
#include <string.h>
#include <math.h>

#include "dw_features.h"
#include "dw_types.h"
#include "GlobalVariable.h"
#include "ConBufMgr.h"
//#include "cfgmgr/CfgMgr.h"
#include "util/LogUtil.h"
#include "util/FileUtil.h"
#include "util/TimeUtil.h"
#include "util/StrUtil.h"
#include "util/NumUtil.h"
#include "menu/CommonModel.h"
#include "menu/MainScreenModel.h"
//#include "menu/diag/RawDataChartModel.h"
//#include "menu/setting/MeasuringRangeModel.h"
#include "menu/sys_info/FpgaUpdateModel.h"

#include <QDebug>

// local function
double square(double a)
{
    return a * a;
}


const double   GasFlowMeterThread::PI = 3.141596254;
const double   GasFlowMeterThread::MicroSecToSec = 1E-6;
const double   GasFlowMeterThread::DELAY_METHOD1 = 61.5;
const double   GasFlowMeterThread::DELAY_METHOD2 = 865.0;

const double   GasFlowMeterThread::UP_UPTOF_SPAN = 0.26;
const double   GasFlowMeterThread::UP_DNTOF_SPAN = 0.70;
const double   GasFlowMeterThread::UP_VEL_SPAN   = 0.52;
const double   GasFlowMeterThread::UP_TOF_ZERO   = 0.46;

const uint16_t GasFlowMeterThread::BPMA_WINDOW_SIZE = 50;
const double   GasFlowMeterThread::BPMA_BANDWIDTH   = 0.4;

GasFlowMeterThread::GasFlowMeterThread() :
    m_bUpdateGfmMode(true),
    m_gfmMode(GFM_STARTUP_MODE),
    m_gfmModeNew(GFM_STARTUP_MODE),
    m_bResetInitModeParams(false),
    m_fDeadZoneTime(0.0),
    m_nLoopCnt(0)
{
#if (! F_RUN_ON_WINDOWS)
    m_devHandle = nullptr;
#endif

//    m_fAdcDelay        = CFG_GFM->GetAdcDelay();
//    m_fDevDelayTime[0] = CFG_GFM->GetDevDelayTime0();
//    m_fDevDelayTime[1] = CFG_GFM->GetDevDelayTime1();

//    m_bpmaVS.Reset(BPMA_WINDOW_SIZE, BPMA_BANDWIDTH);

//    m_bpmaDD[0].Reset(BPMA_WINDOW_SIZE, BPMA_BANDWIDTH);
//    m_bpmaDD[1].Reset(BPMA_WINDOW_SIZE, BPMA_BANDWIDTH);

//    m_bpmaVC[0].Reset(BPMA_WINDOW_SIZE, BPMA_BANDWIDTH);
//    m_bpmaVC[1].Reset(BPMA_WINDOW_SIZE, BPMA_BANDWIDTH);

    m_tickInitMode.SetExpiredPeriod(20.0);
    m_tick500ms.SetExpiredPeriod(0.5);
    m_tick1000ms.SetExpiredPeriod(1.0);
}

GasFlowMeterThread::~GasFlowMeterThread()
{
#if (F_RUN_ON_WINDOWS)
    QThread::terminate();
    QThread::wait();
#else
    closeUsb();
    BaseThread::terminate();
#endif
}

int GasFlowMeterThread::startThread()
{
    int  ret = 0;

#if (F_RUN_ON_WINDOWS)
    if (m_bStarted == false)
    {
        LOG_DBG1("gfm thread is starting");

        m_bStarted = true;
        QThread::start(); // qthread start
    }
    else
    {
        LOG_DBG1("warning: gfm thread is already running...");
        ret = -1;
    }
#else
    ret = start(GasFlowMeterThread::thread_fn, this);
#endif

    return ret;
}

GasFlowMeterThread* GasFlowMeterThread::getInstance()
{
    static GasFlowMeterThread  obj;
    return &obj;
}

void* GasFlowMeterThread::thread_fn(void *arg)
{
    if (!arg) return nullptr;

    GasFlowMeterThread *pInst = static_cast<GasFlowMeterThread*>(arg);

    pInst->worker_thread();

    return nullptr;
}

#if (F_RUN_ON_WINDOWS)
void GasFlowMeterThread::run()
{
    worker_thread();
}
#endif

void GasFlowMeterThread::worker_thread()
{
#if (F_RUN_ON_WINDOWS)
    while (m_bStarted)
    {
        // not support on Windows
        usleep(1000 * 100);
    }
#else
    TimeTick    tickLoopWait(0.05);

    setDevId(E_VENDER_ID, E_PRODUCT_ID);

    m_devHandle = openUsb();
    if (m_devHandle == nullptr)
    {
        // todo...
        // add malfunction code here
        LOG_ERR("gfm thread has been exited (usb open fail");
        return;
    }

    //gfmWriteThreshold(0.6);
    //gfmWriteCoeff(5);

    while (m_bStarted)
    {
        if (tickLoopWait.CheckExpired())
        {
            tickLoopWait.ResetStartTime();

            // check firwware update
            if (GlobalVariable::GetInstance()->GetFpgaUpdate())
            {
                m_bStarted = false;
                GlobalVariable::GetInstance()->SetFpgaUpdate(false);
                updateFpgaFirmware(GlobalVariable::GetInstance()->GetFpgaBinPath());
                system("reboot");
            }

            gfm_proc();
            //printf("elapsed time: %.3f \r\n", tickLoopWait.GetElapsedTime());
        }

        usleep(1000 * 1);
    }
#endif
}

void GasFlowMeterThread::gfm_proc()
{
    // [todo]
    // read adc raw data from fpga board and then calculate gas velocity
    // ...
}

bool GasFlowMeterThread::search_stream_delay()
{
    bool     bRet1 = false, bRet2 = false;
    int32_t  min, max, adc, dly;

    gfmWriteAdcTest(1);  // enter adc test mode

    // search up-stream delay
    for (dly = 0; dly < 16; dly++)
    {
        gfmWriteDelayUp(dly);
        max = 0;
        min = 4095;
        for (int32_t cnt = 0; cnt < 100; cnt++)
        {
            adc = gfmReadAdcUp();
            if (adc > max)
                max = adc;
            if (adc < min)
                min = adc;
        }

        if ((min > 1024) & (max < 3072))
        {
            printf("ADC upstream delay = %d\r\n", dly);
            bRet1 = true;
            break;
        }
    }

    // search down-stream delay
    for (dly = 0; dly < 16; dly++)
    {
        gfmWriteDelayDown(dly);
        max = 0;
        min = 4095;
        for (int32_t cnt = 0; cnt < 100; cnt++)
        {
            adc = gfmReadAdcDown();
            if (adc > max)
                max = adc;
            if (adc < min)
                min = adc;
        }

        if ((min > 1024) & (max < 3072))
        {
            printf("ADC downstream delay = %d\r\n", dly);
            bRet2 = true;
            break;
        }
    }

    gfmWriteAdcTest(0);  // exit adc test mode

    if (bRet1 == false) printf("fail to set ADC upstream delay\r\n");
    if (bRet2 == false) printf("fail to set ADC downstream delay\r\n");

    if (bRet1 == false || bRet2 == false)
        return false;

    return true;
}

void GasFlowMeterThread::dump_adc_data(int32_t data[2][ADC_HALF_LEN], std::string path)
{
    FILE  *fp = nullptr;
    fp = fopen(path.c_str(), "wt");
    if (fp != nullptr)
    {
        for (int32_t i=0 ; i < ADC_HALF_LEN; i++)
        {
            fprintf(fp, "%d,%d\r\n", data[0][i], data[1][i] - 4096);
        }
        fclose(fp);
    }
}

GasFlowMeterThread::GfmMode GasFlowMeterThread::getGfmMode()
{
    std::lock_guard<std::mutex>  lg(m_lock);
    return m_gfmMode;
}

void GasFlowMeterThread::setGfmMode(GfmMode mode)
{
    std::lock_guard<std::mutex>  lg(m_lock);

    if (m_gfmMode != mode)
    {
        if (mode == GFM_INIT_MODE)
        {
            m_bResetInitModeParams = true;
        }
        m_gfmModeNew = mode;
        m_bUpdateGfmMode = true;
    }
}

/////////////////////////////////////////////////////////////////////////////////////////////////////
int32_t GasFlowMeterThread::usbRead(int32_t addr, uint8_t *data, uint32_t count)
{
#if (F_RUN_ON_WINDOWS)
    // not support on windows platform
    DW_UNUSED(addr);
    DW_UNUSED(data);
    DW_UNUSED(count);
    return 0;
#else
    const int32_t  timeout = 1000;
    int32_t  length = 4;
    int32_t  transferred;
    uint8_t  *buffer;
    int32_t  stat = 0;
    size_t   bufferSize = 2048; // 2 kB

    buffer = static_cast<uint8_t*>(malloc(bufferSize));
    if (buffer == nullptr)
    {
        fprintf(stderr, "usbRead : Could not allocate memory (bufferSize = %d\n)", bufferSize);
        return -1;
    }

    buffer[0] = count & 0xFF;
    buffer[1] = (count >> 8)  & 0xFF;
    buffer[2] = addr & 0xFF;
    buffer[3] = (addr >> 8)  & 0x7F;
    buffer[3] = buffer[3] | 0x80;

    if ((stat = libusb_bulk_transfer(m_devHandle,
                     E_GFM_WRITE,
                     buffer,
                     length,
                     &transferred,
                     timeout)) < 0) {
        fprintf(stderr, "usbRead : Could not make write request; error = %d\n", stat);
        free(buffer);
        return -2;
    }

    if ((stat = libusb_bulk_transfer(m_devHandle,
                     E_GFM_READ,
                     buffer,
                     count * 2,
                     &transferred,
                     timeout)) < 0) {
        fprintf(stderr, "usbRead : Could not make read request; error = %d\n", stat);
        free(buffer);
        return -3;
    }

    memcpy(data, buffer, count * 2);

    free(buffer);

    return 0;
#endif
}

int32_t GasFlowMeterThread::usbReadReg(int32_t addr)
{
    uint8_t   data[2048];
    uint32_t  value;
    uint32_t  tmp;

    usbRead(addr, data, 1);

    value = data[0] & 0xFF;
    tmp   = data[1] & 0xFF;
    value = value + (tmp << 8);

    return static_cast<int32_t>(value);
}

int32_t GasFlowMeterThread::usbWriteReg(int32_t addr, int32_t data)
{
#if (F_RUN_ON_WINDOWS)
    // not support on windows platform
    DW_UNUSED(addr);
    DW_UNUSED(data);
    return 0;
#else
    const int32_t  timeout = 1000;
    int32_t  transferred = 0;
    int32_t  length = 4;
    uint8_t  *buffer;
    int32_t  stat = 0;

    buffer = static_cast<uint8_t*>(malloc(static_cast<size_t>(length)));
    if (buffer == nullptr)
    {
        fprintf(stderr, "usbWriteReg : Could not allocate memory (size = %d\n)", length);
        return -1;
    }

    buffer[0] = data & 0xFF;
    buffer[1] = (data >> 8)  & 0xFF;
    buffer[2] = addr & 0xFF;
    buffer[3] = (addr >> 8)  & 0x7F;

    if ((stat = libusb_bulk_transfer(m_devHandle,
                     E_GFM_WRITE,
                     buffer,
                     length,
                     &transferred,
                     timeout)) < 0)
    {
        fprintf(stderr, "usbWriteReg : Could not make write request; error = %d\n", stat);
        free(buffer);
        return -2;
    }

    free(buffer);

    usleep(1000);

    return 0;
#endif
}

void GasFlowMeterThread::usbWrite(int32_t sector, int32_t addrH, int32_t addrL, uint8_t *data)
{
#if (F_RUN_ON_WINDOWS)
    // not support on windows platform
    DW_UNUSED(sector);
    DW_UNUSED(addrH);
    DW_UNUSED(addrL);
    DW_UNUSED(data);
#else
    const uint32_t  timeout = 1000;
    uint8_t  status[1];
    int32_t  stat = 0;

    stat = libusb_control_transfer(m_devHandle, 0x40, 0xF0, 0x300 | sector, (addrH << 8) | addrL, data, 64, timeout);
    if ( stat < 0)
    {
        fprintf(stderr, "firmware write : Could not make write request; error = %d\n", stat);
    }

    status[0] = 1;
    while (status[0] != 0)
    {
        stat = libusb_control_transfer(m_devHandle, 0xC0, 0xF1, 0, 0, status, 1, timeout);
        if (stat < 0)
        {
            fprintf(stderr, "firmware write : Could not make read request; error = %d\n", stat);
        }
    }
#endif
}

void GasFlowMeterThread::usbErase(int sector)
{
#if (F_RUN_ON_WINDOWS)
    // not support on windows platform
    DW_UNUSED(sector);
#else
    const uint32_t  timeout = 1000;
    int32_t  stat = 0;
    uint8_t  data;

    stat = libusb_control_transfer(m_devHandle, 0x40, 0xF0, 0x200 | sector, 0, &data, 0, timeout);
    if (stat < 0)
    {
        fprintf(stderr, "firmware erase : Could not make write request; error = %d\n", stat);
    }
    usleep(400000);
#endif
}

void GasFlowMeterThread::usbProtect()
{
#if (F_RUN_ON_WINDOWS)
    // not support on windows platform
#else
    const uint32_t  timeout = 1000;
    int32_t  stat = 0;
    uint8_t  data;

    stat = libusb_control_transfer(m_devHandle, 0x40, 0xF0, 0x400, 0, &data, 0, timeout);
    if (stat < 0)
    {
        fprintf(stderr, "usb protect : Could not make write request; error = %d\n", stat);
    }
    usleep(10000);
#endif
}

void GasFlowMeterThread::usbUnprotect()
{
#if (F_RUN_ON_WINDOWS)
    // not support on windows platform
#else
    const uint32_t  timeout = 1000;
    int32_t  stat = 0;
    uint8_t  data;

    stat = libusb_control_transfer(m_devHandle, 0x40, 0xF0, 0x100, 0, &data, 0, timeout);
    if (stat < 0)
    {
        fprintf(stderr, "usb unprotect : Could not make write request; error = %d\n", stat);
    }
    usleep(10000);
#endif
}

void GasFlowMeterThread::updateFpgaFirmware(std::string path)
{
    qDebug() << " " << Q_FUNC_INFO << __LINE__;

    dutil::CopyFile(path, "./FPGA.bit");

    unsigned char *data = nullptr;
    FILE* fp = fopen("./FPGA.bit", "rb");
    data = static_cast<unsigned char*>(calloc(0x60000, sizeof(unsigned char)));
    fread(data, 1, 0x532E3, fp);
    fclose(fp);

    int npage = 6 * 256;
    int nSectorMax = 6;
    int nAddrH = 256;
    int page = 1;

    usbUnprotect();

    FpgaUpdateModel::getInstance()->setFileSize(npage);
    FpgaUpdateModel::getInstance()->setWriteFileSize(page);

    for (int sector = 0; sector < nSectorMax; sector++)
    {
        usbErase(sector);

        for (int addrH = 0; addrH < nAddrH; addrH++)
        {
            for (int addrL = 0; addrL < nAddrH; addrL = addrL + 64)
            {
                usbWrite(sector, addrH, addrL, data + sector * 65536 + addrH * nAddrH + addrL);
            }
            page++;
            FpgaUpdateModel::getInstance()->setWriteFileSize(page);
        }
    }
    usbProtect();
    free(data);
}

void GasFlowMeterThread::gfmStart()
{
    usbWriteReg(1, 1);
}

int32_t GasFlowMeterThread::gfmReadRunStatus()
{
    return usbReadReg(1);
}

int32_t GasFlowMeterThread::gfmReadTofUp()
{
    return usbReadReg(2);  // Read TOF Up Stream
}

int32_t GasFlowMeterThread::gfmReadTofDown()
{
    return usbReadReg(3);  // Read TOF Down Stream
}

void GasFlowMeterThread::gfmWriteDelayUp(int32_t data)
{
    usbWriteReg(9, data);  // Write ADC Delay for Up Stream
}

int32_t GasFlowMeterThread::gfmReadAdcUp()
{
    return usbReadReg(9);  // Read ADC Value for Up Stream
}

void GasFlowMeterThread::gfmWriteDelayDown(int32_t data)
{
    usbWriteReg(10, data);  // Write ADC Delay for Down Stream
}

int32_t GasFlowMeterThread::gfmReadAdcDown()
{
    return usbReadReg(10);  // Read ADC Value for Down Stream
}

void GasFlowMeterThread::gfmWriteAdcTest(int32_t data)
{
    usbWriteReg(11, data);  // enter/exit test mode (0: test off, 1: test on)
}

void GasFlowMeterThread::gfmReset()
{
    usbWriteReg(0, 0);
}

void GasFlowMeterThread::gfmWriteThreshold(double data)
{
    double   fVal;
    int32_t  nVal;

    fVal = data * 1024.0;
    nVal = static_cast<int32_t>(fVal);
    usbWriteReg(4, nVal);
}

double GasFlowMeterThread::gfmReadThreshold()
{
    double   fVal;
    int32_t  nVal;

    nVal = usbReadReg(4);
    fVal = static_cast<double>(nVal);
    fVal = fVal / 1024.0;
    return fVal;
}

double GasFlowMeterThread::gfmReadHumidity()
{
    int32_t  data;
    double   fVal;

    data = usbReadReg(5);
    fVal = data;
    fVal = fVal / 10.0;

    return fVal;
}

double GasFlowMeterThread::gfmReadTemperature()
{
    int32_t  data;
    double   fVal;

//    double a2 = -0.000138322;
//    double a1 = +0.812805;
//    double a0 = -1121.73;
//    fVal = a2*(double)data *(double) data + a1* (double) data + a0;

    data = usbReadReg(6);
    fVal = static_cast<double>(data - 1000.0);

    return fVal;
}

int32_t GasFlowMeterThread::gfmReadMID()
{
    return usbReadReg(7);  // read module ID
}

void GasFlowMeterThread::gfmReadData(int32_t *data)
{
    // read tof data for debugging
    uint8_t  rdat[2048];
    int32_t  i;
    int32_t  j;
    int32_t  tmp;


    for (i = 0; i < 32; i++)
    {
        usbRead(8, rdat, 1024);

        for (j = 0; j < 1024; j++)
        {
            data[i * 1024 + j] = rdat[2 * j] & 0xFF;
            tmp = rdat[2 * j + 1] & 0x03;
            tmp = tmp << 8;
            data[i * 1024 + j] = data[i * 1024 + j] + tmp;
            data[i * 1024 + j] = data[i * 1024 + j] * 4;
        }
    }
}

int32_t GasFlowMeterThread::gfmReadDBG()
{
    return usbReadReg(0);
}

void GasFlowMeterThread::gfmWriteDistance(int32_t data)
{
    usbWriteReg(12, data);
}

int32_t GasFlowMeterThread::gfmReadDistance()
{
    return usbReadReg(12);
}

void GasFlowMeterThread::gfmWriteCoeff(int32_t data)
{
    usbWriteReg(13, data);
}

int32_t GasFlowMeterThread::gfmReadCoeff()
{
    return usbReadReg(13);
}

void GasFlowMeterThread::gfmWriteFrequency(int32_t data)
{
    usbWriteReg(14, data);
}

int32_t GasFlowMeterThread::gfmReadFrequency()
{
    return usbReadReg(14);
}
