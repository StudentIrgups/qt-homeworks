#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include "stopWatch.h"

QT_BEGIN_NAMESPACE
namespace Ui {
class MainWindow;
}
QT_END_NAMESPACE

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    explicit MainWindow(QWidget *parent = nullptr);
    ~MainWindow() override;

private slots:
    void onStartStopClicked();
    void clear();
public slots:

private:
    Ui::MainWindow *ui;
    stopWatch * sw;
    static QString formatHMS(qint64 msecs);
    int cycles = 0;
    qint64 lastTime = 0;
};
#endif // MAINWINDOW_H
