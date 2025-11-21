#ifndef EXAMTHREAD_H
#define EXAMTHREAD_H

#include "base/BaseThread.h"

class ExamThread : public BaseThread
{
private:
    ExamThread() {}

public:
    int startThread();

    static ExamThread* getInstance();
    static void* thread_fn(void *arg);

private:
    void worker_thread();
};

#endif // EXAMTHREAD_H
