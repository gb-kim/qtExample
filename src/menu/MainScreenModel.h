#ifndef MAINSCREENMODEL_H
#define MAINSCREENMODEL_H

#include <mutex>
#include <QObject>
#include <QList>

class MainScreenModel : public QObject
{
    Q_OBJECT
    Q_PROPERTY(QList<bool>    useFlag     READ getUseFlag     WRITE setUseFlag     NOTIFY useFlagChanged)
    Q_PROPERTY(QList<QString> conName     READ getConName     WRITE setConName     NOTIFY conNameChanged)
    Q_PROPERTY(QList<double>  conValue    READ getConValue    WRITE setConValue    NOTIFY conValueChanged)
    Q_PROPERTY(QList<QString> conUnit     READ getConUnit     WRITE setConUnit     NOTIFY conUnitChanged)
    Q_PROPERTY(QList<QString> sigName     READ getSigName     WRITE setSigName     NOTIFY sigNameChanged)
    Q_PROPERTY(QString        dateTime    READ getDateTime    WRITE setDateTime    NOTIFY dateTimeChanged)
    Q_PROPERTY(double         sbTemp      READ getSbTemp      WRITE setSbTemp      NOTIFY sbTempChanged)

    Q_PROPERTY(double  velocitySound   READ getVelocitySound   WRITE setVelocitySound   NOTIFY velocitySoundChanged)
    Q_PROPERTY(double  velocityGas     READ getVelocityGas     WRITE setVelocityGas     NOTIFY velocityGasChanged)
    Q_PROPERTY(double  calculatedTemp  READ getCalculatedTemp  WRITE setCalculatedTemp  NOTIFY calculatedTempChanged)
    Q_PROPERTY(double  rsq0            READ getRsq0            WRITE setRsq0            NOTIFY rsq0Changed)
    Q_PROPERTY(double  rsq1            READ getRsq1            WRITE setRsq1            NOTIFY rsq1Changed)
    Q_PROPERTY(double  adcDelay        READ getAdcDelay        WRITE setAdcDelay        NOTIFY adcDelayChanged)
    Q_PROPERTY(double  devDelayTime0   READ getDevDelayTime0   WRITE setDevDelayTime0   NOTIFY devDelayTime0Changed)
    Q_PROPERTY(double  devDelayTime1   READ getDevDelayTime1   WRITE setDevDelayTime1   NOTIFY devDelayTime1Changed)
    Q_PROPERTY(double  deadZoneTime    READ getDeadZoneTime    WRITE setDeadZoneTime    NOTIFY deadZoneTimeChanged)
    Q_PROPERTY(double  tof0            READ getTof0            WRITE setTof0            NOTIFY tof0Changed)
    Q_PROPERTY(double  tof1            READ getTof1            WRITE setTof1            NOTIFY tof1Changed)
    Q_PROPERTY(double  tof0Marker      READ getTof0Marker      WRITE setTof0Marker      NOTIFY tof0MarkerChanged)
    Q_PROPERTY(double  tof1Marker      READ getTof1Marker      WRITE setTof1Marker      NOTIFY tof1MarkerChanged)
    Q_PROPERTY(double  velCoeff0       READ getVelCoeff0       WRITE setVelCoeff0       NOTIFY velCoeff0Changed)
    Q_PROPERTY(double  velCoeff1       READ getVelCoeff1       WRITE setVelCoeff1       NOTIFY velCoeff1Changed)

protected:
    MainScreenModel();
    ~MainScreenModel();

public:
    static MainScreenModel* getInstance();

public:
    Q_INVOKABLE double getDcpPressure();

    Q_INVOKABLE int    getGfmMode();
    Q_INVOKABLE void   setGfmMode(int mode);

public:
    QList<bool>    getUseFlag();
    QList<QString> getConName();
    QList<double>  getConValue();
    QList<QString> getConUnit();
    QList<QString> getSigName();
    QString        getDateTime();
    double         getSbTemp();

    double         getVelocitySound();
    double         getVelocityGas();
    double         getCalculatedTemp();
    double         getRsq0();
    double         getRsq1();
    double         getAdcDelay();
    double         getDevDelayTime0();
    double         getDevDelayTime1();
    double         getDeadZoneTime();
    double         getTof0();
    double         getTof1();
    double         getTof0Marker();
    double         getTof1Marker();
    double         getVelCoeff0();
    double         getVelCoeff1();

public slots:
    void setUseFlag(QList<bool> arr);
    void setConName(QList<QString> arr);
    void setConValue(QList<double> arr);
    void setConUnit(QList<QString> arr);
    void setSigName(QList<QString> arr);
    void setDateTime(QString val);
    void setSbTemp(double val);

    void setVelocitySound(double val);
    void setVelocityGas(double val);
    void setCalculatedTemp(double val);
    void setRsq0(double val);
    void setRsq1(double val);
    void setAdcDelay(double val);
    void setDevDelayTime0(double val);
    void setDevDelayTime1(double val);
    void setDeadZoneTime(double val);
    void setTof0(double val);
    void setTof1(double val);
    void setTof0Marker(double val);
    void setTof1Marker(double val);
    void setVelCoeff0(double val);
    void setVelCoeff1(double val);

signals:
    void useFlagChanged();
    void conNameChanged();
    void conValueChanged();
    void conUnitChanged();
    void sigNameChanged();
    void dateTimeChanged();
    void sbTempChanged();
    void iobTempChanged();

    void velocitySoundChanged();
    void velocityGasChanged();
    void calculatedTempChanged();
    void rsq0Changed();
    void rsq1Changed();
    void adcDelayChanged();
    void devDelayTime0Changed();
    void devDelayTime1Changed();
    void deadZoneTimeChanged();
    void tof0Changed();
    void tof1Changed();
    void tof0MarkerChanged();
    void tof1MarkerChanged();
    void velCoeff0Changed();
    void velCoeff1Changed();

private:
    std::mutex     m_lock;

    QList<bool>    m_lstUseFlag;    // gas support flag
    QList<QString> m_lstConName;
    QList<double>  m_lstConValue;
    QList<QString> m_lstConUnit;
    QList<QString> m_lstSigName;
    QString        m_strDateTime;   // it will be updated every second by WorkerThread
    double         m_fSbTemp;       // sensor board temperature

    double         m_fVelocitySound;
    double         m_fVelocityGas;
    double         m_fCalculatedTemp;
    double         m_fRsq0;
    double         m_fRsq1;
    double         m_fAdcDelay;
    double         m_fdevDelayTime0;
    double         m_fdevDelayTime1;
    double         m_fDeadZoneTime;
    double         m_fTof0;
    double         m_fTof1;
    double         m_fTof0Marker;
    double         m_fTof1Marker;
    double         m_fVelCoeff0;
    double         m_fVelCoeff1;
};

#endif // MAINSCREENMODEL_H
