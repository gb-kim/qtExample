#include "RS485MasterThread.h"
#include <cstdint>
#include <unistd.h>
#include <string.h>

#include <QList>
#include <QDebug>

#include "dw_types.h"
#include "util/LogUtil.h"
#include "util/TimeUtil.h"
//#include "util/CalUtil.h"
//#include "cfgmgr/CfgMgr.h"
#include "GlobalVariable.h"
#include "menu/CommonModel.h"
#include "menu/alarm/MalfAlarmModel.h"

#include "packet/PacketType.h"
#include "packet/PacketParser.h"
#include "packet/PacketBase.h"
#include "packet/hart_board/HartBoardInitReq.h"
#include "packet/hart_board/HartCmdReq.h"
#include "packet/hart_board/HartCmdRes.h"


#if (F_USE_RS485_MASTER_DEBUG_MSG)
    #define QDBG_MSG(fmt, ...)    qDebug(fmt, ##__VA_ARGS__)
#else
    #define QDBG_MSG(fmt, ...)
#endif


RS485MasterThread::RS485MasterThread()
{
    m_bIsMotorCmdCompleted = true;

    memset(m_nSlaveStatusCode, 0x00, sizeof(m_nSlaveStatusCode));
    memset(m_nSlaveErrorCode, 0x00, sizeof(m_nSlaveErrorCode));
    memset(m_nSlaveCommErrCnt, 0x00, sizeof(m_nSlaveCommErrCnt));
}

RS485MasterThread::~RS485MasterThread()
{
#if (F_RUN_ON_WINDOWS)
    //closePort();  // [WA] avoid warining message -> "QObject::killTimer: Timers cannot be stopped from another thread"
    QThread::terminate();
    QThread::wait();
#else
    closePort();
    BaseThread::terminate();
#endif
    QDBG_MSG("destroy rs485-master thread");
}

int RS485MasterThread::startThread()
{
    int  ret = 0;

    //setDevPath(const_cast<char*>(CFG_SP_MAP->GetIoBoardPortName().c_str()));
    setDevPath(const_cast<char*>("ttyRS485"));
    setSpeed(dwtype::BPS_115200);

    ret = BaseSerial::openPort();
    if (ret != 0)
    {
        //LOG_ERR("failed to open rs485-master serial port (dev: %s)", CFG_SP_MAP->GetIoBoardPortName().c_str());
        return -1;
    }
    //DPRINTF("open rs485-master serial port (dev: %s)\r\n", CFG_SP_MAP->GetIoBoardPortName().c_str());

#if (F_RUN_ON_WINDOWS)
    if (m_bStarted == false)
    {
        LOG_DBG1("rs485-master thread is starting");
        if (m_pPort) m_pPort->moveToThread(this);
        m_bStarted = true;
        QThread::start(); // qthread start
    }
    else
    {
        LOG_DBG1("warning: rs485-master thread is already running...");
        ret = -1;
    }
#else
    ret = start(RS485MasterThread::thread_fn, this);
#endif

    return ret;
}

RS485MasterThread* RS485MasterThread::getInstance()
{
    static RS485MasterThread  obj;
    return &obj;
}

void* RS485MasterThread::thread_fn(void *arg)
{
    if (!arg) return nullptr;

    RS485MasterThread *pInst = static_cast<RS485MasterThread*>(arg);

    pInst->worker_thread();

    return nullptr;
}

#if (F_RUN_ON_WINDOWS)
void RS485MasterThread::run()
{
    worker_thread();
}
#endif

void RS485MasterThread::worker_thread()
{
    DPRINTF("rs485-master thread has been started. \r\n");
    LOG_DBG1("rs485-master thread has been started.");

    TimeTick    tickIOReq(1.5); // 1.5 sec io request tick

#if (F_RUN_ON_WINDOWS)
    const int32_t  cmdInterval = 1000 * 200; // 200ms
#else
    const int32_t  cmdInterval = 1000 * 150; // 150ms
#endif

    //ConBufMgr::ConData  conData;

    while (m_bStarted)
    {
        send_motor_request_packet();

        if (tickIOReq.CheckExpired())
        {
            tickIOReq.ResetStartTime();

            if (GVAR->GetHartInitFlag())
            {
                GVAR->SetHartInitFlag(false);
                send_hart_init_request_packet();
                usleep(cmdInterval);
            }
            send_hart_cmd_request_packet();

            send_io_request_packet();
            usleep(cmdInterval);
        }

        usleep(10); // wait for 10us
    }

    QDBG_MSG("rs485-master thread is terminating...\r\n");

    return;
}

