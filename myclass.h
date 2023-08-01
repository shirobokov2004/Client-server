#ifndef MYCLASS_H
#define MYCLASS_H

#include <tag.h>
#include <QObject>
#include <QJSEngine>
#include <QJSValue>
#include <QJsonDocument>
#include <QJsonArray>
#include <QJsonObject>
#include <QDataStream>
#include <QThread>

class MyClass : public QObject
{
    Q_OBJECT
public:
    explicit MyClass(QObject *parent = nullptr);
    QString getRandomString(int);
    QVector<Tag> deSerialize(QString,QByteArray,QJSEngine*);
    QByteArray generateData();
public slots:
    void sendData(QString);
signals:
    void signalSendData(QString);
private:
    bool m_bFlag;
    QJSEngine *m_pEngine;
    QVector<Tag> m_TagList;
};

#endif // MYCLASS_H
