#include "ResponseTimeModel.h"
#include "dw_features.h"
#include "dw_types.h"
//#include "cfgmgr/CfgMgr.h"
#include "util/TimeUtil.h"
#include "util/MiscUtil.h"
#include <QDebug>
#include <time.h>

ResponseTimeModel::ResponseTimeModel()
{
}

ResponseTimeModel::~ResponseTimeModel()
{
}

ResponseTimeModel* ResponseTimeModel::getInstance()
{
    static ResponseTimeModel  obj;
    return &obj;
}

///////////////////////////////////////////////////////
// invokable functions
///////////////////////////////////////////////////////
int ResponseTimeModel::getResponseTime()
{
    //return CFG_EQUIP->GetResponseTime();
    return 1;
}

void ResponseTimeModel::updateResponseTime(int responseTime)
{
    //CFG_EQUIP->SetResponseTime(responseTime);
    DW_UNUSED(responseTime);
}

///////////////////////////////////////////////////////
// getter functions
///////////////////////////////////////////////////////

///////////////////////////////////////////////////////
// setter functions
///////////////////////////////////////////////////////
