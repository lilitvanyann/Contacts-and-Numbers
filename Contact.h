#pragma once
#include <QString>

class Contact
{
private:
    int id;
    QString name;
    QString number;
public:
    Contact();
    Contact(int id, const QString &name, const QString &number);
    QString GetName() const  ;
    QString GetNumber() const ;
    int GetId() const ;
};
