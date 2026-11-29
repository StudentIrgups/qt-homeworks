#ifndef STOPWATCH_H
#define STOPWATCH_H

#include <qobject.h>
#include <QTimer>
#include <QElapsedTimer>

class stopWatch : public QObject {
    Q_OBJECT
    public:
       explicit stopWatch(QObject *parent = nullptr);
       bool isRunning() const;
       void start();
       void stop();
       void reset();
       qint64 get_accumulated();

    protected:
    private:
        QTimer *qtim;
        QElapsedTimer elapsed;
        qint64 accumuleted = 0;
    signals:
        void sig_timeChanged(qint64 msecs);
        void sig_reset();
    private slots:
        void onTimeout();
};
#endif // STOPWATCH_H