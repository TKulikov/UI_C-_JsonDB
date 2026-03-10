#ifndef DATAVIEWMODEL_H
#define DATAVIEWMODEL_H
#include <QAbstractListModel>
#include "JsonModel.h"

class DataViewModel: public QAbstractListModel
{
    Q_OBJECT

    Q_PROPERTY(QString inputId READ inputId  NOTIFY inputIdChanged)
    Q_PROPERTY(QString inputName READ inputName WRITE setInputName NOTIFY inputNameChanged)
    Q_PROPERTY(QString inputDate READ inputDate NOTIFY inputDateChanged)
    Q_PROPERTY(QString currentFilePath READ currentFilePath NOTIFY currentFilePathChanged)

public:
    int columnCount(const QModelIndex &parent = QModelIndex()) const override { return 3; }
    QVariant headerData(int section, Qt::Orientation orientation, int role = Qt::DisplayRole) const override;
    explicit DataViewModel(QObject *parent = nullptr);
    enum DataRoles { IdRole = Qt::UserRole + 1, NameRole, DateRole };
    int rowCount(const QModelIndex&) const override;
    QVariant data(const QModelIndex&, int) const override;
    QHash<int, QByteArray> roleNames() const override;


    Q_INVOKABLE void createNewEntry(); // Генерирует новый ID и ставит текущую дату
    Q_INVOKABLE void commitEntry();    // Сохраняет подготовленные данные в список
    Q_INVOKABLE void removeAt(int row);
    Q_INVOKABLE void load(const QString&);
    Q_INVOKABLE void save();



    QString inputId() const;
    QString inputName() const;
    QString inputDate() const;
    QString currentFilePath() const;

    void setInputName(const QString&);

signals:
    void currentFilePathChanged();
    void inputIdChanged();
    void inputNameChanged();
    void inputDateChanged();

private:
    QString m_currentFilePath_;
    DataModel m_sourceModel_;
    QStringList m_keys_;

    // Временные поля для "черновика" новой записи
    QString m_inputId_;
    QString m_inputName_;
    QString m_inputDate_;

};

#endif // DATAVIEWMODEL_H
