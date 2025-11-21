#ifndef RS485_MASTER_THREAD_H
#define RS485_MASTER_THREAD_H

#include <stdint.h>
#include "dw_features.h"
#include "util/squeue.h"
#include "util/TimeUtil.h"
#include "base/BaseThread.h"
#include "base/BaseSerial.h"
#include "packet/PacketType.h"

#if (F_RUN_ON_WINDOWS)
#include <QThread>
#endif

class PacketBase;
class IOCmdRes;

#if (F_RUN_ON_WINDOWS)
class RS485MasterThread : public BaseThread, public BaseSerial, public QThread
#else
class RS485MasterThread : public BaseThread, public BaseSerial
#endif
{
public:
    typedef struct tagMCmdData
    {
        tagMCmdData() : slaveID(dwtype::SLAVE_ID_FILTER_WHEEL_MOTOR), cmd(dwtype::M_CMD_MOVE_TO_SENSOR_REQ), dir(0), data(0) {}
        tagMCmdData(uint8_t _slaveID, uint8_t _cmd, uint8_t _dir, int32_t _data) : slaveID(_slaveID), cmd(_cmd), dir(_dir), data(_data) {}
        uint8_t  slaveID;
        uint8_t  cmd;
        uint8_t  dir;
        int32_t  data;
    } MCmdData;

private:
    RS485MasterThread();

#if (F_RUN_ON_WINDOWS)
    ~RS485MasterThread() override;
#else
    ~RS485MasterThread();
#endif

public:
    int startThread();

    static RS485MasterThread* getInstance();
    static void* thread_fn(void *arg);

private:
#if (F_RUN_ON_WINDOWS)
    void run() override; // qt worker thread func
#endif

    void    worker_thread();

    void    send_hart_init_request_packet();
    void    send_hart_cmd_request_packet();

    void    send_motor_request_packet();
    void    send_io_request_packet();

    int32_t proc_response_packet(uint8_t slaveID);

    void    proc_hart_response_packet(PacketBase* pPacketBase);
    void    proc_io_response_packet(PacketBase* pPacketBase);
    void    proc_motor_response_packet(PacketBase* pPacketBase);

    void    proc_slave_comm_error(uint8_t slaveID);

    int32_t recvData(char* pData, int32_t nData);

public:
    int32_t pushMotorCmd(MCmdData data);

    bool    isMotorCmdCompleted()    { return m_bIsMotorCmdCompleted; }
    void    resetMotorCmdCompleted() { m_bIsMotorCmdCompleted = true; }

    uint8_t getFilterWheelMotorStatus() { return m_nSlaveStatusCode[dwtype::SLAVE_ID_FILTER_WHEEL_MOTOR]; }
    uint8_t getAcuWheelMotorStatus()    { return m_nSlaveStatusCode[dwtype::SLAVE_ID_ACU_WHEEL_MOTOR]; }

    uint8_t getSlaveErrorCode(uint8_t slaveID) { return m_nSlaveErrorCode[slaveID]; }

private:
    dutil::Queue<MCmdData>    m_MCmdQueue;

    bool                      m_bIsMotorCmdCompleted;

    uint8_t                   m_nSlaveStatusCode[dwtype::SLAVE_ID_MAX]; // only available for motor cmd
    uint8_t                   m_nSlaveErrorCode[dwtype::SLAVE_ID_MAX];

    uint32_t                  m_nSlaveCommErrCnt[dwtype::SLAVE_ID_MAX];
};

#endif // RS485_MASTER_THREAD_H
