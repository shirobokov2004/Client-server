#include "widget.h"
Widget::Widget(QWidget *parent)
    : QWidget(parent)
{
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

    gLayout->addWidget(textEdit,1,1,1,2);
    gLayout->addWidget(btnOpen,2,1);
    gLayout->addWidget(btnSave,3,1);
    gLayout->addWidget(btnRunServer,2,2);
    gLayout->addWidget(btnStopServer,3,2);
    setLayout(gLayout);
}

Widget::~Widget()
{
}

void Widget::slotOpenCfg()
{
    pathToCfg = QFileDialog::getOpenFileName(nullptr,"Open",0,"*.config");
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
    pathToCfg = "";
    textEdit->setEnabled(0);
}

QVector<Tag> ObjectFromString(const QString& in,QByteArray raw)
{

    QVector<Tag> list;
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

void Widget::slotRunServer()
{
    m_bServerStatus = true;
    QString path = QFileDialog::getOpenFileName(nullptr,"Open",0,"*.config");
    QFile file(path);
    file.open(QIODevice::ReadOnly);
    QString out = file.readAll();
    file.close();
    QByteArray raw;
    QDataStream in(&raw,QIODevice::WriteOnly);
    in << QString("n1") << QString("int") << int(10) << QString("n2") << QString("float") << float(3.14) << QString("n3") << QString("string") << QString("qwe");
    TagList = ObjectFromString(out,raw);
    emit signalSendData("Server started");
    QtConcurrent::run([=](){
        while(m_bServerStatus){

            foreach(Tag item,TagList){
                QString data = item.rawHandling();
                item.print();
                emit signalSendData(data);
            }
            QThread::sleep(2);
        }});

}

