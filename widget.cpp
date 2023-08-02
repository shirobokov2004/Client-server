#include "widget.h"

Widget::Widget(QWidget *parent)
    : QWidget(parent)
{

//    pathToCfg = QFileDialog::getOpenFileName(nullptr,"open",0,"*.config");
    pathToCfg = "/home/andrew/cfg.config";

    QGridLayout *gLayout = new QGridLayout(parent);

    textEdit = new CodeEditor();
    btnOpen = new QPushButton("Open cfg");
    btnSave = new QPushButton("Save cfg");
    btnRunServer = new QPushButton("Run server");
    btnStopServer = new QPushButton("Stop server");

    textEdit->setEnabled(0);
    btnOpen->setEnabled(1);
    btnSave->setEnabled(0);
    btnRunServer->setEnabled(1);
    btnStopServer->setEnabled(0);

    connect(btnOpen, &QPushButton::clicked,
            this, &Widget::slotOpenCfg);
    connect(btnSave, &QPushButton::clicked,
            this, &Widget::slotSaveCfg);
    connect(btnRunServer, &QPushButton::clicked,
            this,&Widget::slotRunServer);
    connect(btnStopServer, &QPushButton::clicked,
            this, [=]()->void{
//        m_bServerStatus = false;
        emit signalSendData("Server stoped");
        emit signalServerStop();
        btnOpen->setEnabled(1);
        btnRunServer->setEnabled(1);
        btnStopServer->setEnabled(0);
    });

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
    file.close();

    textEdit->setPlainText("");
    textEdit->setEnabled(0);
    btnOpen->setEnabled(1);
    btnSave->setEnabled(0);
    btnRunServer->setEnabled(1);
}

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
}
