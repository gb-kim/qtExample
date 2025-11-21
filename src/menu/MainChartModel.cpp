#include "MainChartModel.h"
#include <QtCharts/QXYSeries>
#include <QtCharts/QAreaSeries>
#include <QtQuick/QQuickView>
#include <QtQuick/QQuickItem>
#include <QtCore/QDebug>
#include <QtCore/QtMath>
#include <QTimer>
#include <QDateTime>
#include "dw_features.h"
//#include "cfgmgr/CfgMgr.h"
#include "ConBufMgr.h"
#include "util/LogUtil.h"
#include "util/NumUtil.h"
#include "menu/CommonModel.h"

QT_CHARTS_USE_NAMESPACE

Q_DECLARE_METATYPE(QAbstractSeries *)
Q_DECLARE_METATYPE(QAbstractAxis *)

MainChartModel::MainChartModel()
{
    m_nSampleSize    = SAMPLE_SIZE;

    // date time min/max properties will be initialized in the generateData() function
    m_strDateTimeMin = "2021-02-17 17:57:00";
    m_strDateTimeMax = "2021-02-17 18:07:00";

//    m_fAxisY1Min = CFG_CHART->GetMainChartAxisYMin();
//    m_fAxisY1Max = CFG_CHART->GetMainChartAxisYMax();

//    m_bAutoScale = CFG_CHART->GetMainChartAutoScale();

    qRegisterMetaType<QAbstractSeries*>();
    qRegisterMetaType<QAbstractAxis*>();

    for (int i = 0; i < SERIES_COUNT; i++)
        m_xySeries[i] = nullptr;

    generateData();

    m_timer = new QTimer(this);
    connect(m_timer, SIGNAL(timeout()), this, SLOT(updateTimer()));

    m_timer->start(500); // 500 ms timer start
}

MainChartModel::~MainChartModel()
{
}

MainChartModel* MainChartModel::getInstance()
{
    static MainChartModel  obj;
    return &obj;
}

///////////////////////////////////////////////////////
// getter functions
///////////////////////////////////////////////////////
int MainChartModel::getSeriesCount() const { return SERIES_COUNT; }

int MainChartModel::getSampleSize()
{
    std::lock_guard<std::mutex>  lg(m_lock);
    int ret = m_nSampleSize;
    return ret;
}

QString MainChartModel::getDateTimeMin()
{
    std::lock_guard<std::mutex>  lg(m_lock);
    QString ret = m_strDateTimeMin;
    return ret;
}

QString MainChartModel::getDateTimeMax()
{
    std::lock_guard<std::mutex>  lg(m_lock);
    QString ret = m_strDateTimeMax;
    return ret;
}

double MainChartModel::getAxisY1Min()
{
    std::lock_guard<std::mutex>  lg(m_lock);
    double ret = m_fAxisY1Min;
    return ret;
}

double MainChartModel::getAxisY1Max()
{
    std::lock_guard<std::mutex>  lg(m_lock);
    double ret = m_fAxisY1Max;
    return ret;
}

bool MainChartModel::getAutoScale()
{
    //std::lock_guard<std::mutex>  lg(m_lock);
    return m_bAutoScale;
}

///////////////////////////////////////////////////////
// setter functions
///////////////////////////////////////////////////////
void MainChartModel::setSampleSize(int val)
{
    if (val != m_nSampleSize)
    {
        m_lock.lock();
        m_nSampleSize = val;
        m_lock.unlock();
        emit sampleSizeChanged();
    }
}

void MainChartModel::setDateTimeMin(QString val)
{
    if (val != m_strDateTimeMin)
    {
        m_lock.lock();
        m_strDateTimeMin = val;
        m_lock.unlock();
        emit dateTimeMinChanged();
    }
}

void MainChartModel::setDateTimeMax(QString val)
{
    if (val != m_strDateTimeMax)
    {
        m_lock.lock();
        m_strDateTimeMax = val;
        m_lock.unlock();
        emit dateTimeMaxChanged();
    }
}

void MainChartModel::setAxisY1Min(double val)
{
    if (dutil::compareDouble(m_fAxisY1Min, val) == false)
    {
        m_lock.lock();
        m_fAxisY1Min = val;
        m_lock.unlock();
        emit axisY1MinChanged();
    }
}

void MainChartModel::setAxisY1Max(double val)
{
    if (dutil::compareDouble(m_fAxisY1Max, val) == false)
    {
        m_lock.lock();
        m_fAxisY1Max = val;
        m_lock.unlock();
        emit axisY1MaxChanged();
    }
}

void MainChartModel::setAutoScale(bool val)
{
    if (val != m_bAutoScale)
    {
        //CFG_CHART->SetMainChartAutoScale(val);
        m_bAutoScale = val;
        emit autoScaleChanged();
    }
}