void RS485MasterThread::send_hart_init_request_packet()
{
    int32_t      nRet = 0;
    char         pBuf[500] = {0};
    int32_t      nBuf = sizeof(pBuf);

    HartBoardInitReq  req;

    // [todo] bebin
    req.SetDeviceVariableNum(2);
    // ...
    // ...
    // [todo] end

    req.ToPacket(pBuf, nBuf);

    nRet = sendData(pBuf, nBuf);
    if (nRet == 0)
    {
        proc_response_packet(req.GetSlaveID());
    }
    else
    {
        QDBG_MSG("hart init cmd req failed");
        LOG_ERR("hart init cmd req failed");
    }
    return;
}

void RS485MasterThread::send_hart_cmd_request_packet()
{
    int32_t      nRet = 0;
    char         pBuf[200] = {0};
    int32_t      nBuf = sizeof(pBuf);

    HartCmdReq   req;

    req.SetMA(GVAR->GetHartMA());
    req.SetEquipStatus(GVAR->GetHartEquipStatus());
    for (uint8_t slot = 0; slot < 8; slot++)
    {
        req.SetDV(slot, GVAR->GetHartDVA(slot));
    }

    req.ToPacket(pBuf, nBuf);

    nRet = sendData(pBuf, nBuf);
    if (nRet == 0)
    {
        proc_response_packet(req.GetSlaveID());
    }
    else
    {
        QDBG_MSG("hart cmd req failed");
        LOG_ERR("hart cmd req failed");
    }
    return;
}

void RS485MasterThread::send_motor_request_packet()
{
}

void RS485MasterThread::send_io_request_packet()
{
}

int32_t RS485MasterThread::proc_response_packet(uint8_t slaveID)
{
    char       pBuf[200] = {0};
    int32_t    nLen;

    if (slaveID >= dwtype::SLAVE_ID_MAX) return -1;

    nLen = RS485MasterThread::recvData(pBuf, sizeof(pBuf));
    //qDebug("recv(%d): %s\r\n", nLen, pBuf);
    if (nLen > 0)
    {
        PacketBase* pPacketBase = PacketParser::FromPacket(pBuf, nLen);

        if (pPacketBase == nullptr)
        {
            m_nSlaveCommErrCnt[slaveID]++;
            proc_slave_comm_error(slaveID);

            clearPort(); // flush in/out buffer

            LOG_ERR("rs485-master response packet parsing error (slaveID: %d, nLen: %d)", slaveID, nLen);
            QDBG_MSG("[error] rs485-master response packet parsing error (slaveID: %d, nLen: %d)", slaveID, nLen);

#if (F_USE_TEMPORARY_DEBUG_MSG)
            // debugging
            pBuf[nLen] = 0;
            QDBG_MSG("recv: %s", pBuf);
#endif

            return -2;
        }
        else
        {
            if (pPacketBase->GetSlaveID() == dwtype::SLAVE_ID_INTEGRATED_IOB)
            {
                proc_io_response_packet(pPacketBase);
            }
            else if (pPacketBase->GetSlaveID() == dwtype::SLAVE_ID_HART_CONV_BOARD)
            {
                proc_hart_response_packet(pPacketBase);
            }
            else
            {
                proc_motor_response_packet(pPacketBase);
            }

            m_nSlaveCommErrCnt[slaveID] = 0;
            proc_slave_comm_error(slaveID);
        }
    }
    else
    {
        m_nSlaveCommErrCnt[slaveID]++;
        proc_slave_comm_error(slaveID);

        if (m_nSlaveCommErrCnt[slaveID] % 50 == 0)
        {
            LOG_ERR("no response packet from rs485-slave(slaveID: %d)", slaveID);
            QDBG_MSG("[error] no response packet from rs485-slave(slaveID: %d)", slaveID);
        }

        return -3;
    }
    return 0;
}

void RS485MasterThread::proc_hart_response_packet(PacketBase* pPacketBase)
{
    HartCmdRes  *pRes = static_cast<HartCmdRes*>(pPacketBase);

    uint8_t  slaveID = pRes->GetSlaveID();

    m_nSlaveStatusCode[slaveID] = pRes->GetStatus();
    m_nSlaveErrorCode[slaveID]  = pRes->GetErrorCode();

    if (pRes->GetResetFlag())
    {
        // todo...
    }

    delete pRes;
}

