#include <QHash>
#include <QString>
#include <QJsonArray>
#include <QJsonDocument>
#include <QJsonObject>
#include <QFile>

struct Data
{
    QString name;
    QString date;
    Data(QString, QString);
    Data();
};

class DataModel
{
public:
    DataModel();
    bool update(const QString&, const Data&);
    void removeItem(const QString&);
    QStringList load(const QString&);
    bool save(const QString&, const QStringList&);
    const QHash<QString, Data>& storage() const { return storage_; }

private:
    QHash<QString, Data> storage_;
};
