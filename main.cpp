#include "widget.h"
#include "tcpconn.h"
#include "client.h"
#include "tag.h"

#include <QApplication>
#include <QMessageBox>
#include <myclass.h>


int main(int argc, char *argv[])
{
    QApplication a(argc, argv);
//    QJSEngine engine;
//    MyClass *qwe = new MyClass();
//    QJSValue scrqwe = engine.newQObject(qwe);
//    engine.globalObject().setProperty("q",scrqwe);
//    QJSValue res =  engine.evaluate("()=>{return 123;}");
//    QJSValue v = res.call();
//    if(v.isError()){
//        qDebug()<<v.toString();
//    }else{
//        qDebug()<<v.toString();
//    }


    TCPconn *server = new TCPconn(2323);

    Widget *w = new Widget();
    w->show();
    QObject::connect(w, &Widget::signalSendData,
                     server, [server](QString str){server->sendData(str);});

    MyClass *mc = new MyClass();
    QObject::connect(w, &Widget::signalServerStart,
            mc, &MyClass::sendData);
    QObject::connect(mc, &MyClass::signalSendData,
                     server, [server](QString str){server->sendData(str);});

    client *cl = new client("localhost",2323);
    cl->show();


    return a.exec();
}
