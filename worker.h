#ifndef WORKER_H
#define WORKER_H

#include <tag.h>
#include <QObject>
#include <QJSEngine>
#include <QJSValue>
#include <QJsonDocument>
#include <QJsonArray>
#include <QJsonObject>
#include <QDataStream>
#include <QtConcurrent>

class Worker : public QObject
{
    Q_OBJECT
public:
    explicit Worker(QObject *parent = nullptr);
    QString getRandomString(int);
    QVector<Tag> deSerialize(QString,QByteArray,QJSEngine*);
    QByteArray generateData();
public slots:
    void sendData(QString);
    void serverStop();
signals:
    void signalSendData(QString);
private:
    bool m_bFlag;
    QJSEngine *m_pEngine;
    QVector<Tag> m_TagList;
};

#endif // WORKER_H
