#include "mainwindow.h"
#include "./ui_mainwindow.h"

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow) {

    ui->setupUi(this);

    udpWorker = new UDPworker(this);
    udpWorker->InitSocket();

    connect(udpWorker, &UDPworker::sig_sendTimeToGUI, this, &MainWindow::DisplayTime);
    connect(udpWorker, &UDPworker::sig_sendData, this, &MainWindow::InboundData);

    timer = new QTimer(this);
    connect(timer, &QTimer::timeout, this, [&]{
        QDateTime dateTime = QDateTime::currentDateTime();
        QByteArray dataToSend;
        QDataStream outStr(&dataToSend, QIODevice::WriteOnly);
        outStr << dateTime;
        udpWorker->SendDatagram(dataToSend);

    });
    ui->pb_start->setVisible(false);
    ui->pb_stop->setVisible(false);
}

MainWindow::~MainWindow() {
    delete ui;
}


void MainWindow::on_pb_start_clicked() {
    timer->start(TIMER_DELAY);
}

void MainWindow::DisplayTime(QDateTime data) {
    counterPck++;
    if(counterPck % 20 == 0){
        ui->te_result->clear();
    }

    ui->te_result->append("Текущее время: " + data.toString() + ". "
                "Принято пакетов " + QString::number(counterPck));
}

void MainWindow::on_pb_stop_clicked() {
    timer->stop();
}

void MainWindow::on_pb_send_clicked() {
    QByteArray dataToSend;
    QDataStream outStr(&dataToSend, QIODevice::WriteOnly);
    outStr << ui->te_enter->toPlainText();
    udpWorker->SendDatagram(dataToSend);
}

void MainWindow::InboundData(QByteArray data) {
    QString str, addrStr;
    QDataStream in(&data, QIODevice::ReadOnly);
    in >> str >> addrStr;
    ui->te_result->append("Принято сообщение от " + addrStr + ", размер сообщения " + QString::number(str.length()) + " " + str);
}

