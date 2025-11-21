#ifndef MAINCHARTMODEL_H
#define MAINCHARTMODEL_H

#include <mutex>
#include <QtCore/QObject>
#include <QtCharts/QAbstractSeries>
#include <QTimer>
#include <QtCharts/QXYSeries>
#include "dw_types.h"
#include "util/squeue.h"
#include "ConBufMgr.h"

QT_CHARTS_USE_NAMESPACE

class MainChartModel : public QObject
{
    Q_OBJECT
    Q_PROPERTY(int     seriesCount  READ getSeriesCount)
    Q_PROPERTY(int     sampleSize   READ getSampleSize   WRITE  setSampleSize   NOTIFY sampleSizeChanged)
    Q_PROPERTY(QString dateTimeMin  READ getDateTimeMin  WRITE  setDateTimeMin  NOTIFY dateTimeMinChanged)
    Q_PROPERTY(QString dateTimeMax  READ getDateTimeMax  WRITE  setDateTimeMax  NOTIFY dateTimeMaxChanged)
    Q_PROPERTY(double  axisY1Min    READ getAxisY1Min    WRITE  setAxisY1Min    NOTIFY axisY1MinChanged)
    Q_PROPERTY(double  axisY1Max    READ getAxisY1Max    WRITE  setAxisY1Max    NOTIFY axisY1MaxChanged)
    Q_PROPERTY(bool    autoScale    READ getAutoScale    WRITE  setAutoScale    NOTIFY autoScaleChanged)

public:
    enum { DATE_TIME_AXIS_RANGE = 60}; // 60 minutes
    enum { SERIES_COUNT = dwtype::GAS_TYPE_MAX };
    enum { SAMPLE_SIZE  = 60 * DATE_TIME_AXIS_RANGE };

private:
    MainChartModel();
    ~MainChartModel();

public:
    static MainChartModel* getInstance();

public:
    int     getSeriesCount() const;
    int     getSampleSize();
    QString getDateTimeMin();
    QString getDateTimeMax();
    double  getAxisY1Min();
    double  getAxisY1Max();
    bool    getAutoScale();

public slots:
    void setSampleSize(int val);
    void setDateTimeMin(QString val);
    void setDateTimeMax(QString val);
    void setAxisY1Min(double val);
    void setAxisY1Max(double val);
    void setAutoScale(bool val);

public slots:
    void setSeries(int idx, QAbstractSeries *series);
    void updateTimer();

public:
    Q_INVOKABLE void updateChart();
    Q_INVOKABLE void updateAxisY1Min(double val);
    Q_INVOKABLE void updateAxisY1Max(double val);

private:
    void drawChart(int seriesIdx,  QPointF val);
    void generateData();
    void getMinMaxValue(double &min, double &max);

signals:
    void sampleSizeChanged();
    void dateTimeMinChanged();
    void dateTimeMaxChanged();
    void axisY1MinChanged();
    void axisY1MaxChanged();
    void autoScaleChanged();

private:
    std::mutex    m_lock;
    int           m_nSampleSize;
    QString       m_strDateTimeMin;
    QString       m_strDateTimeMax;
    double        m_fAxisY1Min;
    double        m_fAxisY1Max;
    bool          m_bAutoScale;

    QXYSeries     *m_xySeries[SERIES_COUNT];
    QTimer        *m_timer;
    QList<QVector<QPointF>>  m_data;

public:
    void addChartData(ConBufMgr::ConData data);

private:
    dutil::Queue<ConBufMgr::ConData>  m_conDataQueue;
};

#endif // MAINCHARTMODEL_H
