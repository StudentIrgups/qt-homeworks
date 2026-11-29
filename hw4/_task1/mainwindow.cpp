#include "mainwindow.h"
#include "./ui_mainwindow.h"

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);
    ui->comboBox->addItem("first");
    ui->comboBox->addItem("second");
    ui->comboBox->addItem("third");

    // auto *timer = new QTimer(this);
    // connect(timer, &QTimer::timeout, this, [this, timer]() {
    //     static int progress = 0;
    //     ui->progressBar->setValue(++progress);
    //     if (progress >= 100) timer->stop();
    // });
    // timer->start(1000);
}

MainWindow::~MainWindow()
{
    delete ui;
}

void MainWindow::on_pushButton_toggled(bool checked)
{

}


void MainWindow::on_pushButton_clicked()
{
    progress += 10;
    progress %= 100;
    ui->progressBar->setValue(progress);
}

