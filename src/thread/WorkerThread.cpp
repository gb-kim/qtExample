#include "WorkerThread.h"
#include <cstdint>
#include <cstdlib>
#include <unistd.h>
#include <QDebug>
#include <QList>
#include <QDateTime>

#include "dw_features.h"
#include "dw_types.h"
#include "util/LogUtil.h"
#include "util/TimeUtil.h"
#include "util/StrUtil.h"
#include "util/NumUtil.h"
#include "util/FileUtil.h"
#include "menu/CommonModel.h"
#include "menu/MainScreenModel.h"
#include "menu/MainChartModel.h"
#include "GlobalVariable.h"


WorkerThread::WorkerThread()
{
    m_tickScreenLock.SetExpiredPeriod(SCREEN_LOCK_INTERVAL_SEC);
    m_tickChartUpdate.SetExpiredPeriod(1); // 1 sec tick
}

int WorkerThread::startThread()
{
    return start(WorkerThread::thread_fn, this);
}

WorkerThread* WorkerThread::getInstance()
{
    static WorkerThread  obj;
    return &obj;
}

void* WorkerThread::thread_fn(void *arg)
{
    if (!arg) return nullptr;

    WorkerThread *pInst = static_cast<WorkerThread*>(arg);
    pInst->worker_thread();

    return nullptr;
}

void WorkerThread::worker_thread()
{
    DPRINTF("worker thread has been started. \r\n");
    LOG_DBG1("worker thread has been started.");

    uint32_t            nResponseTime;
    ConBufMgr::ConData  conData, rawCon;
    TimeTick            tickLogInterval(2); // 2 sec tick
    TimeTick            tickWatchDog(10);   // 10 sec tick

#if (F_USE_THREAD_MONITORING)
    TimeTick            tickAlive(10);  // 10 sec tick
#endif

#if (F_USE_THREAD_TICK_CHECK)
    TimeTick            tickThread(3);  // 3 sec tick
#endif

    while(m_bStarted)
    {
#if (F_USE_THREAD_MONITORING)
        if (tickAlive.CheckExpired())
        {
            LOG_DBG1("worker thread is alive");
            tickAlive.ResetStartTime();
        }
#endif

#if (F_USE_THREAD_TICK_CHECK)
        if (tickThread.CheckExpired())
        {
            qDebug("[ERROR] worker thread tick expired (elapsed time: %.2f)", tickThread.GetElapsedTime());
            LOG_DBG1("[ERROR] worker thread tick expired (elapsed time: %.2f)", tickThread.GetElapsedTime());
            LOG_EVENT("[ERROR] worker thread tick expired (elapsed time: %.2f)", tickThread.GetElapsedTime());
        }
        tickThread.ResetStartTime();    // Reset이 이렇게 밖에 있으면 tickThread.CheckExpired()는 동작 하지 않을것 같은데???
#endif

        if (CommonModel::getInstance()->isExpiredWatchdogTick())
        {
            if (tickWatchDog.CheckExpired())    // 설정 시간이 지났으면...
            {
                tickWatchDog.ResetStartTime();  // 기준 시간 Reset

                if (GVAR->GetMonitoringQtUI())
                {
                    qDebug("[ERROR] qml ui thread is not working properly (elapsed time: %.1f)", tickWatchDog.GetElapsedTime());
                    LOG_DBG1("[ERROR] qml ui thread is not working properly (elapsed time: %.1f)", tickWatchDog.GetElapsedTime());
                    LOG_EVENT("[ERROR] qml ui thread is not working properly (elapsed time: %.1f)", tickWatchDog.GetElapsedTime());
                }
            }

            // [todo]
            // if ui is not woriking properly, we need to add exception handling code here
            // ex> terminate app and restart app by watch-dog process or script
        }


        ///////////////////////////////////////////////////////////////////////
        // start the main loop of worker thread
        ///////////////////////////////////////////////////////////////////////

        nResponseTime = 1;

        #if (F_RUN_ON_SIMULATION_MODE)
        nResponseTime = 1;
        #endif

        // get average concentration data
        rawCon  = ConBufMgr::GetInstance()->GetAvgConData(nResponseTime);
        conData = rawCon;

        applyBaseLinearity(conData);
        applyUserLinearity(conData);

        applySmoothing(conData);

        applyTemperatureCorrection(conData);


        checkMalfunctionEvent();
        checkWarningEvent();

        procAnalogOutput(conData);
        procDigitalOutput();


        // draw main screen page
        checkScreenLockState(); // check ui lock state
        updateScreen(conData);  // draw con value on the screen


        // add conData to the chart queue to draw concentration trend
        if (m_tickChartUpdate.CheckExpired())
        {
            m_tickChartUpdate.ResetStartTime();
            MainChartModel::getInstance()->addChartData(conData);
        }


        // write log data
        if (tickLogInterval.CheckExpired())
        {
            //tickLogInterval.SetExpiredPeriod(CFG_EQUIP->GetDataLoggingInterval());
            tickLogInterval.ResetStartTime();

            std::string  strLogData;

//            strLogData = dutil::FormatString(
//                    "%d, %5.2f, %5.2f, %5.2f, %6.2f, %6.4f, %6.4f, "  // mode, mval, vg, vs, ct, rsq0, rsq1,
//                    "%6.2f, %6.2f, %6.2f, %5.2f, %5.2f, %5.2f, "      // tof0, tof1, ad, ddt0, ddt1, dzt,
//                    "%7.4f, %6.4f",                                   // coeff0, coeff1
//                    GasFlowMeterThread::getInstance()->getGfmMode(),
//                    rawCon.mval[dwtype::GAS_FL1],
//                    MainScreenModel::getInstance()->getVelocityGas(),
//                    MainScreenModel::getInstance()->getVelocitySound(),
//                    MainScreenModel::getInstance()->getCalculatedTemp(),
//                    MainScreenModel::getInstance()->getRsq0(),
//                    MainScreenModel::getInstance()->getRsq1(),
//                    MainScreenModel::getInstance()->getTof0(),
//                    MainScreenModel::getInstance()->getTof1(),
//                    MainScreenModel::getInstance()->getAdcDelay(),
//                    MainScreenModel::getInstance()->getDevDelayTime0(),
//                    MainScreenModel::getInstance()->getDevDelayTime1(),
//                    MainScreenModel::getInstance()->getDeadZoneTime(),
//                    MainScreenModel::getInstance()->getVelCoeff0(),
//                    MainScreenModel::getInstance()->getVelCoeff1());

//            LOG_DATA(strLogData.c_str());
        }

        usleep(1000 * 100);  // wait for 100ms
    }

    return;
}