void RS485MasterThread::proc_io_response_packet(PacketBase* pPacketBase)
{
    DW_UNUSED(pPacketBase);
}

void RS485MasterThread::proc_motor_response_packet(PacketBase* pPacketBase)
{
    DW_UNUSED(pPacketBase);
}

void RS485MasterThread::proc_slave_comm_error(uint8_t slaveID)
{
    if (m_nSlaveCommErrCnt[slaveID] == 0)
    {
        switch (slaveID)
        {
        case dwtype::SLAVE_ID_INTEGRATED_IOB:
            MalfAlarmModel::getInstance()->unsetAlarm(MalfAlarmModel::ALARM_IOB_COMM);
            break;
        case dwtype::SLAVE_ID_FILTER_WHEEL_MOTOR:
            MalfAlarmModel::getInstance()->unsetAlarm(MalfAlarmModel::ALARM_ACU_MOTOR_COMM);
            break;
        case dwtype::SLAVE_ID_ACU_WHEEL_MOTOR:
            MalfAlarmModel::getInstance()->unsetAlarm(MalfAlarmModel::ALARM_SPECTROSCOPE_MOTOR_COMM);
            break;
        }
    }
    else if (m_nSlaveCommErrCnt[slaveID] >= 15)
    {
        switch (slaveID)
        {
        case dwtype::SLAVE_ID_INTEGRATED_IOB:
            MalfAlarmModel::getInstance()->setAlarm(MalfAlarmModel::ALARM_IOB_COMM);
            break;
        case dwtype::SLAVE_ID_FILTER_WHEEL_MOTOR:
            MalfAlarmModel::getInstance()->setAlarm(MalfAlarmModel::ALARM_ACU_MOTOR_COMM);
            break;
        case dwtype::SLAVE_ID_ACU_WHEEL_MOTOR:
            MalfAlarmModel::getInstance()->setAlarm(MalfAlarmModel::ALARM_SPECTROSCOPE_MOTOR_COMM);
            break;
        }
    }
}

int32_t RS485MasterThread::recvData(char* pData, int32_t nData)
{
#if (F_RUN_ON_WINDOWS)
    qint64   len = 0;

    QByteArray tmp;
    QByteArray rdata = m_pPort->readAll();

#if (0)
    qint8    retryCnt = 0;
    while(1)
    {
        m_pPort->waitForReadyRead(150);
        tmp = m_pPort->readAll();
        if (tmp.length() <= 0)
        {
            if (retryCnt > 2)
            {
                break;
            }
            retryCnt++;
            //qDebug("qserial read retry cnt: %d", retryCnt);
            continue;
        }
        rdata.append(tmp);
    }
#else
    while(m_pPort->waitForReadyRead(150))
    {
        tmp = m_pPort->readAll();
        if (tmp.length() <= 0)
        {
            break;
        }
        rdata.append(tmp);
    }
#endif

    len = rdata.length();
    if (len > nData)
    {
        QDBG_MSG("[warning] recv buffer is not enough (len: %d)", static_cast<int32_t>(len));
        return -1;
    }
    memcpy(pData, rdata.constData(), static_cast<size_t>(len));

    return static_cast<int32_t>(len);
#else
    int32_t  len = 0;
    int32_t  idx = 0;

    fd_set   readfds;
    struct   timeval timeout;
    int32_t  remain = nData;

    while (remain > 0)
    {
        timeout.tv_sec = 0;
        timeout.tv_usec = 1000 * 150;

        FD_ZERO(&readfds);
        FD_SET(m_ttyfd , &readfds);

        switch (select(m_ttyfd + 1, &readfds, nullptr, nullptr, &timeout))
        {
        case -1:
            DPRINTF("select error (fd: %d)\r\n", m_ttyfd);
            return idx;
        case 0:
            //DPRINTF("serial read timeout (fd: %d)\r\n", m_ttyfd);
            return idx;
        default:
            len = read(m_ttyfd, &pData[idx], remain);
            break;
        }

        idx    += len;
        remain -= len;
    }

    return idx;
#endif
}

int32_t RS485MasterThread::pushMotorCmd(MCmdData data)
{
    int32_t  nRet = -1;

    if ( (m_MCmdQueue.size() < 1) && (m_bIsMotorCmdCompleted == true) )
    {
        m_bIsMotorCmdCompleted = false;
        m_MCmdQueue.push(data);
        nRet = 0;
    }
    return nRet;
}
