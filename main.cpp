#include "widget.h"
#include "tcpconn.h"
#include "client.h"

#include <QApplication>


int main(int argc, char *argv[])
{
    QApplication a(argc, argv);

    TCPconn *server = new TCPconn(2323);
    client *cl = new client("localhost",2323);
    cl->show();
    Widget *w = new Widget();
    w->show();
    QObject::connect(w, &Widget::signalSendData,
                     server, [server](QString str){server->sendData(str);});
    return a.exec();
}
