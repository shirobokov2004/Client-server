#ifndef TCPCONN_H
#define TCPCONN_H

#include <QObject>
#include <QTcpSocket>
#include <QTcpServer>
#include <QDataStream>
#include <QTime>
#include <QMessageBox>
#include <QLinkedList>

class TCPconn : public QObject
{
    Q_OBJECT
public:
    TCPconn(int port);
public slots:
    void sendData(const QString&, QTcpSocket* = nullptr);
    void slotNewConn();
    void slotReadData();
private:
    QTcpServer *pServer;
    quint16 nextBlockSize = 0;
    QLinkedList<QTcpSocket*> m_aClientSocket;
private slots:
};

#endif // TCPCONN_H
