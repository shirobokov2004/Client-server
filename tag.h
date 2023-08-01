#ifndef TAG_H
#define TAG_H

#include <QString>
#include <QJSValue>
#include <QDebug>
#include <QVariant>
#include <QJSEngine>
#include <QJSValue>

class Tag{
public:
    //constr
    Tag(){

    }
    Tag(QString name, QVariant raw,QJSValue script, QString type){
        this->name = name;
        this->raw = raw;
        this->script = script;
        this->type = type;
    }
    ~Tag() {
    }
    void print(){
        qDebug()<<"\tname\t"<<name<<"\n\traw\t"<<raw.toString()<<"\n\tscript\t"<<script.toString()<<"\n\ttype\t"<<type;
    }
    //get
    QJSValue getScript(){
        return script;
    }
    QVariant getRaw(){
        return raw;
    }
    QString getName(){
        return name;
    }
    QString getType(){
        return type;
    }
    //set
    void setScript(QJSValue script){
        this->script = script;
    }
    void setRaw(QVariant raw){
        this->raw = raw;
    }
    void setName(QString name){
        this->name = name;
    }
    void setType(QString type){
        this->type = type;
    }
    //methods
    QString rawHandling(QJSEngine* engine){
//        QJSValue var;
//        if(this->type == "int"){
//            var = this->raw.toInt();
//            qDebug()<<"int";
//        }else if(this->type == "string"){
//            var = this->raw.toString();
//            qDebug()<<"str";
//        }else if(this->type == "float"){
//            var = this->raw.toFloat();
//            qDebug()<<"fl";
//        }else if(this->type == "bool"){
//            var = this->raw.toBool();
//            qDebug()<<"b";
//        }
//        qDebug()<<var.toString();
        QString str = engine->evaluate(script.toString()).call().toString();
        return str;
    }

private:
    QString name;
    QVariant raw;
    QJSValue script;
    QString type;
};

#endif // TAG_H
