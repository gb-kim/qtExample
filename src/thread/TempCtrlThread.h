#ifndef TEMPCTRLTHREAD_H
#define TEMPCTRLTHREAD_H

#include "base/BaseThread.h"

class TempCtrlThread : public BaseThread
{
private:
    TempCtrlThread() {}

public:
    int startThread();

    static TempCtrlThread* getInstance();
    static void* thread_fn(void *arg);

private:
    void worker_thread();
};

#endif // TEMPCTRLTHREAD_H
