#include "widget.h"
#include <QFuture>

Widget::Widget(QWidget *parent)
    : QWidget(parent)
{

    pathToCfg = QFileDialog::getOpenFileName(nullptr,"open",0,"*.config");

    QGridLayout *gLayout = new QGridLayout(parent);
    textEdit = new CodeEditor();
    textEdit->setEnabled(0);
    btnOpen = new QPushButton("Open cfg");
    connect(btnOpen, &QPushButton::clicked,
            this, &Widget::slotOpenCfg);
    btnOpen->setEnabled(1);
    btnSave = new QPushButton("Save cfg");
    connect(btnSave, &QPushButton::clicked,
            this, &Widget::slotSaveCfg);
    btnSave->setEnabled(0);
    btnRunServer = new QPushButton("Run server");
    connect(btnRunServer, &QPushButton::clicked,
            this,&Widget::slotRunServer);
    btnStopServer = new QPushButton("Stop server");
    btnOpen->setEnabled(1);
    connect(btnStopServer, &QPushButton::clicked,
            this, [=]()->void{
//        m_bServerStatus = false;
        emit signalSendData("Server stoped");
        btnOpen->setEnabled(1);
        btnRunServer->setEnabled(1);
        btnStopServer->setEnabled(0);
    });
    btnStopServer->setEnabled(0);
    gLayout->addWidget(textEdit,1,1,1,4);
    gLayout->addWidget(btnOpen,2,1);
    gLayout->addWidget(btnSave,2,2);
    gLayout->addWidget(btnRunServer,2,3);
    gLayout->addWidget(btnStopServer,2,4);
    setLayout(gLayout);
    this->resize(1000,600);
}

Widget::~Widget()
{
}

void Widget::slotOpenCfg()
{
    QFile file(pathToCfg);
    if(!file.open(QIODevice::ReadOnly)){
        QMessageBox *msgBox = new QMessageBox();
        msgBox->setText("Error");
        msgBox->exec();
        return;
    }
    textEdit->setPlainText(file.readAll());
    file.close();
    textEdit->setEnabled(1);
    btnOpen->setEnabled(0);
    btnSave->setEnabled(1);
    btnRunServer->setEnabled(0);
}

void Widget::slotSaveCfg()
{
    QFile file(pathToCfg);
    file.open(QIODevice::WriteOnly);
    QByteArray data = textEdit->toPlainText().toLocal8Bit();
    file.write(data);
    textEdit->setPlainText("");
    file.close();
    textEdit->setEnabled(0);
    btnOpen->setEnabled(1);
    btnSave->setEnabled(0);
    btnRunServer->setEnabled(1);
}
/*
QVector<Tag> deserialize(QString in,QByteArray raw,QJSEngine *engine)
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

QString getRandomString()
{
   const QString possibleCharacters("ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789");
   const int randomStringLength = 6;

   QString randomString;
   for(int i=0; i<randomStringLength; ++i)
   {
       int index = rand() % possibleCharacters.length();
       QChar nextChar = possibleCharacters.at(index);
       randomString.append(nextChar);
   }
   return randomString;
}
*/

void Widget::slotRunServer()
{
    btnOpen->setEnabled(0);
    btnRunServer->setEnabled(0);
    btnStopServer->setEnabled(1);
//    m_bServerStatus = true;

    QFile file(pathToCfg);
    file.open(QIODevice::ReadOnly);
    QString out = file.readAll();
    file.close();
    emit signalServerStart(out);
//    emit signalSendData("Server started");
//    while(m_bServerStatus){
//        //data generation
//        QByteArray raw;
//        QDataStream in(&raw,QIODevice::WriteOnly);
//        int intValue = rand() % 100000;
//        float floatValue = 1 + static_cast <float> (rand()) /( static_cast <float> (RAND_MAX/(100-1)));
//        bool boolValue = rand() > (RAND_MAX / 2);
//        QString stringValue = getRandomString();

//        in << QString("n1") << QString("int") << intValue/* int(1)*/
//           << QString("n2") << QString("float") << floatValue /*float(3.14)*/
//           << QString("n3") << QString("string") << stringValue /*QString("qwe")*/
//           << QString("n4") << QString("bool") << boolValue /*bool(1)*/;

//        TagList = deserialize(out,raw,engine);

//        //send data
//        foreach(Tag item,TagList){
//            QString data = "\nname:\t" + item.getName() + "\ndata:\t" + item.rawHandling(engine);
//            //item.print();
//            emit signalSendData(data);
//        }
//    }
}