void WorkerThread::checkScreenLockState()
{
}

void WorkerThread::updateScreen(ConBufMgr::ConData data)
{
    QList<bool>    lstUseFlag;
    QList<QString> lstConName;
    QList<double>  lstConValue;
    QList<QString> lstConUnit;

    for (int32_t i = 0; i < dwtype::GAS_TYPE_MAX; i++)
    {
        //lstUseFlag.append(CFG_GAS[i]->GetUse());
        //lstConName.append(ConBufMgr::GetItemName(static_cast<dwtype::GAS_TYPE>(i)).c_str());
        lstConValue.append(data.mval[i]);

        if (i == dwtype::GAS_O2b)
            lstConUnit.append("%");
        else
            lstConUnit.append("m/s");
    }

    //MainScreenModel::getInstance()->setUseFlag(lstUseFlag);
    //MainScreenModel::getInstance()->setConName(lstConName);
    MainScreenModel::getInstance()->setConValue(lstConValue);
    MainScreenModel::getInstance()->setConUnit(lstConUnit);

    // update date & time label
    MainScreenModel::getInstance()->setDateTime(QDateTime::currentDateTime().toString("yyyy-MM-dd HH:mm:ss"));
}

void WorkerThread::applyBaseLinearity(ConBufMgr::ConData &data)
{
    DW_UNUSED(data);
}

void WorkerThread::applyUserLinearity(ConBufMgr::ConData &data)
{
    DW_UNUSED(data);
}

void WorkerThread::applySmoothing(ConBufMgr::ConData &data)
{
    DW_UNUSED(data);
}

void WorkerThread::applyTemperatureCorrection(ConBufMgr::ConData &data)
{
    DW_UNUSED(data);
}

void WorkerThread::checkMeasuringRange(ConBufMgr::ConData &data)
{
    DW_UNUSED(data);
}

void WorkerThread::checkNegativeConcentration(ConBufMgr::ConData &data)
{
    DW_UNUSED(data);
}

void WorkerThread::checkMalfunctionRange(ConBufMgr::ConData data)
{
    DW_UNUSED(data);
}

void WorkerThread::checkWarningRange(ConBufMgr::ConData data)
{
    DW_UNUSED(data);
}

void WorkerThread::checkMalfunctionEvent()
{
}

void WorkerThread::checkWarningEvent()
{
}

void WorkerThread::procAnalogOutput(ConBufMgr::ConData data)
{
    DW_UNUSED(data);
}

void WorkerThread::procDigitalOutput()
{
}

bool WorkerThread::isCalibrationRunning()
{
    return false;
}

void WorkerThread::addDbcData(ConBufMgr::ConData data)
{
    DW_UNUSED(data);
}

void WorkerThread::addModbusData(ConBufMgr::ConData data)
{
    DW_UNUSED(data);
}

void WorkerThread::ioBoardFunctionTest()
{
}

void WorkerThread::motorBoardFunctionTest()
{
}
