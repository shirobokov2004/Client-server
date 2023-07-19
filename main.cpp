#include "widget.h"

#include <QApplication>

QVector<tag> ObjectFromString(const QString& in)
{
    QVector<tag> list;
    QJsonObject obj;
    QJsonArray arr;
    QJsonDocument doc = QJsonDocument::fromJson(in.toUtf8());

    // check validity of the document
    if(doc.isNull())
    {
        qDebug() << "Invalid JSON...\n" << in << endl;
        return list;
    }
    arr = doc.array();

    foreach(QJsonValue item, arr){
        obj = item.toObject();

        QString name = obj["name"].toString();
        QString alias = obj["alias"].toString();
        int raw = obj["raw"].toInt();
        QString type = obj["type"].toString();
        QJSValue script = QJSValue(obj["JScript"].toString());

        list.append(tag(name,raw,script,alias,type));
    }
    foreach(tag item,list){
        item.print();
    }
    return list;
}

int main(int argc, char *argv[])
{
    QApplication a(argc, argv);
    QString path = QFileDialog::getOpenFileName(nullptr,"Open",0,"*.config");
    QFile file(path);
    file.open(QIODevice::ReadOnly);
    QString out = file.readAll();
    file.close();
    ObjectFromString(out);
    Widget w;
    w.show();
    return a.exec();
}
