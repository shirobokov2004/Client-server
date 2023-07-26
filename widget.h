#ifndef WIDGET_H
#define WIDGET_H

#include <codeeditor.h>
#include <tag.h>

#include <QWidget>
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
private:
    QVector<Tag> TagList;
    bool m_bServerStatus;
    CodeEditor *textEdit;
    QString pathToCfg;
    QThread *m_pServerThread;
};

#endif // WIDGET_H
