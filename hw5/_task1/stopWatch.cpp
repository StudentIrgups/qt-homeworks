#include "stopWatch.h"

stopWatch::stopWatch(QObject * parent) : QObject(parent){
    qtim = new QTimer(this);
    qtim->setInterval(100); //0,1 second
    qtim->setTimerType(Qt::PreciseTimer);
    connect(qtim, &QTimer::timeout, this, &stopWatch::onTimeout);
}

void stopWatch::start() {
    if (qtim->isActive())
        return;
    accumuleted = 0;
    elapsed.start();
    qtim->start();
}

void stopWatch::onTimeout(){
    qint64 total = accumuleted + elapsed.elapsed();
    emit sig_timeChanged(total);
}


bool stopWatch::isRunning() const {
    return qtim->isActive();
}

void stopWatch::stop() {
    if (!qtim->isActive())
        return;
    accumuleted += elapsed.elapsed();
    qtim->stop();
}

void stopWatch::reset() {
    accumuleted = 0;
    elapsed.start();
    emit sig_timeChanged(0);
}

qint64 stopWatch::get_accumulated(){
    if (isRunning())
        return accumuleted + elapsed.elapsed();
    return accumuleted;
}