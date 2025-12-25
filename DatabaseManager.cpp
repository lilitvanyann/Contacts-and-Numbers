#include "DatabaseManager.h"
#include <QSqlQuery>
#include <QSqlError>
#include <QDebug>

// 🔥 static shared connection
QSqlDatabase DatabaseManager::db;

DatabaseManager::DatabaseManager()
{
    //
}

// ================= DB  =================

bool DatabaseManager::openDatabase()
{
    if (db.isOpen())
        return true;

    db = QSqlDatabase::addDatabase("QSQLITE");
    db.setDatabaseName("contacts.db");

    if (!db.open()) {
        qDebug() << "Database open error:" << db.lastError().text();
        return false;
    }
    return true;
}

void DatabaseManager::createTable()
{
    QSqlQuery q;

    // Contacts table
    q.exec("CREATE TABLE IF NOT EXISTS contacts ("
           "id INTEGER PRIMARY KEY AUTOINCREMENT, "
           "name TEXT, "
           "number TEXT)");

    // Recent calls table - պետք է լինի contact_name
    q.exec("CREATE TABLE IF NOT EXISTS recent_calls ("
           "id INTEGER PRIMARY KEY AUTOINCREMENT, "
           "contact_name TEXT, "
           "timestamp DATETIME DEFAULT CURRENT_TIMESTAMP)");
}

// ================= Contacts =================
bool DatabaseManager::addContact(const QString &name, const QString &number)
{
    // 1️⃣ Check if name already exists (case-insensitive)
    QSqlQuery checkQuery;
    checkQuery.prepare("SELECT COUNT(*) FROM contacts WHERE LOWER(name) = LOWER(:name)");
    checkQuery.bindValue(":name", name);
    checkQuery.exec();
    if (checkQuery.next() && checkQuery.value(0).toInt() > 0) {
        return false; // Already exists
    }

    // Insert new contact
    QSqlQuery query;
    query.prepare("INSERT INTO contacts (name, number) VALUES (:name, :number)");
    query.bindValue(":name", name);
    query.bindValue(":number", number);
    return query.exec();
}


QVector<Contact> DatabaseManager::getAllContacts()
{
    QVector<Contact> list;
    QSqlQuery q(db);

    q.exec("SELECT id, name, number FROM contacts");

    while (q.next()) {
        list.append(
            Contact(
                q.value(0).toInt(),
                q.value(1).toString(),
                q.value(2).toString()
                )
            );
    }
    return list;
}

bool DatabaseManager::deleteContact(int id)
{
    QSqlQuery q(db);
    q.prepare("DELETE FROM contacts WHERE id = ?");
    q.addBindValue(id);

    if (!q.exec()) {
        qDebug() << "deleteContact error:" << q.lastError().text();
        return false;
    }
    return true;
}

bool DatabaseManager::updateContact(int id,
                                    const QString &name,
                                    const QString &number)
{
    QSqlQuery q(db);
    q.prepare(
        "UPDATE contacts SET name = ?, number = ? WHERE id = ?"
        );
    q.addBindValue(name);
    q.addBindValue(number);
    q.addBindValue(id);

    if (!q.exec()) {
        qDebug() << "updateContact error:" << q.lastError().text();
        return false;
    }
    return true;
}


QStringList DatabaseManager::getRecentCalls()
{
    QStringList calls;

    QSqlQuery query("SELECT DISTINCT name FROM recent_calls "
                    "ORDER BY timestamp DESC LIMIT 10");

    while (query.next()) {
        QString name = query.value(0).toString().trimmed();

        // Debug output to see what's coming from DB
        qDebug() << "DB Read - Raw name:" << query.value(0).toString();
        qDebug() << "DB Read - Trimmed name:" << name;
        qDebug() << "DB Read - UTF-8 check:" << name.toUtf8().toHex();

        calls.append(name);
    }

    return calls;
}


bool DatabaseManager::saveRecentCalls(const QString &name)
{
    // First, clean the input
    QString cleanedName = name.trimmed();

    QSqlQuery query;

    // Delete existing entry for this name
    query.prepare("DELETE FROM recent_calls WHERE name = ?");
    query.addBindValue(cleanedName);
    query.exec();

    // Insert new entry
    query.prepare("INSERT INTO recent_calls (name) VALUES (?)");
    query.addBindValue(cleanedName);

    if (!query.exec()) {
        qDebug() << "Save recent call error:" << query.lastError().text();
        return false;
    }

    // Keep only last 10 calls
    query.exec(
        "DELETE FROM recent_calls WHERE id NOT IN ("
        "SELECT id FROM recent_calls ORDER BY timestamp DESC LIMIT 10)"
        );

    return true;
}


