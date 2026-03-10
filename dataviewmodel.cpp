#include "dataviewmodel.h"
#include <QUuid>
#include <QDateTime>
#include <QDebug>
#include <QUrl>
#include <QCoreApplication>

DataViewModel::DataViewModel(QObject *parent)
    : QAbstractListModel(parent)
{
    // При закрытии приложения автоматически вызываем сохранение
    connect(qApp, &QCoreApplication::aboutToQuit, this, &DataViewModel::save);
}

// --- Методы QAbstractListModel ---

int DataViewModel::rowCount(const QModelIndex &parent) const
{
    if (parent.isValid()) return 0;
    return m_keys_.count();
}

QVariant DataViewModel::data(const QModelIndex &index, int role) const
{
    if (!index.isValid() || index.row() >= m_keys_.count())
    {
        qDebug()<<"invalid index "<<index;
        return QVariant();
    }


    const QString &id = m_keys_.at(index.row());
    const auto &storage = m_sourceModel_.storage();

    if (!storage.contains(id))
    {
        qDebug()<<"storage не содержит id: "<<id;
        return QVariant();
    }

    const Data &item = storage.value(id);

    if (role == Qt::DisplayRole)
    {
        switch (index.column())
        {
        case 0: return id;
        case 1: return item.name;
        case 2: return item.date;
        }
    }

    switch (role)
    {
    case IdRole:   return id;
    case NameRole: return item.name;
    case DateRole: return item.date;
    }
    return QVariant();
}

QHash<int, QByteArray> DataViewModel::roleNames() const
{
    QHash<int, QByteArray> roles;
    roles[IdRole] = "id";
    roles[NameRole] = "name";
    roles[DateRole] = "date";
    return roles;
}

// --- Команды (Q_INVOKABLE) ---

void DataViewModel::load(const QString &filePath)
{
    // Очищаем путь от префикса file:// (актуально для Linux/Windows Dialogs)
    QString cleanPath = QUrl(filePath).isLocalFile()
                            ? QUrl(filePath).toLocalFile()
                            : filePath;

    if (cleanPath.isEmpty()) return;

    // Сообщаем View о полной смене данных
    beginResetModel();

    m_currentFilePath_ = cleanPath;
    m_keys_ = m_sourceModel_.load(m_currentFilePath_);

    endResetModel();

    qDebug() << "Загружено записей:" << m_keys_.count() << "из файла:" << m_currentFilePath_;
    emit currentFilePathChanged();
}

void DataViewModel::save()
{
    if (m_currentFilePath_.isEmpty())
    {
        qDebug() << "Путь для сохранения не задан. Файл не выбран.";
        return;
    }

    if (m_sourceModel_.save(m_currentFilePath_, m_keys_))
    {
        qDebug() << "Данные успешно сохранены в:" << m_currentFilePath_;
    }
    else
    {
        qDebug() << "Ошибка при сохранении в:" << m_currentFilePath_;
    }
}

void DataViewModel::createNewEntry()
{
    // Генерация короткого уникального ID (8 символов)
    m_inputId_ = QUuid::createUuid().toString(QUuid::WithoutBraces).left(8);

    // Автоматическая дата
    m_inputDate_ = QDateTime::currentDateTime().toString("dd.MM.yyyy HH:mm");

    // Очистка поля имени для ввода
    m_inputName_ = "";

    // Уведомляем QML об обновлении "черновика"
    emit inputIdChanged();
    emit inputDateChanged();
    emit inputNameChanged();
}

QVariant DataViewModel::headerData(int section, Qt::Orientation orientation, int role) const
{
    if (orientation == Qt::Horizontal && role == Qt::DisplayRole)
    {
        switch (section)
        {
        case 0: return "ID";
        case 1: return "Имя";
        case 2: return "Дата";
        }
    }
    return QVariant();
}


void DataViewModel::commitEntry()
{
    if (m_inputId_.isEmpty() || m_inputName_.trimmed().isEmpty()) {
        qDebug() << "Попытка добавить пустую запись отклонена";
        return;
    }

    Data newData { m_inputName_, m_inputDate_ };

    // Если ID уже есть в списке — это обновление, если нет — вставка новой строки
    if (m_keys_.contains(m_inputId_))
    {
        m_sourceModel_.update(m_inputId_, newData);
        int row = m_keys_.indexOf(m_inputId_);
        emit dataChanged(index(row), index(row));
    }
    else
    {
        // Добавляем в конец таблицы
        beginInsertRows(QModelIndex(), m_keys_.count(), m_keys_.count());

        m_sourceModel_.update(m_inputId_, newData);
        m_keys_.append(m_inputId_);

        endInsertRows();
    }

    // Очищаем ID, чтобы нельзя было случайно нажать "Сохранить" дважды для одной записи
    m_inputId_ = "";
    emit inputIdChanged();
}

void DataViewModel::removeAt(int row)
{
    if (row < 0 || row >= m_keys_.count()) return;

    beginRemoveRows(QModelIndex(), row, row);

    QString idToRemove = m_keys_.takeAt(row); // Удаляем из списка порядка
    m_sourceModel_.removeItem(idToRemove);   // Удаляем из хранилища (Hash)

    endRemoveRows();
}

// --- Геттеры и Сеттеры для Q_PROPERTY ---

QString DataViewModel::inputId() const { return m_inputId_; }
QString DataViewModel::inputName() const { return m_inputName_; }
QString DataViewModel::inputDate() const { return m_inputDate_; }
QString DataViewModel::currentFilePath() const {return m_currentFilePath_;}

void DataViewModel::setInputName(const QString &name)
{
    if (m_inputName_ != name) {
        m_inputName_ = name;
        emit inputNameChanged();
    }
}
