#ifndef VERSIONMODEL_H
#define VERSIONMODEL_H

#include <mutex>
#include <QObject>
#include "dw_types.h"

class VersionModel : public QObject
{
    Q_OBJECT

protected:
    VersionModel();
    ~VersionModel();

public:
    static VersionModel* getInstance();

//public:

//public:

//private slots:

//signals:

private:
    std::mutex      m_lock;

};

#endif // VERSIONMODEL_H
