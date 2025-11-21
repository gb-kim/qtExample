#include "ExamThread.h"
#include <cstdint>
#include <unistd.h>
#include <QDebug>

#include "util/LogUtil.h"
#include "util/TimeUtil.h"

int ExamThread::startThread()
{
    return start(ExamThread::thread_fn, this);
}

ExamThread* ExamThread::getInstance()
{
    static ExamThread  obj;
    return &obj;
}

void* ExamThread::thread_fn(void *arg)
{
    if (!arg) return nullptr;

    ExamThread *pInst = static_cast<ExamThread*>(arg);
    pInst->worker_thread();

    return nullptr;
}

void ExamThread::worker_thread()
{
    DPRINTF("exam thread has been started. \r\n");
    LOG_DBG1("exam thread has been started.");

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
            LOG_DBG1("exam thread is alive");
            tickAlive.ResetStartTime();
        }
#endif

#if (F_USE_THREAD_TICK_CHECK)
        if (tickThread.CheckExpired())
        {
            qDebug("[ERROR] exam thread tick expired (elapsed time: %.2f)", tickThread.GetElapsedTime());
            LOG_DBG1("[ERROR] exam thread tick expired (elapsed time: %.2f)", tickThread.GetElapsedTime());
            LOG_EVENT("[ERROR] exam thread tick expired (elapsed time: %.2f)", tickThread.GetElapsedTime());
        }
        tickThread.ResetStartTime();
#endif

        usleep(1000 * 100); // wait for 100ms
    }
    return;
}