///////////////////////////////////////////////////////
// signal/slot functions
///////////////////////////////////////////////////////
void MainChartModel::setSeries(int idx, QAbstractSeries *series)
{
    std::lock_guard<std::mutex>  lg(m_lock);
    m_xySeries[idx] = static_cast<QXYSeries*>(series);
}

void MainChartModel::updateTimer()
{
    updateChart();
}

///////////////////////////////////////////////////////
// invokable functions
///////////////////////////////////////////////////////
void MainChartModel::updateChart()
{
    ConBufMgr::ConData  conData;
    QPointF    point;
    QDateTime  dtTo   = QDateTime::currentDateTime();
    QDateTime  dtFrom = dtTo.addMSecs(-(1000 * 60 * DATE_TIME_AXIS_RANGE));
    int32_t    nQueueSize = m_conDataQueue.size();

    if (nQueueSize <= 0) return;

    //qDebug("main chart queue size: %d", nQueueSize);

    point.setX(dtTo.toMSecsSinceEpoch());

    for (int i = 0; i < nQueueSize; i++)
    {
        conData = m_conDataQueue.pop();
        for (int i = 0; i < SERIES_COUNT; i++)
        {
            point.setY(conData.mval[i]);
            drawChart(i, point);
        }
    }

    if (CommonModel::getInstance()->getPageName() == "mainChart")
    {
        setDateTimeMin(dtFrom.toString("yyyy-MM-dd HH:mm:ss"));
        setDateTimeMax(dtTo.toString("yyyy-MM-dd HH:mm:ss"));

        if (m_bAutoScale)
        {
            double  min, max;
            getMinMaxValue(min, max);

            setAxisY1Max(max);

            #if (F_SHOW_NEGATIVE_CON_TREND)
            setAxisY1Min(min);
            #endif
        }
        else
        {
            //setAxisY1Max(CFG_CHART->GetMainChartAxisYMax());
            //setAxisY1Min(CFG_CHART->GetMainChartAxisYMin());
        }
    }
}

void MainChartModel::updateAxisY1Min(double val)
{
    setAxisY1Min(val);
    //CFG_CHART->SetMainChartAxisYMin(val);
}

void MainChartModel::updateAxisY1Max(double val)
{
    setAxisY1Max(val);
    //CFG_CHART->SetMainChartAxisYMax(val);
}

///////////////////////////////////////////////////////
// private functions
///////////////////////////////////////////////////////
void MainChartModel::drawChart(int seriesIdx, QPointF val)
{
    if (seriesIdx < SERIES_COUNT)
    {
        QXYSeries *xySeries = static_cast<QXYSeries*>(m_xySeries[seriesIdx]);
        QVector<QPointF> points = m_data.at(seriesIdx);

        points.remove(0);
        points.append(val);
        m_data.replace(seriesIdx, points);

        if (CommonModel::getInstance()->getPageName() == "mainChart")
        {
            if (xySeries)
            {
                // Use replace instead of clear + append, it's optimized for performance
                xySeries->replace(points);
            }
        }
    }
}

void MainChartModel::generateData()
{
    // Remove previous data
    m_data.clear();

    QDateTime  dtTo   = QDateTime::currentDateTime();
    QDateTime  dtFrom = dtTo.addMSecs(-(1000 * m_nSampleSize));

    //m_strDateTimeMin = dtFrom.toString("yyyy-MM-dd HH:mm:ss"); // not working
    //m_strDateTimeMax = dtTo.toString("yyyy-MM-dd HH:mm:ss");   // not working
    setDateTimeMin(dtFrom.toString("yyyy-MM-dd HH:mm:ss"));
    setDateTimeMax(dtTo.toString("yyyy-MM-dd HH:mm:ss"));

    // Append the new data depending on the type
    for (int i = 0; i < SERIES_COUNT; i++)
    {
        QVector<QPointF>  points;
        points.reserve(m_nSampleSize);
        for (int j = 0; j < m_nSampleSize; j++)
        {
            qreal x = dtFrom.addMSecs(j * 1000).toMSecsSinceEpoch();
            qreal y = 0;
            points.append(QPointF(x, y));
        }
        m_data.append(points);
    }
}

void MainChartModel::getMinMaxValue(double &min, double &max)
{
    DW_UNUSED(min);
    DW_UNUSED(max);
    return;
}

///////////////////////////////////////////////////////
// public functions
///////////////////////////////////////////////////////
void MainChartModel::addChartData(ConBufMgr::ConData data)
{
    int32_t  nQueueSize = m_conDataQueue.size();
    if (nQueueSize > 100)
    {
        qDebug("[waring] con data queue size exceeds more than 100 (nQueueSize: %d)", nQueueSize);
        LOG_EVENT("[waring] con data queue size exceeds more than 100 (nQueueSize: %d)", nQueueSize);
        m_conDataQueue.clear();
        return;
    }
    m_conDataQueue.push(data);
}
