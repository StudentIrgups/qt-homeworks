#include "mainwindow.h"
#include "./ui_mainwindow.h"

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
    , sw(new stopWatch(this))
    , cycles(0)
    , lastTime(0)
{
    ui->setupUi(this);
    ui->l_time->setText(formatHMS(0));   // "00:00:00"

    connect(sw, &stopWatch::sig_timeChanged, this, [this](qint64 msecs) {
        ui->l_time->setText(formatHMS(msecs));
    });
    connect(ui->pb_startStop, &QPushButton::clicked, this, &MainWindow::onStartStopClicked);
    connect(ui->pb_clear, &QPushButton::clicked, sw, &stopWatch::reset);
    connect(ui->pb_clear, &QPushButton::clicked, this, &MainWindow::clear);
    connect(ui->pb_cycle, &QPushButton::clicked, this, [this](){
        qint64 now = this->sw->get_accumulated() / 1000;
        ui->lw_times->addItem(
        QString("Круг %1, время: %2 сек")
            .arg(++this->cycles)
            .arg(now - lastTime)
        );
        lastTime = now;
    });
}

MainWindow::~MainWindow()
{
    delete ui;
}

QString MainWindow::formatHMS(qint64 msecs) {
    const qint64 totalSec = msecs / 1000;
    const int h = int(totalSec / 3600);
    const int m = int((totalSec / 60) % 60);
    const int s = int(totalSec % 60);
    return QString("%1:%2:%3")
        .arg(h, 2, 10, QChar('0'))
        .arg(m, 2, 10, QChar('0'))
        .arg(s, 2, 10, QChar('0'));
}


void MainWindow::onStartStopClicked()
{
    if (!sw->isRunning()) {
        sw->start();
        ui->pb_startStop->setText("Стоп");
    } else {
        sw->stop();
        ui->pb_startStop->setText("Старт");
    }
}

void MainWindow::clear() {
    cycles = 0;
    lastTime = 0;
    ui->lw_times->clear();
}