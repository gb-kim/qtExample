#include <QtWidgets/QApplication>
#include <QQmlApplicationEngine>
#include <QQmlContext>
#include <QDebug>

#include <unistd.h>
#include "dw_features.h"
#include "GlobalVariable.h"

#include "thread/IFaceSingleton.h"
#include "thread/WorkerThread.h"
#include "thread/RS485MasterThread.h"
#include "thread/GasFlowMeterThread.h"
#include "thread/TempCtrlThread.h"
#include "thread/ExamThread.h"

#include "util/BackTrace.h"
#include "util/FileUtil.h"
#include "util/LogUtil.h"
#include "util/StrUtil.h"
#include "util/MiscUtil.h"

#include <QFontDatabase>
#include "menu/MainScreenModel.h"
#include "menu/MainChartModel.h"
#include "menu/CommonModel.h"
#include "menu/setting/MeasuringRangeModel.h"
#include "menu/setting/ResponseTimeModel.h"
#include "menu/sys_info/VersionModel.h"
#include "menu/sys_info/ScreenCaptureModel.h"
#include "menu/sys_info/FpgaUpdateModel.h"


static void init_font(QGuiApplication *app)
{
    //const std::string  fontFilePath = app->applicationDirPath().toStdString() + "/malgun.ttf";
    const std::string  fontFilePath = app->applicationDirPath().toStdString() + "/NanumGothicCoding.ttf";
    if (dutil::IsFileExist(fontFilePath))
    {
        int id = QFontDatabase::addApplicationFont(fontFilePath.c_str());
        QString family = QFontDatabase::applicationFontFamilies(id).at(0);
        //qDebug() << Q_FUNC_INFO << __LINE__ << family;
        qDebug() << "Font Name:" << family;
        app->setFont(QFont(family));
    }
}

static void init_qml_context(QQmlContext *ctx)
{
    // global
    ctx->setContextProperty("certifiedVersion", CERTIFIED_VERSION);
    ctx->setContextProperty("programVersion", PROGRAM_VERSION);
    ctx->setContextProperty("modelName", PROGRAM_NAME);

    ctx->setContextProperty("gasCH0", dwtype::GAS_FL1);
    ctx->setContextProperty("gasCH1", dwtype::GAS_O2b);
    ctx->setContextProperty("gasTypeMax", dwtype::GAS_TYPE_MAX);

    ctx->setContextProperty("AI_CH_MAX", dwtype::AI_CH_MAX);
    ctx->setContextProperty("AO_CH_MAX", dwtype::AO_CH_MAX);
    ctx->setContextProperty("DI_CH_MAX", dwtype::DI_CH_MAX);
    ctx->setContextProperty("DO_CH_MAX", dwtype::DO_CH_MAX);
    ctx->setContextProperty("DLOOP_CH_MAX", dwtype::DLOOP_CH_MAX);

    // main
    ctx->setContextProperty("mainScreenModel", MainScreenModel::getInstance());
    ctx->setContextProperty("mainChartModel", MainChartModel::getInstance());
    ctx->setContextProperty("commonModel", CommonModel::getInstance());

    // alarm

    // calibration

    // diag

    // setting
    ctx->setContextProperty("measuringRangeModel", MeasuringRangeModel::getInstance());
    ctx->setContextProperty("responseTimeModel", ResponseTimeModel::getInstance());


    // sys_info
    ctx->setContextProperty("versionModel", VersionModel::getInstance());
    ctx->setContextProperty("screenCaptureModel", ScreenCaptureModel::getInstance());
    ctx->setContextProperty("fpgaUpdateModel", FpgaUpdateModel::getInstance());

    // factory

    return;
}

static int dw_init_app()
{
#if (0)
    // DBC Dump Test Code
    CDBC::GetInstance()->Load();
    CDBC::GetInstance()->DumpDbcData(0, "./dbc_dump.csv");
#endif

#if (1)
    unlink("/app/tec.cfg"); // temporary code (will be removed...)
#endif

    GVAR->SetAppStartTime(static_cast<uint32_t>(time(nullptr)));

    dutil::CreateDir(DW_LOG_FILE_DIR);

    LOG_DBG1("");
    LOG_EVENT("");
    LOG_DBG1("===== %s START (pid: %d =====", PROGRAM_NAME, getpid());
    LOG_EVENT("===== %s START (pid: %d) =====", PROGRAM_NAME, getpid());
    DPRINTF("===== %s START (pid: %d) =====\r\n", PROGRAM_NAME, getpid());

    // init config manager
//    if (dutil::IsFileExist(JSON_CFG_FILE_PATH))
//    {
//        CFG_LOAD();
//    }
//    else
//    {
//        CFG_LOAD();

//        // initialize gas config for specific model
//        CFG_GAS[dwtype::GAS_FL1]->SetMeasuringRangeMax(20.0);
//        CFG_GAS[dwtype::GAS_FL1]->SetWarningRangeMax(20.0);
//    }


    return 0;
}

static int dw_start_threads()
{
    IFaceSingleton::getInstance<RS485MasterThread>()->startThread();
    IFaceSingleton::getInstance<GasFlowMeterThread>()->startThread();
    IFaceSingleton::getInstance<TempCtrlThread>()->startThread();
    IFaceSingleton::getInstance<ExamThread>()->startThread();

    usleep(1000 * 100); // wait for 100ms
    IFaceSingleton::getInstance<WorkerThread>()->startThread();

    return 0;
}

int main(int argc, char *argv[])
{
    //dutil::InstallSigFaultHandler();

    // initialize random number generator
    std::srand(static_cast<unsigned int>(std::time(nullptr)));

    dw_init_app();

    qputenv("QT_IM_MODULE", QByteArray("qtvirtualkeyboard"));


    //qmlRegisterType<MainScreenModel>("mainScreenModel", 1, 0, "MainScreenModel");
    //qmlRegisterType<CommonModel>("commonModel", 1, 0, "CommonModel");
    //qmlRegisterType<DbcCommModel>("dbcCommModel", 1, 0, "DbcCommModel");


    QCoreApplication::setAttribute(Qt::AA_EnableHighDpiScaling);

    //QGuiApplication app(argc, argv);
    QApplication app(argc, argv);

    qDebug("main thread handle: %p", static_cast<void*>(app.thread()));

    QQmlApplicationEngine engine;
    QQmlContext *pRootCtx = engine.rootContext();


    init_font(&app);
    init_qml_context(pRootCtx);


    const QUrl url(QStringLiteral("qrc:/qml/main.qml"));
    QObject::connect(&engine, &QQmlApplicationEngine::objectCreated,
                     &app, [url](QObject *obj, const QUrl &objUrl) {
        if (!obj && url == objUrl)
            QCoreApplication::exit(-1);
    }, Qt::QueuedConnection);
    engine.load(url);


    dw_start_threads();


    return app.exec();
}
