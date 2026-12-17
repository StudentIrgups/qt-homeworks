#ifndef SQLTABLEMODEL_H
#define SQLTABLEMODEL_H
#include <QtSql/QSqlTableModel>
class MySqlTableModel : public QSqlTableModel {
public:
    using QSqlTableModel::QSqlTableModel;
    using QSqlTableModel::setQuery;
};
#endif // SQLTABLEMODEL_H
