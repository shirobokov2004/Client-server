#include "widget.h"
Widget::Widget(QWidget *parent)
    : QWidget(parent)
{
    pathToCfg = QFileDialog::getOpenFileName(nullptr,"open",0,"*.config");

    QGridLayout *gLayout = new QGridLayout(parent);
    textEdit = new CodeEditor();
    textEdit->setEnabled(0);
    QPushButton *btnOpen = new QPushButton("Open cfg");
    connect(btnOpen, &QPushButton::clicked,
            this, &Widget::slotOpenCfg);
    QPushButton *btnSave = new QPushButton("Save cfg");
    connect(btnSave, &QPushButton::clicked,
            this, &Widget::slotSaveCfg);
    QPushButton *btnRunServer = new QPushButton("Run server");
    connect(btnRunServer, &QPushButton::clicked,
            this,&Widget::slotRunServer);
    QPushButton *btnStopServer = new QPushButton("Stop server");
    connect(btnStopServer, &QPushButton::clicked,
            this, [=]()->void{m_bServerStatus = false; emit signalSendData("Server stoped");});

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
}

QVector<Tag> deserialize(const QString& in,QByteArray raw)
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
        out >> name >> type;
        if(type == "int"){
            int var;
            out >> var;
            raw = var;
        }else if(type == "float"){
            float var;
            out >> var;
            raw = var;
        }else if(type == "string"){
            QString var;
            out >> var;
            raw = var;
        }else if(type == "bool"){
            bool var;
            out >> var;
            raw = var;
        }
        for(int i = 0;i<list.length();i++){
            if(list[i].getName() == name){
                list[i].setRaw(raw);
                list[i].setType(type);
                //item.print();
                break;
            }
        }
    }
    return list;
}

QString getRandomString()
{
   const QString possibleCharacters("ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789АБВГДЕЁЖЗИЙКЛМНОПРСТУФХЦЧШЩЪЫЬЭЮЯабвгдеёжзийклмнопрстуфхцчшщъыьэюя");
   const int randomStringLength = 6;

   QString randomString;
   for(int i=0; i<randomStringLength; ++i)
   {
       int index = qrand() % possibleCharacters.length();
       QChar nextChar = possibleCharacters.at(index);
       randomString.append(nextChar);
   }
   return randomString;
}

void Widget::slotRunServer()
{
    m_bServerStatus = true;

    QFile file(pathToCfg);
    file.open(QIODevice::ReadOnly);
    QString out = file.readAll();
    file.close();

    emit signalSendData("Server started");
    QtConcurrent::run([=](){
        while(m_bServerStatus){
            //data generation
            QByteArray raw;
            QDataStream in(&raw,QIODevice::WriteOnly);
            int intValue = QRandomGenerator::global()->generate();
            float floatValue = 1 + static_cast <float> (rand()) /( static_cast <float> (RAND_MAX/(100-1)));
            QString stringValue = getRandomString();

            in << QString("n1") << QString("int") << intValue
               << QString("n2") << QString("float") << floatValue
               << QString("n3") << QString("string") << stringValue
               << QString("n4") << QString("bool") << bool(false);
            TagList = deserialize(out,raw);

            //send data
            foreach(Tag item,TagList){
                QString data = "\nname:\t" + item.getName() + "\ndata:\t" + item.rawHandling();
                //item.print();
                emit signalSendData(data);
            }
            QThread::sleep(5);
        }});

}

