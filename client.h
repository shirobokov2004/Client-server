#ifndef CLIENT_H
#define CLIENT_H

#include <QObject>
#include <QWidget>
#include <QTcpSocket>
#include <QTextEdit>
#include <QLineEdit>
#include <QPushButton>
#include <QVBoxLayout>
#include <QLabel>
#include <QDataStream>
#include <QTime>

class QTextEdit;
class QLineEdit;

class client : public QWidget
{
    Q_OBJECT
public:
    client(const QString& host,int port,QWidget *parent = nullptr);

signals:

private:
    QTcpSocket *pSocket;
    QTextEdit *pTxtInfo;
    QLineEdit *pTxtInput;
    quint16 nextBlockSize = 0;

private slots:
    void slotReadData();
    void slotSendToServer();
    void slotConnected();
};

#endif // CLIENT_H
