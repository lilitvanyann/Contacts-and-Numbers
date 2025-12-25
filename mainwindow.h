#pragma once

#include <QMainWindow>
#include "ContactsManager.h"
#include <QLineEdit>
#include <QGridLayout>
#include <QPushButton>
#include <QPropertyAnimation>
#include <QEasingCurve>
#include <QTimer>
#include <QVector>
#include <QString>
#include <QMainWindow>
#include <QLabel>
#include <QTimer>
#include <QGridLayout>
#include <QPushButton>


QT_BEGIN_NAMESPACE
namespace Ui { class MainWindow; }
QT_END_NAMESPACE

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

private slots:
    // Navigation
    void on_btnAdd_clicked();
    void on_btnSearch_clicked();
    void on_btnShowAll_clicked();

    void on_btnBackAdd_clicked();
    void on_btnBackSearch_clicked();
    void on_btnBackList_clicked();

    // Functional
    void on_btnSaveAdd_clicked();
    void on_btnSearchGo_clicked();

    //edit-delete
    void on_btnDl_clicked();
    void on_btnEd_clicked();

    void on_contactCellChanged(int row, int column);

    void on_btnCountry_clicked();

    void onAnimationFinished();

    void on_btnUnlock_clicked();
    void loadRecentCalls();
    void on_btnCall_clicked();
    void on_backfirst_clicked();


public slots:
    void goToPageWithAnimation(int pageIndex);
    void on_btnCamera_clicked();
    void on_btnCalls_clicked();
    void on_btnBack3_clicked();
    void on_btnEndCall_clicked();

    void addToRecentCalls(const QString &name);
    void updateRecentCallsUI();
    void loadCallPage();
    void updateBlogInfo();

private:
    Ui::MainWindow *ui;

    ContactsManager  manager;

    void loadContacts();   // fills the tableWidget

    // QLineEdit *display;

    //for transition
    QPropertyAnimation *pageAnimation;
    int nextPageIndex;

    // ՓՈՓՈԽԵԼ QStringList-ը QVector<QString>-ի
    QVector<QString> allContacts;   // DB-ից բերած բոլոր կոնտակտների անունները
    QVector<QString> recentCalls;  // վերջերս զանգված կոնտակտներ
    QString currentContact;    // այժմ սեղմված կոնտակտի անունը

    int editingRow ;  // -1 նշանակում է ոչ մի row
    bool editMode;

    // QWidget* createRecentCallItem(const QString &name);
    QWidget* createRecentCallItem(const QString &name);
    QWidget* showSearchResults(const QStringList &results);

    void onContactDeleted(const QString &phone);

    QString getNumberForCall(const QString &displayName);

    QLabel *blogLabel;

    QString getCurrentTime();
    QString getCurrentDate();
    QString getBatteryStatus();

    //Screen
    QLabel *timeLabel;      // Add this
    QLabel *dateLabel;      // Add this
    QLabel *batteryLabel;   // Add this
    QString currentNumber; // Off-screen storage

};
