#include "myclass.h"

MyClass::MyClass(QObject *parent)
    : QObject{parent}
{
    m_pEngine = new QJSEngine();
    m_bFlag = true;
}

QString MyClass::getRandomString(int lenght)
{
    const QString possibleCharacters("ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789");

    QString randomString;
    for(int i=0; i<lenght; ++i)
    {
        int index = rand() % possibleCharacters.length();
        QChar nextChar = possibleCharacters.at(index);
        randomString.append(nextChar);
    }
    return randomString;
}

QVector<Tag> MyClass::deSerialize(QString in,QByteArray raw,QJSEngine *engine)
{
    QVector<Tag> list;
    QJsonDocument doc = QJsonDocument::fromJson(in.toUtf8());

    if(doc.isNull())
    {
        qDebug() << "Invalid JSON...\n" << in;
        return list;
    }

    QJsonArray arr = doc.array();
    foreach(QJsonValue item, arr){
        QJsonObject obj = item.toObject();
        QString name = obj["name"].toString();
        QJSValue script = QJSValue(obj["script"].toString());
        list.append(Tag());
        list.last().setName(name);
        list.last().setScript(script);
    }

    QDataStream out(&raw, QIODevice::ReadOnly);
    while(!out.atEnd()){
        QString name;
        QString type;
        QVariant raw;
        QJSValue jsvar;
        out >> name >> type;

        if(type == "int"){
            int var;
            out >> var;
            raw = var;
            jsvar = var;
        }else if(type == "float"){
            float var;
            out >> var;
            raw = var;
            jsvar = var;
        }else if(type == "string"){
            QString var;
            out >> var;
            raw = var;
            jsvar = var;
        }else if(type == "bool"){
            bool var;
            out >> var;
            raw = var;
            jsvar = var;
        }

        for(int i = 0;i<list.length();i++){
            if(list[i].getName() == name){
                list[i].setRaw(raw);
                list[i].setType(type);
                engine->globalObject().setProperty(name,jsvar);
                //item.print();
                break;
            }
        }
    }
    return list;
}

QByteArray MyClass::generateData()
{
    QByteArray raw;
    QDataStream in(&raw,QIODevice::WriteOnly);
    int intValue = rand() % 100000;
    float floatValue = 1 + static_cast <float> (rand()) /( static_cast <float> (RAND_MAX/(100-1)));
    bool boolValue = rand() > (RAND_MAX / 2);
    QString stringValue = getRandomString(6);

    in << QString("n1") << QString("int") << intValue/* int(1)*/
       << QString("n2") << QString("float") << floatValue /*float(3.14)*/
       << QString("n3") << QString("string") << stringValue /*QString("qwe")*/
       << QString("n4") << QString("bool") << boolValue /*bool(1)*/;
    return raw;
}

void MyClass::sendData(QString JSONString)
{
    int i = 0;
    qDebug()<<i++;
    while(m_bFlag){
        QByteArray raw = generateData();

        m_TagList = deSerialize(JSONString,raw,m_pEngine);

        //send data
        foreach(Tag item,m_TagList){
            QString data = "\nname:\t" + item.getName() + "\ndata:\t" + item.rawHandling(m_pEngine);
            //item.print();
            emit signalSendData(data);
        }
        QThread::sleep(5);
    }
}
