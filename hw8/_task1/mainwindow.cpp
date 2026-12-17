#include "mainwindow.h"
#include "./ui_mainwindow.h"

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    //Исходное состояние виджетов
    ui->setupUi(this);
    ui->lb_statusConnect->setStyleSheet("color:red");
    ui->pb_request->setEnabled(false);

    /*
     * Выделим память под необходимые объекты. Все они наследники
     * QObject, поэтому воспользуемся иерархией.
    */

    dataDb = new DbData(this);
    dataBase = new DataBase(this);
    msg = new QMessageBox(this);    

    //Установим размер вектора данных для подключения к БД
    dataForConnect.resize(NUM_DATA_FOR_CONNECT_TO_DB);
    dataForConnect[hostName] = "981757-ca08998.tmweb.ru";
    dataForConnect[dbName] = "netology_cpp";
    dataForConnect[login] = "netology_usr_cpp";
    dataForConnect[pass] = "CppNeto3";
    dataForConnect[port] = "5432";
    /*
     * Добавим БД используя стандартный драйвер PSQL и зададим имя.
    */
    dataBase->AddDataBase(POSTGRE_DRIVER, DB_NAME);

    /*
     * Устанавливаем данные для подключениея к БД.
     * Поскольку метод небольшой используем лямбда-функцию.
     */
    connect(dataDb, &DbData::sig_sendData, this, [&](QVector<QString> receivData){
        dataForConnect = receivData;
    });

    /*
     * Соединяем сигнал, который передает ответ от БД с методом, который отображает ответ в ПИ
     */
     connect(dataBase, &DataBase::sig_SendDataFromDB, this, &MainWindow::ScreenDataFromDB);

    /*
     *  Сигнал для подключения к БД
     */
    connect(dataBase, &DataBase::sig_SendStatusConnection, this, &MainWindow::ReceiveStatusConnectionToDB);
    connect(this, &MainWindow::sig_RequestToDb, dataBase, &DataBase::RequestToDB);
}

MainWindow::~MainWindow() {
    delete ui;
}

/*!
 * @brief Слот отображает форму для ввода данных подключения к БД
 */
void MainWindow::on_act_addData_triggered() {
    //Отобразим диалоговое окно. Какой метод нужно использовать?
    dataDb->show();
}

/*!
 * @brief Слот выполняет подключение к БД. И отображает ошибки.
 */
void MainWindow::on_act_connect_triggered() {
    /*
     * Обработчик кнопки у нас должен подключаться и отключаться от БД.
     * Можно привязаться к надписи лейбла статуса. Если он равен
     * "Отключено" мы осуществляем подключение, если "Подключено" то
     * отключаемся
    */

    if(ui->lb_statusConnect->text() == "Отключено"){

       ui->lb_statusConnect->setText("Подключение");
       ui->lb_statusConnect->setStyleSheet("color : black");

       auto conn = [&]{dataBase->ConnectToDataBase(dataForConnect);};
       QtConcurrent::run(conn);

    }
    else{
        dataBase->DisconnectFromDataBase(DB_NAME);
        ui->lb_statusConnect->setText("Отключено");
        ui->act_connect->setText("Подключиться");
        ui->lb_statusConnect->setStyleSheet("color:red");
        ui->pb_request->setEnabled(false);
    }
}

/*!
 * \brief Обработчик кнопки "Получить"
 */
void MainWindow::on_pb_request_clicked() {
    if (ui->cb_category->currentText() == "Все")
        emit sig_RequestToDb(request, requestAllFilms);
    else if(ui->cb_category->currentText() == "Комедия")
        emit sig_RequestToDb(request2, requestComedy);
    else if(ui->cb_category->currentText() == "Ужасы")
        emit sig_RequestToDb(request3, requestHorrors);
}

/*!
 * \brief Слот отображает значение в QTableWidget
 * \param widget
 * \param typeRequest
 */
void MainWindow::ScreenDataFromDB(QTableWidget *widget, int typeRequest) {
    int rows = widget->rowCount();
    int cols = widget->columnCount();

    ui->tb_result->setRowCount(widget->rowCount());
    ui->tb_result->setColumnCount(widget->columnCount());

    QStringList headers;
    for (int col = 0; col < cols; ++col) {
        headers << widget->horizontalHeaderItem(col)->text();
    }
    ui->tb_result->setHorizontalHeaderLabels(headers);

    for (int row = 0; row < widget->rowCount(); ++row) {
        for (int col = 0; col < widget->columnCount(); ++col) {
            QTableWidgetItem *item = widget->item(row, col);
            if (item) {
                ui->tb_result->setItem(row, col, new QTableWidgetItem(item->text()));
            }
        }
    }
    delete widget;
}
/*!
 * \brief Метод изменяет стотояние формы в зависимости от статуса подключения к БД
 * \param status
 */
void MainWindow::ReceiveStatusConnectionToDB(bool status) {
    if (status) {
        ui->act_connect->setText("Отключиться");
        ui->lb_statusConnect->setText("Подключено к БД");
        ui->lb_statusConnect->setStyleSheet("color:green");
        ui->pb_request->setEnabled(true);
    } else {
        dataBase->DisconnectFromDataBase(DB_NAME);
        msg->setIcon(QMessageBox::Critical);
        msg->setText(dataBase->GetLastError().text());
        ui->lb_statusConnect->setText("Отключено");
        ui->lb_statusConnect->setStyleSheet("color:red");
        msg->exec();
    }
}

void MainWindow::on_pb_clear_clicked() {
    ui->tb_result->setRowCount(0);
    ui->tb_result->setColumnCount(0);
    ui->tb_result->clear();
}

