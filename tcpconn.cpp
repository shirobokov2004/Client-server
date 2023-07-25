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
    connect(pServer, &QTcpServer::newConnection,
            this, &TCPconn::slotNewConn);

}
void TCPconn::slotNewConn(){
    QTcpSocket *pCSocket = pServer->nextPendingConnection();
    connect(pCSocket,&QTcpSocket::disconnected,
            pCSocket,&QTcpSocket::deleteLater);
    connect(pCSocket,&QTcpSocket::readyRead,
            this,&TCPconn::slotReadData);
    //send to client?
    sendData("Connected",pCSocket);
    m_aClientSocket.append(pCSocket);
}
void TCPconn::slotReadData(){
    QTcpSocket *pCSocket = (QTcpSocket*)sender();
    QDataStream in(pCSocket);
    qDebug()<<1;
    in.setVersion(QDataStream::Qt_5_9);
    for(;;){
        qDebug()<<2;
        if(!nextBlockSize){
            if(pCSocket->bytesAvailable() < sizeof(quint16)){
                break;
            }
            in>>nextBlockSize;
        }
        qDebug()<<3;
        // Что то сделать с этим!!!
//        if(pCSocket->bytesAvailable() < nextBlockSize){
//            break;
//        }
        qDebug()<<4;
        QTime time;
        QString str;
        in >> time >> str;
        //parser?
        //str - данные от пользователя
        //time - время прихода
        nextBlockSize = 0;
        //send to client?
        sendData("Getted text " + str, pCSocket);
    }
}
void TCPconn::sendData(const QString& str, QTcpSocket *pSocket){
    QByteArray arrBlock;
    QDataStream out(&arrBlock, QIODevice::WriteOnly);
    out.setVersion(QDataStream::Qt_5_9);
    out << quint16(0) << QTime::currentTime() << str;
    out.device()->seek(0);
    out << quint16(arrBlock.size() - sizeof(quint16(0)));
    if(pSocket!=nullptr){
        pSocket->write(arrBlock);
    }else{
        foreach(QTcpSocket *socket,m_aClientSocket){
            socket->write(arrBlock);
        }
    }
}
