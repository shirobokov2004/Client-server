#include "widget.h"

Widget::Widget(QWidget *parent)
    : QWidget(parent)
{
    QVBoxLayout *vLayout = new QVBoxLayout(parent);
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
            this, [=]()->void{m_bServerStatus = false; emit signalSendData("Server stoped", nullptr);});
    vLayout->addWidget(textEdit);
    vLayout->addWidget(btnOpen);
    vLayout->addWidget(btnSave);
    vLayout->addWidget(btnRunServer);
    vLayout->addWidget(btnStopServer);
    setLayout(vLayout);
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
auto rawsHandling(T raw,QJSValue script) ->decltype (script)
{
    QJSEngine engine;
    engine.globalObject().setProperty("raw",raw);
    return engine.evaluate(script.toString()).call().toString();
}


void Widget::slotRunServer()
{
    m_bServerStatus = true;
    QString path = QFileDialog::getOpenFileName(nullptr,"Open",0,"*.config");
    QFile file(path);
    file.open(QIODevice::ReadOnly);
    QString out = file.readAll();
    file.close();

    QVector<tag> tagList;
    tagList = ObjectFromString(out);
    emit signalSendData("Server started", nullptr);
    QtConcurrent::run([=](){    qDebug()<<"raw\tresult";
        while(m_bServerStatus){
            int raw = 1 + rand() % 10;

            foreach(tag item,tagList){
                QString data = rawsHandling(raw,item.getScript()).toString();
                qDebug()<<raw<<"\t"<<data;
                emit signalSendData(data, nullptr);
            }
            QThread::sleep(2);
        }});

}

