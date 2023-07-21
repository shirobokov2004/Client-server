#include "client.h"

client::client(const QString& host,int port,QWidget *parent )
    : QWidget{parent}
    , nextBlockSize(0)
{
    pSocket = new QTcpSocket(this);
    pSocket->connectToHost(host,port);
    connect(pSocket,SIGNAL(connected()),SLOT(slotConnected()));
    connect(pSocket,SIGNAL(readyRead()),SLOT(slotReadData()));
    pTxtInfo = new QTextEdit;
    pTxtInput = new QLineEdit;

    pTxtInfo->setReadOnly(1);

    QPushButton *pcmd = new QPushButton("send");
    connect(pcmd,SIGNAL(clicked()),SLOT(slotSendToServer()));
    connect(pTxtInput,SIGNAL(returnPressed()),
            this,SLOT(slotSendToServer()));

    QVBoxLayout *layout = new QVBoxLayout;
    layout->addWidget(pTxtInfo);
    layout->addWidget(pTxtInput);
    layout->addWidget(pcmd);
    setLayout(layout);
}

void client::slotReadData(){
    QDataStream in(pSocket);
    in.setVersion(QDataStream::Qt_5_9);
    for(;;){
        if(!nextBlockSize){
            if(pSocket->bytesAvailable() < sizeof(quint16)){
                break;
            }
            in >> nextBlockSize;
        }

        if(pSocket->bytesAvailable() < nextBlockSize){
            break;
        }
        QTime time;
        QString str;
        in >> time >> str;
        pTxtInfo->append(time.toString() + " " + str);
        nextBlockSize = 0;
    }
}
void client::slotSendToServer(){
    QByteArray arrBlock;
    QDataStream out(&arrBlock,QIODevice::WriteOnly);
    out.setVersion(QDataStream::Qt_5_9);
    out << quint16(0) << QTime::currentTime() << pTxtInput->text();

    out.device()->seek(0);
    out << quint16(arrBlock.size() - sizeof(qint16));

    pSocket->write(arrBlock);
    pTxtInput->clear();
}
void client::slotConnected(){
    pTxtInfo->append("Connected signal");
}
