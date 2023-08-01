#ifndef WIDGET_H
#define WIDGET_H

#include <codeeditor.h>
#include <tag.h>

#include <QWidget>
#include <QGridLayout>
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
#include <myclass.h>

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
    void signalSendData(const QString&);
    void signalServerStart(QString);
private:
//    QJSEngine *engine;
    QThread *m_pServerThread;
    MyClass *worker;
//    QVector<Tag> TagList;
//    bool m_bServerStatus;
    CodeEditor *textEdit;
    QString pathToCfg;
    QPushButton *btnOpen;
    QPushButton *btnSave;
    QPushButton *btnRunServer;
    QPushButton *btnStopServer;
};

#endif // WIDGET_H
