#pragma once

#include <QVector>
#include <QString>
#include "DatabaseManager.h"
#include "Contact.h"

class ContactsManager
{
public:
    ContactsManager();

    bool addContact(const QString &name, const QString &number);
    QVector<Contact> getAllContacts();
    bool deleteContact(int id);
    bool updateContact(int id, const QString &name, const QString &number);

    int getContactIdByName(const QString &name);

    bool openDatabase();
    void createTable();

    QVector<QString> getRecentCalls();

    bool saveRecentCalls(const QString &name);





private:
    DatabaseManager db;
};
