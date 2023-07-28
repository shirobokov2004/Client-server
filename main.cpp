#include "widget.h"
#include "tcpconn.h"
#include "client.h"
#include "tag.h"

#include <QApplication>


int main(int argc, char *argv[])
{
    QApplication a(argc, argv);
    QJSEngine engine;
    QJSValue fun = engine.evaluate("(function(raw) {return raw;})");
    QJSValue fun2 = engine.evaluate("(function(raw) {return raw + 1;})");
    QJSValue fun3 = engine.evaluate("(function(raw) {return raw + 2;})");
    QJSValue fun4 = engine.evaluate("(function(raw) {return raw + 3;})");
    QJSValueList arg;
    arg << 123;
    QJSValueList list;
    list.append(fun);
    list.append(fun2);
    list.append(fun3);
    list.append(fun4);
    for(int i = 0;i < list.length();i++){
        qDebug()<<list[i].call(arg).toInt();
    }



    TCPconn *server = new TCPconn(2323);

    Widget *w = new Widget();
    w->show();
    QObject::connect(w, &Widget::signalSendData,
                     server, [server](QString str){server->sendData(str);});

    client *cl = new client("localhost",2323);
    cl->show();


    return a.exec();
}
