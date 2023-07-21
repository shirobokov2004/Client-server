#ifndef TCPCONN_H
#define TCPCONN_H

#include <QObject>
#include <QTcpSocket>
#include <QTcpServer>
#include <QDataStream>
#include <QTime>
#include <QMessageBox>

class TCPconn : public QObject
{
    Q_OBJECT
public:
    TCPconn(int port);
public slots:
    void sendData(QTcpSocket *pSocket, const QString& str);
    void slotNewConn();
    void slotReadData();
private:
    QTcpServer *pServer;
    quint16 nextBlockSize;
private slots:
};

#endif // TCPCONN_H
