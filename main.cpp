#include <QApplication>
#include <QDebug>
#include <QSqlDatabase>
#include <QStandardPaths>
#include <QDir>

#include "mainwindow.h"
#include "DatabaseManager.h"

int main(int argc, char *argv[])
{
    QApplication a(argc, argv);

    // Debug: check available SQL drivers
    qDebug() << "Available SQL drivers:" << QSqlDatabase::drivers();

    // Create database manager
    DatabaseManager db;

    // Open database
    if (!db.openDatabase()) {
        qDebug() << "Failed to open database. App will still start.";
    }

    // Create tables
    db.createTable();

    // Show UI
    MainWindow w;
    w.show();

    return a.exec();
}
