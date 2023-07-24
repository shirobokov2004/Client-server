#include "widget.h"
#include "tcpconn.h"
#include "client.h"

#include <QApplication>
#include <QJSEngine>
#include <QJSValue>

QVector<tag> ObjectFromString(const QString& in)
{

    QVector<tag> list;
    QJsonObject obj;
    QJsonArray arr;
    QJsonDocument doc = QJsonDocument::fromJson(in.toUtf8());

    // check validity of the document
    if(doc.isNull())
    {
        qDebug() << "Invalid JSON...\n" << in;
        return list;
    }
    arr = doc.array();

    foreach(QJsonValue item, arr){
        obj = item.toObject();

        QString name = obj["name"].toString();
        QString alias = obj["alias"].toString();
        int raw = obj["raw"].toInt();
        QString type = obj["type"].toString();
        QJSValue script = QJSValue(obj["script"].toString());

        list.append(tag(name,raw,script,alias,type));
    }
    foreach(tag item,list){
        item.print();
    }
    return list;
}

template<typename T>
auto Handling(T raw,QJSValue script) ->decltype (script)
{
    QJSEngine engine;
    engine.globalObject().setProperty("raw",raw);
    return engine.evaluate(script.toString()).call().toString();
}

int main(int argc, char *argv[])
{
    QApplication a(argc, argv);

    QString path = QFileDialog::getOpenFileName(nullptr,"Open",0,"*.config");
    QFile file(path);
    file.open(QIODevice::ReadOnly);
    QString out = file.readAll();
    file.close();
    QVector<tag> g_tagList;
    g_tagList = ObjectFromString(out);

    foreach(tag item,g_tagList){
        qDebug()<<Handling(item.getRaw(),item.getScript()).toString();
    }

//    QString type = "int";
//    QJSValue scr = "(()=>{var a = 10;var b = 20;return raw+a+b;})";
//    int raw = 123;
//    scr = Handling(raw,scr);
//    qDebug()<< scr.toString();

//    if(type == "int"){
//        int res = scr.toInt();
//        qDebug()<<res;
//    }else if(type == "float"){
//        double res = scr.toNumber();
//        qDebug()<<res;
//    }else if(type == "string"){
//        QString res = scr.toString();
//        qDebug()<<res;
//    }else{
//        bool res = scr.toBool();
//        qDebug()<<res;
//    }

//    TCPconn *server = new TCPconn(2323);
//    client *cl = new client("localhost",2323);
//    cl->show();
//    Widget w;
//    w.show();
    return 0;
    return a.exec();
}
