#include "widget.h"
#include "tcpconn.h"
#include "client.h"
#include "tag.h"

#include <QApplication>


int main(int argc, char *argv[])
{
    QApplication a(argc, argv);

    /*QByteArray arrData;
    QString strSample = "Hello!!!";
    qint64 intSample = 100;
    qfloat16 floatSample = 3.14;

    QDataStream in(&arrData,QIODevice::WriteOnly);
    in.setVersion(QDataStream::Qt_5_9);
    in << quint16(1) << strSample << (QString)"alias1" << quint16(2) << intSample << (QString)"alias2" << quint16(3) << floatSample << (QString)"alias3";

    QDataStream out(&arrData,QIODevice::ReadOnly);
    quint16 t = 0;
    while(!out.atEnd()){
        out >> t;
        switch (t) {
        case 1:{
            QString raw;
            QString alias;
            out >> raw >> alias;
            qDebug()<<raw << alias;
            break;
        }
        case 2:{
            qint64 raw;
            QString alias;
            out >> raw >> alias;
            qDebug()<<raw << alias;
            break;
        }
        case 3:{
            qfloat16 raw;
            QString alias;
            out >> raw >> alias;
            qDebug()<<raw << alias;
            break;
        }
        }
    }*/
//    QVariant v = true;
//    QJSValue s = "(()=>{return raw;})";
//    Tag t("qwe",v,s,"bool");
//    qDebug()<<t.rawHandling();


    TCPconn *server = new TCPconn(2323);
    client *cl = new client("localhost",2323);
    cl->show();
    Widget *w = new Widget();
    w->show();
    QObject::connect(w, &Widget::signalSendData,
                     server, [server](QString str){server->sendData(str);});
    return a.exec();
}
