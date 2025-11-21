#ifndef WORKERTHREAD_H
#define WORKERTHREAD_H

#include "dw_types.h"
#include "base/BaseThread.h"
#include "ConBufMgr.h"
#include "util/TimeUtil.h"
#include "util/filter/Kalman.h"

class WorkerThread : public BaseThread
{
private:
    enum { SCREEN_LOCK_INTERVAL_SEC = 60 * 5 };

private:
    WorkerThread();

public:
    int startThread();

    static WorkerThread* getInstance();
    static void* thread_fn(void *arg);

private:
    void worker_thread();

private:
    void checkScreenLockState();
    void updateScreen(ConBufMgr::ConData data);

    void applyBaseLinearity(ConBufMgr::ConData &data);
    void applyUserLinearity(ConBufMgr::ConData &data);

    void applySmoothing(ConBufMgr::ConData &data);

    void applyTemperatureCorrection(ConBufMgr::ConData &data);

    void checkMeasuringRange(ConBufMgr::ConData &data);
    void checkNegativeConcentration(ConBufMgr::ConData &data);

    void checkMalfunctionRange(ConBufMgr::ConData data);
    void checkWarningRange(ConBufMgr::ConData data);

    void checkMalfunctionEvent();
    void checkWarningEvent();

    void procAnalogOutput(ConBufMgr::ConData data);
    void procDigitalOutput();

    bool isCalibrationRunning();

public:
    void addDbcData(ConBufMgr::ConData data);
    void addModbusData(ConBufMgr::ConData data);

private:
    void ioBoardFunctionTest();
    void motorBoardFunctionTest();

private:
    TimeTick         m_tickScreenLock;
    TimeTick         m_tickChartUpdate;
};

#endif // WORKERTHREAD_H
