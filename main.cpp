#include "widget.h"
#include "tcpconn.h"
#include "client.h"
#include "worker.h"

#include <QApplication>


int main(int argc, char *argv[])
{
    QApplication a(argc, argv);

//    QThread *th = new QThread;
//    th->setObjectName("WorkerThread");

    TCPconn *server = new TCPconn(2323);
    client *cl = new client("localhost",2323);
    Worker *worker = new Worker();
    Widget *w = new Widget();

    QObject::connect(w, &Widget::signalSendData,
                     server, [server](QString str){server->sendData(str);});
    QObject::connect(w, &Widget::signalServerStart,
            worker, &Worker::sendData);
    QObject::connect(w, &Widget::signalServerStop,
            worker, &Worker::serverStop);
    QObject::connect(worker, &Worker::signalSendData,
                     server, [server](QString str){server->sendData(str);});

//    worker->moveToThread(th);
//    th->start();

    w->show();
    cl->show();

    return a.exec();
}
