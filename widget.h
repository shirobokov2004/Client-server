#ifndef WIDGET_H
#define WIDGET_H

#include <QWidget>
#include <codeeditor.h>
#include <QVBoxLayout>
#include <QPushButton>
#include <QFile>
#include <QFileDialog>
#include <QMessageBox>
#include <QJSEngine>
#include <QVector>
#include <QJsonDocument>
#include <QJsonObject>
#include <QJsonArray>
#include <QDebug>
#include <QThread>
#include <QtConcurrent>
#include <QTcpSocket>

class tag{
public:
    tag(QString name, int raw,QJSValue script,QString alias,QString type){
        this->name = name;
        this->raw = raw;
        this->script = script;
        this->alias = alias;
        this->type = type;
    }
    void print(){
        qDebug()<<"\tname\t"<<name<<"\n\traw\t"<<raw<<"\n\tscript\t"<<script.toString()<<"\n\talias\t"<<alias<<"\n\ttype\t"<<type<<'\n';
    }
    QJSValue getScript(){
        return script;
    }
    int getRaw(){
        return raw;
    }

private:
    QString name;
    int raw;
    QJSValue script;
    QString alias;
    QString type;
protected:
};

class Widget : public QWidget
{
    Q_OBJECT

public:
    Widget(QWidget *parent = nullptr);
    ~Widget();
public slots:
    void slotOpenCfg();
    void slotSaveCfg();
    void slotRunServer();
signals:
    void signalSendData(const QString&,QTcpSocket*);
private:
    bool m_bServerStatus;
    CodeEditor *textEdit;
    QString pathToCfg;
    QVector<tag> tagList;
    QThread *m_pServerThread;
};

#endif // WIDGET_H
