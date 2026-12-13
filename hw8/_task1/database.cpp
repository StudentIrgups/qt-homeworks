#include "database.h"

DataBase::DataBase(QObject *parent)
    : QObject{parent}
{
    dataBase = new QSqlDatabase();
}

DataBase::~DataBase()
{
    delete dataBase;
}

/*!
 * \brief Метод добавляет БД к экземпляру класса QSqlDataBase
 * \param driver драйвер БД
 * \param nameDB имя БД (Если отсутствует Qt задает имя по умолчанию)
 */
void DataBase::AddDataBase(QString driver, QString nameDB)
{
    *dataBase = QSqlDatabase::addDatabase(driver, nameDB);
}

/*!
 * \brief Метод подключается к БД
 * \param для удобства передаем контейнер с данными необходимыми для подключения
 * \return возвращает тип ошибки
 */
void DataBase::ConnectToDataBase(QVector<QString> data)
{
    dataBase->setHostName(data[hostName]);
    dataBase->setDatabaseName(data[dbName]);
    dataBase->setUserName(data[login]);
    dataBase->setPassword(data[pass]);
    dataBase->setPort(data[port].toInt());

    bool status;
    status = dataBase->open( );
    emit sig_SendStatusConnection(status);
}
/*!
 * \brief Метод производит отключение от БД
 * \param Имя БД
 */
void DataBase::DisconnectFromDataBase(QString nameDb) {
    *dataBase = QSqlDatabase::database(nameDb);
    dataBase->close();
}
/*!
 * \brief Метод формирует запрос к БД.
 * \param request - SQL запрос
 * \return
 */
void DataBase::RequestToDB(QString request, requestType typeR) {
    QTableWidget *table = new QTableWidget();
    if (typeR == requestAllFilms) {
        query = new QSqlQueryModel();
        query->setQuery(request, *dataBase);
        query->setHeaderData(0, Qt::Horizontal, tr("title"));
        query->setHeaderData(1, Qt::Horizontal, tr("release_year"));

        table->setColumnCount(query->columnCount());
        table->setHorizontalHeaderLabels({"Название","Год выпуска"});
        table->setRowCount(query->rowCount());

        for (int row = 0; row < query->rowCount(); ++row) {
            for (int col = 0; col < query->columnCount(); ++col) {
                QString text = query->data(query->index(row,col)).toString();
                table->setItem(row, col, new QTableWidgetItem(text));
            }
        }
        table->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
        table->setEditTriggers(QAbstractItemView::NoEditTriggers);
        delete query;
    } else {
        model = new QSqlTableModel();
        model->setQuery(request, *dataBase);
        model->select();
        model->setHeaderData(0, Qt::Horizontal, tr("title"));
        model->setHeaderData(1, Qt::Horizontal, tr("release_year"));

        table->setColumnCount(model->columnCount());
        table->setHorizontalHeaderLabels({"Название","Год выпуска"});
        table->setRowCount(model->rowCount());

        for (int row = 0; row < model->rowCount(); ++row) {
            for (int col = 0; col < model->columnCount(); ++col) {
                QString text = model->data(model->index(row,col)).toString();
                table->setItem(row, col, new QTableWidgetItem(text));
            }
        }
        table->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
        table->setEditTriggers(QAbstractItemView::NoEditTriggers);

        delete model;
    }
    emit sig_SendDataFromDB(table, typeR);
}
/*!
 * @brief Метод возвращает последнюю ошибку БД
 */
QSqlError DataBase::GetLastError() {
    return dataBase->lastError();
}
