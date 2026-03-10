#include "JsonModel.h"

Data::Data(QString n, QString d)
{
    name = n;
    date = d;
}
Data::Data(){}

DataModel::DataModel(){}
bool DataModel::update(const QString& key, const Data& value)
{
    bool isNew = !storage_.contains(key);
    storage_.insert(key, value);
    return isNew;
}

void DataModel::removeItem(const QString& id)
{
    storage_.remove(id);
}


QStringList DataModel::load(const QString& path)
{
    QFile file(path);
    if (!file.open(QIODevice::ReadOnly)) return {};

    QJsonDocument doc = QJsonDocument::fromJson(file.readAll());
    QJsonArray array = doc.array();

    storage_.clear();
    QStringList loadedIds;

    for (const auto& value : array) {
        QJsonObject obj = value.toObject();
        QString id = obj["id"].toString(); // Извлекаем ID из JSON
        Data d = { obj["name"].toString(), obj["date"].toString() };

        storage_.insert(id, d);
        loadedIds.append(id); // Сохраняем порядок, как в файле
    }
    return loadedIds;
}


bool DataModel::save(const QString& path, const QStringList& list)
{
    QJsonArray array;
    for(const auto& id: list)
    {
        if(storage_.contains(id))
        {
            QJsonObject obj;
            obj["id"] = id;
            obj["name"] = storage_[id].name;
            obj["date"] = storage_[id].date;
            array.append(obj);
        }
    }
    QFile file(path);
    if (!file.open(QIODevice::WriteOnly)) return false;
    file.write(QJsonDocument(array).toJson());
    return true;
}
