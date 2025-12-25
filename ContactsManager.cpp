#include "ContactsManager.h"
// #include "Contacts.h"

#include <QSqlQuery>
#include <QSqlError>
#include <QDebug>
#include <QString>

ContactsManager::ContactsManager()
{
    db.openDatabase();
    db.createTable();
}

bool ContactsManager::addContact(const QString &name, const QString &number)
{
    return db.addContact(name, number);
}

QVector<Contact> ContactsManager::getAllContacts()
{
    return db.getAllContacts();
}

bool ContactsManager::deleteContact(int id)
{
    return db.deleteContact(id);
}

bool ContactsManager::updateContact(int id, const QString &name, const QString &number)
{
    return db.updateContact(id, name, number);
}

// ContactsManager.cpp
bool ContactsManager::saveRecentCalls(const QString &name)
{
    return db.saveRecentCalls(name);
}



int ContactsManager::getContactIdByName(const QString &name)
{
    QVector<Contact> contacts = db.getAllContacts();
    for (const Contact &c : contacts) {
        if (c.GetName() == name)
            return c.GetId();
    }
    return -1; // եթե չկա
}

// Database open
bool ContactsManager::openDatabase()
{
    return db.openDatabase();
}

// Create tables
void ContactsManager::createTable()
{
    db.createTable();
}

// Get recent calls
QVector<QString> ContactsManager::getRecentCalls()
{
    return db.getRecentCalls();
}


