#ifndef TAG_H
#define TAG_H

#include <QString>
#include <QJSValue>
#include <QVariant>
#include <QJSEngine>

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
