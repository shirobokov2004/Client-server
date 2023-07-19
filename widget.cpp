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
    vLayout->addWidget(textEdit);
    vLayout->addWidget(btnOpen);
    vLayout->addWidget(btnSave);
    vLayout->addWidget(btnRunServer);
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

void Widget::slotRunServer()
{
    // space for run server hihiih
}

