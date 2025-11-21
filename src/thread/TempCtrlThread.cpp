#include "TempCtrlThread.h"
#include <cstdint>
#include <unistd.h>
#include <QDebug>

#include "util/LogUtil.h"
#include "util/TimeUtil.h"


int TempCtrlThread::startThread()
{
    return start(TempCtrlThread::thread_fn, this);
}

TempCtrlThread* TempCtrlThread::getInstance()
{
    static TempCtrlThread  obj;
    return &obj;
}

void* TempCtrlThread::thread_fn(void *arg)
{
    if (!arg) return nullptr;

    TempCtrlThread *pInst = static_cast<TempCtrlThread*>(arg);
    pInst->worker_thread();

    return nullptr;
}

void TempCtrlThread::worker_thread()
{
    DPRINTF("temp ctrl thread has been started. \r\n");
    LOG_DBG1("temp ctrl thread has been started.");

#if (F_USE_THREAD_MONITORING)
    TimeTick            tickAlive(10);  // 10 sec tick
#endif

#if (F_USE_THREAD_TICK_CHECK)
    TimeTick            tickThread(3);  // 3 sec tick
#endif

    while (m_bStarted)
    {
#if (F_USE_THREAD_MONITORING)
        if (tickAlive.CheckExpired())
        {
            LOG_DBG1("temp ctrl thread is alive");
            tickAlive.ResetStartTime();
        }
#endif

#if (F_USE_THREAD_TICK_CHECK)
        if (tickThread.CheckExpired())
        {
            qDebug("[ERROR] temp ctrl thread tick expired (elapsed time: %.2f)", tickThread.GetElapsedTime());
            LOG_DBG1("[ERROR] temp ctrl thread tick expired (elapsed time: %.2f)", tickThread.GetElapsedTime());
            LOG_EVENT("[ERROR] temp ctrl thread tick expired (elapsed time: %.2f)", tickThread.GetElapsedTime());
        }
        tickThread.ResetStartTime();
#endif

        usleep(1000 * 1000);  // wait for 1000ms
    }
    return;
}
