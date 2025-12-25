#pragma once

#include <QSqlDatabase>
#include <QSqlQuery>
#include <QString>
#include <QVector>
#include "Contact.h"   // Contact class

class DatabaseManager
{
private:
    static QSqlDatabase db;

public:
    DatabaseManager();

    bool openDatabase();
    void createTable();

    bool addContact(const QString &name, const QString &number);
    QVector<Contact> getAllContacts();

    bool deleteContact(int id);
    bool updateContact(int id, const QString &name, const QString &number);


    //recent calls

    QVector<QString> getRecentCalls(); // վերադարձնում է վերջին զանգերի անունները

    // DatabaseManager.h-ում ավելացնել այս ֆունկցիաները
    // int getContactIdByName(const QString& name);
    bool saveRecentCalls(const QString &contactName);



};

