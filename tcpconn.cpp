#include "tcpconn.h"

TCPconn::TCPconn(int port)
{
    pServer = new QTcpServer;
    if(!pServer->listen(QHostAddress::Any, port)){
        //error
        QMessageBox box;
        box.setText("Error");
        box.exec();
        pServer->close();
        return;
    }
    connect(pServer, SIGNAL(newConnection()),
            this,SLOT(slotNewConn()));

}
void TCPconn::slotNewConn(){
    QTcpSocket *pCSocket = pServer->nextPendingConnection();
    connect(pCSocket,SIGNAL(disconnected()),
            pCSocket,SLOT(deleteLater()));
    connect(pCSocket,SIGNAL(readyRead()),
            this,SLOT(slotReadData()));
    //send to client?
    sendData(pCSocket,"Connected");
}
void TCPconn::slotReadData(){
    QTcpSocket *pCSocket = (QTcpSocket*)sender();
    QDataStream in(pCSocket);
    in.setVersion(QDataStream::Qt_5_9);
    for(;;){
        if(!nextBlockSize){
            if(pCSocket->bytesAvailable() < sizeof(quint16)){
                break;
            }
            in>>nextBlockSize;
        }
        if(pCSocket->bytesAvailable() < nextBlockSize){
            break;
        }
        QTime time;
        QString str;
        in >> time >> str;
        //parser?
        //str - данные от пользователя
        //time - время прихода
        nextBlockSize = 0;
        //send to client?
        sendData(pCSocket,"Getted text " + str);
    }
}
void TCPconn::sendData(QTcpSocket* pSocket, const QString& str){
    QByteArray arrBlock;
    QDataStream out(&arrBlock, QIODevice::WriteOnly);
    out.setVersion(QDataStream::Qt_5_9);
    out << quint16(0) << QTime::currentTime() << str;
    out.device()->seek(0);
    out << quint16(arrBlock.size() - sizeof(quint16(0)));
    //parser?
    pSocket->write(arrBlock);
}
