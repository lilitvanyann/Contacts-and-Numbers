#include "mainwindow.h"
#include "ui_mainwindow.h"
#include <QMessageBox>
#include <QApplication>
#include <QFile>
#include <QInputDialog>
#include <QListWidget>
#include <QListWidgetItem>
#include <QPixmap>
#include <QPainter>
#include <QPainterPath>
#include <QDebug>
#include <QTime>
#include <QDate>
#include <QGraphicsOpacityEffect>
#include <QPropertyAnimation>
#include <QGridLayout>
#include <QPushButton>





MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    nextPageIndex = 0;

    ui->setupUi(this);


    setFixedSize(360, 640);

    ui->fakeCallImageLabel->setPixmap(
        QPixmap("C:/Users/User/Desktop/C++/ContactsApp/calling.png")
        );
    ui->fakeCallImageLabel->setScaledContents(true);


    // ----- PHONE FRAME -----
    QLabel *phoneFrame = new QLabel(this);

    phoneFrame->setPixmap(QPixmap("C:/Users/User/Desktop/iphone.png"));
    phoneFrame->setScaledContents(true);
    phoneFrame->setGeometry(0, 0, 360, 640);
    phoneFrame->setAttribute(Qt::WA_TransparentForMouseEvents);
    phoneFrame->show();

///////// ----- PHONE SCREEN -----
    // Փոխարինում է screen widget-ը
    QLabel *screen = new QLabel(this);
    QPixmap pixmap("C:/Users/User/Desktop/C++/ContactsApp/background.png");

    // Ստեղծում ենք նոր pixmap թափանցիկ ֆոնով
    QPixmap rounded(pixmap.size());
    rounded.fill(Qt::transparent);

    QPainter painter(&rounded);
    painter.setRenderHint(QPainter::Antialiasing);

    // Կառուցում ենք Rounded Rect path
    QPainterPath path;
    path.addRoundedRect(pixmap.rect(), 20, 20); // 20px-rounded corners
    painter.setClipPath(path);

    // Նկարել իրական pixmap-ը-rounded corners-ով
    painter.drawPixmap(0, 0, pixmap);

    // Դնել QLabel-ում
    screen->setPixmap(rounded);
    screen->setScaledContents(true);
    screen->setGeometry(40, 40, 260, 548);
    screen->show();

///// ՍտackedWidget-ը կամ այլ widgets դնել screen-ի վրա
    ui->stackedWidget->setParent(screen);
    ui->stackedWidget->setGeometry(0, 0, 300, 540);
    ui->stackedWidget->show();

    // ----- Z ORDER -----
    screen->raise();          // UI վերևում
    ui->stackedWidget->raise();
    phoneFrame->raise();      // frame-ը ամենավերև (տեսողական)

    qDebug() << ui->fakeCallImageLabel->parent();
///////////////////-------Block----Screen-------

    // 1️⃣ Create the label as child of the fake call image
    blogLabel = new QLabel(ui->fakeCallImageLabel);
    blogLabel->setStyleSheet( "background: transparent;");

    blogLabel->raise();
    blogLabel->show();

    updateBlogInfo();

    blogLabel = new QLabel(this);
    blogLabel->setGeometry(
        ui->fakeCallImageLabel->geometry().x() + 120,    // 20 pixels from left
        ui->fakeCallImageLabel->geometry().y() + 200,    // 20 pixels from top
        100,                                            // Width
        60                                              // Height
        );

    blogLabel->setAlignment(Qt::AlignLeft | Qt::AlignTop);
    blogLabel->setWordWrap(true);

    QTimer *timer = new QTimer(this);
    connect(timer, &QTimer::timeout, this, &MainWindow::updateBlogInfo);
    timer->start(1000); // update every second

    updateBlogInfo();

/////////////////////////////////----------KEYPAD-------------
///
///
///


// ///
//     // page4 է stackedWidget-ի էջ 4
//     QWidget *page4 = ui->stackedWidget->widget(4);

//     // keypad widget
//     QWidget *keypadWidget = new QWidget(page4);
//     keypadWidget->setGeometry(30, 220, 200, 250);

//     // layout
//     QGridLayout *grid = new QGridLayout(keypadWidget);
//     grid->setSpacing(5);
//     grid->setContentsMargins(0, 0, 0, 0);

//     // Number buttons 1-9
//     for (int i = 1; i <= 9; i++) {
//         QPushButton *btn = new QPushButton(QString::number(i), keypadWidget);
//         btn->setFixedSize(50, 40);
//         grid->addWidget(btn, (i-1)/3, (i-1)%3);

//         connect(btn, &QPushButton::clicked, this, [=]() {
//             QString text = ui->editNumber->text();
//             int pos = text.indexOf('_');  // find next empty
//             if (pos != -1) {
//                 text[pos] = QString::number(i)[0];
//                 ui->editNumber->setText(text);
//                 ui->editNumber->setCursorPosition(pos + 1);
//             }
//         });
//     }

//     // 0 button
//     QPushButton *btn0 = new QPushButton("0", keypadWidget);
//     btn0->setFixedSize(50, 40);
//     grid->addWidget(btn0, 3, 1);
//     connect(btn0, &QPushButton::clicked, this, [=]() {
//         QString text = ui->editNumber->text();
//         int pos = text.indexOf('_');
//         if (pos != -1) {
//             text[pos] = '0';
//             ui->editNumber->setText(text);
//             ui->editNumber->setCursorPosition(pos + 1);
//         }
//     });

//     // Delete button
//     QPushButton *btnDel = new QPushButton("⌫", keypadWidget);
//     btnDel->setFixedSize(50, 40);
//     grid->addWidget(btnDel, 3, 2);
//     connect(btnDel, &QPushButton::clicked, this, [=]() {
//         QString text = ui->editNumber->text();
//         int lastDigit = -1;
//         for (int i = text.length()-1; i >= 0; i--) {
//             if (text[i].isDigit()) {
//                 lastDigit = i;
//                 break;
//             }
//         }
//         if (lastDigit != -1) {
//             text[lastDigit] = '_';
//             ui->editNumber->setText(text);
//             ui->editNumber->setCursorPosition(lastDigit);
//         }
//     });

//     keypadWidget->show();



////////////////////////////////////////////////////////////////////////


//----Text and button on photo--

    ui->lblCalling->setParent(ui->fakeCallImageLabel);
    ui->lblCalling->setText("Calling David...");
    ui->lblCalling->setAlignment(Qt::AlignCenter);


    ui->lblCalling->setGeometry(0, 150, 260, 40);
    ui->lblCalling->raise();

    ui->btnEndCall->setParent(ui->fakeCallImageLabel);
    ui->btnEndCall->setText("❌");


    ui->btnEndCall->setIconSize(QSize(50, 50));

    ui->btnEndCall->setFixedSize(70, 70);


    ui->btnEndCall->raise();


///////////////////////////////////////


    if (!manager.openDatabase()) {
        QMessageBox::critical(this, "Error", "Database not open!");
        exit(-1); // Program cannot continue
    }

    manager.createTable();

    recentCalls = manager.getRecentCalls();
    updateRecentCallsUI();


            ////////-----for once editing---
    editingRow = -1;
    editMode = false;

    ui->contactsTable->setEditTriggers(QAbstractItemView::NoEditTriggers);
    ui->contactsTable->setSelectionBehavior(QAbstractItemView::SelectRows);
    ui->contactsTable->setSelectionMode(QAbstractItemView::SingleSelection);


    loadRecentCalls();


    connect(ui->lineEditSearchCall, &QLineEdit::textChanged,
            this, [this](const QString &text)
            {
                ui->listRecentCalls->clear();

                if(text.isEmpty()) {
                    // Երբ դատարկ է, ցույց տալ վերջերս զանգվածը
                    updateRecentCallsUI(); // կամ loadRecentCalls()
                    return;
                }

                QVector<Contact> allContacts = manager.getAllContacts();
                for(const Contact &c : allContacts)
                {
                    if(c.GetName().contains(text, Qt::CaseInsensitive)){
                        QWidget* itemWidget = createRecentCallItem(c.GetName());
                        QListWidgetItem* listItem = new QListWidgetItem(ui->listRecentCalls);
                        listItem->setSizeHint(itemWidget->sizeHint());
                        ui->listRecentCalls->setItemWidget(listItem, itemWidget);
                    }
                }
            });






/////լցնում ենք DB-ից՝
    QVector<Contact> list = manager.getAllContacts();
    for(const Contact &c : list)
        allContacts.append(c.GetName());

////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

    QFile file1("C:\\Users\\User\\Desktop\\C++\\ContactsApp\\style.qss");
    if(file1.open(QFile::ReadOnly)) {
        QString style = QLatin1String(file1.readAll());
        qApp->setStyleSheet(style);
    }

    connect(ui->contactsTable, &QTableWidget::cellChanged,
            this, &MainWindow::on_contactCellChanged);



/////
/// ------------------ANIMATION-----------------------
///
    // Ստեղծել animation object
    pageAnimation = new QPropertyAnimation(this);
    pageAnimation->setTargetObject(ui->stackedWidget);
    pageAnimation->setPropertyName("geometry");
    pageAnimation->setDuration(300); // 300 միլիվայրկյան
    pageAnimation->setEasingCurve(QEasingCurve::OutCubic);

    //Արդյունքում՝ Name և Number սյուները միշտ հավասար կբացվեն
    ui->contactsTable->horizontalHeader()->setSectionResizeMode(0, QHeaderView::Stretch);
    ui->contactsTable->horizontalHeader()->setSectionResizeMode(1, QHeaderView::Stretch);

    ui->contactsTable->horizontalHeader()->setSectionResizeMode(0, QHeaderView::Stretch);
    ui->contactsTable->horizontalHeader()->setSectionResizeMode(1, QHeaderView::Stretch);


    // Connect signal
    connect(pageAnimation, &QPropertyAnimation::finished,
            this, &MainWindow::onAnimationFinished);


    // remove window frame (optional)
    setWindowFlags(Qt::FramelessWindowHint);


    // Նախնական ֆորմատ
    ui->editNumber->setInputMask("+374 00 000 000;_");


    // Start from main menu page
    ui->stackedWidget->setCurrentIndex(0);

    // Configure TableWidget (page 3 - Show All)
    //ui->contactsTable->setEditTriggers(QAbstractItemView::SelectedClicked);
    ui->contactsTable->setSelectionBehavior(QAbstractItemView::SelectRows);
    ui->contactsTable->setSelectionMode(QAbstractItemView::SingleSelection);
    ui->contactsTable->setColumnCount(2);
    ui->contactsTable->setHorizontalHeaderLabels({ "Name", "Number"});
}


MainWindow::~MainWindow()
{
    delete ui;
}

//
// ─── NAVIGATION ─────────────────────────────────────────
//

// Main Menu → Add Contact Page
void MainWindow::on_btnAdd_clicked()
{
    goToPageWithAnimation(4);
}

// Main Menu → Search Contact Page
void MainWindow::on_btnSearch_clicked()
{
    ui->Name->setText("");
    ui->Number->setText("");

    ui->editSearch->clear();


    goToPageWithAnimation(5);

}


// Main Menu → Show All Contacts Page
void MainWindow::on_btnShowAll_clicked()
{
    loadContacts();
    goToPageWithAnimation(6);

}

// Back Buttons
void MainWindow::on_btnBackAdd_clicked()
{
    goToPageWithAnimation(2);
}

void MainWindow::on_btnBackSearch_clicked()
{
    goToPageWithAnimation(2);
}

void MainWindow::on_btnBackList_clicked()
{
    goToPageWithAnimation(2);
}



//
// ─── ADD CONTACT ─────────────────────────────────────────
//

void MainWindow::on_btnSaveAdd_clicked()
{
    QString name = ui->editName->text();
    QString number = ui->editNumber->text();

    // Empty check
    if (name.isEmpty() || number.isEmpty()) {
        QMessageBox::warning(this, "Error", "Fill all fields.");
        return;
    }

    // InputMask full check
    if (number.contains('_')) {
        QMessageBox::warning(this, "Error", "Please enter full number!");
        return;
    }

    // CHECK IF NUMBER ALREADY EXISTS
    QVector<Contact> allContacts = manager.getAllContacts();
    for (const Contact &contact : allContacts) {
        if (contact.GetNumber() == number) {
            QMessageBox::warning(this, "Error",
                                 QString("Number %1 already exists for contact: %2")
                                     .arg(number)
                                     .arg(contact.GetName()));
            return;
        }

        // Optional: Also check if name already exists
        if (contact.GetName().toLower() == name.toLower()) {
            QMessageBox::warning(this, "Error",
                                 QString("Contact with name '%1' already exists.")
                                     .arg(contact.GetName()));
            return;
        }
    }

    //Save to DB
    if (manager.addContact(name, number)) {
        QMessageBox::information(this, "Success", "Contact added!");
        ui->editName->clear();
        ui->editNumber->clear();
        ui->stackedWidget->setCurrentIndex(2); // back to menu
    } else {
        QMessageBox::warning(this, "Error", "Failed to add contact.");
    }
}

//for country code
void MainWindow::on_btnCountry_clicked()
{
    QStringList codes = {"+374", "+7", "+1", "+44"};
    bool ok;
    QString code = QInputDialog::getItem(this, "Select Country Code", "Choose code:", codes, 0, false, &ok);
    if(!ok || code.isEmpty()) return;

    int firstDigitPos = 0;
    if(code == "+374") { ui->editNumber->setInputMask("+374 00 000 000;_"); firstDigitPos = 5; }
    else if(code == "+7") { ui->editNumber->setInputMask("+7 000 000 0000;_"); firstDigitPos = 3; }
    else if(code == "+1") { ui->editNumber->setInputMask("+1 000 000 0000;_"); firstDigitPos = 3; }
    else if(code == "+44"){ ui->editNumber->setInputMask("+44 0000 000 000;_"); firstDigitPos = 4; }

    ui->editNumber->setText(code + " ");
    ui->editNumber->setCursorPosition(firstDigitPos);
}


//
// ─── SEARCH CONTACT ─────────────────────────────────────
//

void MainWindow::on_btnSearchGo_clicked()
{
    QString name = ui->editSearch->text();
    QVector<Contact> list = manager.getAllContacts();
    bool found = false;

    for (const Contact &c : list) {
        if (c.GetName().contains(name, Qt::CaseInsensitive)) {
            ui->Name->setText("Name: " + c.GetName());
            ui->Number->setText(c.GetNumber());  // սա պետք է լինի
            found = true;
            break;
        }
    }
    if (!found) {
        ui->Name->setText("Not found");
        ui->Number->clear();  // Մաքրում ենք Number QLabel-ը
    }
}

//
// ─── SHOW ALL CONTACTS ───────────────────────────────────
//
void MainWindow::loadContacts()
{
    QVector<Contact> list = manager.getAllContacts();

    ui->contactsTable->clearContents();
    ui->contactsTable->setRowCount(list.size());

    // ---------------------------
    // Table general style
    // ---------------------------
    ui->contactsTable->setFont(QFont("Arial", 8));           // smaller text
    ui->contactsTable->setShowGrid(false);                  // remove grid lines
    ui->contactsTable->setAlternatingRowColors(true);       // light alternating rows
    ui->contactsTable->verticalHeader()->setVisible(false); // hide row numbers

    // Header style
    ui->contactsTable->horizontalHeader()->setStretchLastSection(true);
    ui->contactsTable->horizontalHeader()->setSectionResizeMode(0, QHeaderView::Stretch);
    ui->contactsTable->horizontalHeader()->setSectionResizeMode(1, QHeaderView::Stretch);
    ui->contactsTable->setFocusPolicy(Qt::NoFocus);
    // Custom styling (modern card-like rows)
    ui->contactsTable->setStyleSheet(
        "QTableWidget {"
        " border: none;"
        " outline: 0;"
        " background-color: transparent;"
        "}"

        "QTableWidget::item {"
        " border: none;"
        " border-bottom: 1px solid #f0f0f0;" /* light separator */
        " padding: 12px 8px;" /* more padding */
        " show-decoration-selected: 0;"
        "}"

        "QTableWidget::item:hover {"
        " background-color: #f8f9fa;" /* light gray on hover */
        "}"

        "QTableWidget::item:selected {"
        " background-color: #e3f2fd;" /* light blue selected */
        " color: #000000;"
        " font-weight: bold;"
        "}"

        "QTableWidget:focus {"
        " outline: 0;"
        "}"
        );


    ui->contactsTable->blockSignals(true); // stop signals while filling

    // ---------------------------
    // Fill table
    // ---------------------------
    for (int i = 0; i < list.size(); i++) {
        // Name
        QTableWidgetItem *nameItem = new QTableWidgetItem(list[i].GetName());
        nameItem->setData(Qt::UserRole, list[i].GetId());
        nameItem->setFlags(nameItem->flags() & ~Qt::ItemIsEditable);
        nameItem->setTextAlignment(Qt::AlignVCenter | Qt::AlignLeft);
        nameItem->setFont(QFont("Arial", 8)); // smaller text

        // Number
        QTableWidgetItem *numberItem = new QTableWidgetItem(list[i].GetNumber());
        numberItem->setFlags(numberItem->flags() & ~Qt::ItemIsEditable);
        numberItem->setTextAlignment(Qt::AlignVCenter | Qt::AlignLeft);
        numberItem->setFont(QFont("Arial", 8)); // smaller text

        ui->contactsTable->setItem(i, 0, nameItem);
        ui->contactsTable->setItem(i, 1, numberItem);
        ui->contactsTable->setRowHeight(i, 28);
        ui->contactsTable->setVerticalScrollBarPolicy(Qt::ScrollBarAsNeeded);
        ui->contactsTable->setHorizontalScrollBarPolicy(Qt::ScrollBarAsNeeded); // optional

    }

    ui->contactsTable->blockSignals(false);
    ui->contactsTable->setFocusPolicy(Qt::NoFocus);


    // ---------------------------
    // Optional: page slide animation
    // ---------------------------
    QPropertyAnimation *animation = new QPropertyAnimation(ui->stackedWidget, "pos");
    animation->setDuration(300);
    animation->setStartValue(QPoint(400, 0));
    animation->setEndValue(QPoint(0, 0));
    animation->start();

    // ---------------------------
    // Optional: fade-in table
    // ---------------------------
    QGraphicsOpacityEffect *effect = new QGraphicsOpacityEffect(ui->contactsTable);
    ui->contactsTable->setGraphicsEffect(effect);
    QPropertyAnimation *fade = new QPropertyAnimation(effect, "opacity");
    fade->setDuration(300);
    fade->setStartValue(0);
    fade->setEndValue(1);
    fade->start(QAbstractAnimation::DeleteWhenStopped);
}





//
// ─── SHOW ALL CONTACTS ──────Delete──────Edit─────────────────────
//

void MainWindow::on_btnDl_clicked()
{
    int row = ui->contactsTable->currentRow();
    if (row < 0) return;

    QString name = ui->contactsTable->item(row, 0)->text();

    int id = ui->contactsTable->item(row, 0)->data(Qt::UserRole).toInt();

    if(manager.deleteContact(id)) {
        loadContacts();

        // Recent Calls-ում փոփոխել միայն անունը
        for(int i = 0; i < recentCalls.size(); ++i) {
            if(recentCalls[i] == name) {
                recentCalls[i] = "Unknown";  // այստեղ անունը Unknown դնում ենք
            }
        }
        updateRecentCallsUI();
    }
}


void MainWindow::on_btnEd_clicked()
{
    int row = ui->contactsTable->currentRow();
    if (row < 0) return;

    if (!editMode) {
        editMode = true;
        editingRow = row;

        // Փոփոխել row-ի բոլոր item-ների flags՝ editable
        for (int col = 0; col < ui->contactsTable->columnCount(); ++col) {
            QTableWidgetItem *item = ui->contactsTable->item(row, col);
            if (item)
                item->setFlags(item->flags() | Qt::ItemIsEditable);
        }

        // table-ը թույլ է տալիս edit անել
        ui->contactsTable->setEditTriggers(QAbstractItemView::SelectedClicked);

        // Ընտրել առաջին սյունը և անմիջապես բացել editor
        ui->contactsTable->setCurrentCell(row, 0);
        ui->contactsTable->editItem(ui->contactsTable->item(row, 0));

    } else {
        // փակել edit-ը
        for (int col = 0; col < ui->contactsTable->columnCount(); ++col) {
            QTableWidgetItem *item = ui->contactsTable->item(editingRow, col);
            if (item)
                item->setFlags(item->flags() & ~Qt::ItemIsEditable);
        }

        editMode = false;
        editingRow = -1;

        // table-ը կրկին դարձնել NoEditTriggers
        ui->contactsTable->setEditTriggers(QAbstractItemView::NoEditTriggers);
    }
}


void MainWindow::on_contactCellChanged(int row, int column)
{
    if (row != editingRow) return; // ուրիշ կոնտակտ չթողնենք edit անել

    QTableWidgetItem *nameItem = ui->contactsTable->item(row, 0);
    QTableWidgetItem *numberItem = ui->contactsTable->item(row, 1);
    if (!nameItem || !numberItem) return;

    int id = nameItem->data(Qt::UserRole).toInt();

    manager.updateContact(id,
                          nameItem->text(),
                          numberItem->text());
}


void MainWindow::goToPageWithAnimation(int pageIndex)
{
    // 1. Ընթացիկ էջի դիրքը
    QRect startRect = ui->stackedWidget->geometry();

    // 2. Նոր էջի դիրքը (դուրս էկրանից)
    QRect endRect = startRect;
    endRect.moveLeft(360); // էկրանի լայնություն

    // 3. Սահմանել animation-ի պարամետրերը
    pageAnimation->setStartValue(startRect);
    pageAnimation->setEndValue(endRect);

    // 4. Պահել նոր էջի ինդեքսը
    nextPageIndex = pageIndex;

    // 5. Սկսել animation
    pageAnimation->start();
}

void MainWindow::onAnimationFinished()
{
    // 1. Փոխել էջը
    ui->stackedWidget->setCurrentIndex(nextPageIndex);

    // 2. Վերադարձնել էջը էկրան
    QPropertyAnimation *animIn = new QPropertyAnimation(ui->stackedWidget, "geometry");
    animIn->setDuration(300);
    animIn->setEasingCurve(QEasingCurve::OutCubic);

    // 3. Սկիզբ - դուրս էկրանից ձախ
    animIn->setStartValue(QRect(-360, 0, 360, 640));
    // 4. Վերջ - նորմալ դիրք
    animIn->setEndValue(QRect(0, 0, 360, 640));

    animIn->start();
}
///----First page --- Unlock
void MainWindow::on_btnUnlock_clicked()
{
    if(ui->editPin->text() == "1234") {
        ui->editPin->clear();

        // Թաքցնել blogLabel-ը հենց հիմա, անկախ animation-ից
        blogLabel->hide();

        goToPageWithAnimation(1); // Home
    } else {
        QMessageBox::warning(this, "Error", "Wrong PIN");
    }
}


////----Second page
void MainWindow::on_btnCamera_clicked()
{
    QMessageBox::information(this, "Camera", "Camera is not implemented yet");
}

void MainWindow::on_btnCalls_clicked()
{
    goToPageWithAnimation(2); // Calls Menu
}

///---Third page
void MainWindow::on_btnBack3_clicked()
{
    goToPageWithAnimation(1);
}

void MainWindow::loadRecentCalls()
{
    for (int i = 0; i < ui->listRecentCalls->count(); ++i) {
        QWidget *w = ui->listRecentCalls->itemWidget(ui->listRecentCalls->item(i));
        if (w) w->deleteLater();
    }
    ui->listRecentCalls->clear();

    for (const QString &name : recentCalls) {
        QWidget *itemWidget = createRecentCallItem(name);
        QListWidgetItem *listItem = new QListWidgetItem(ui->listRecentCalls);
        listItem->setSizeHint(itemWidget->sizeHint());
        ui->listRecentCalls->setItemWidget(listItem, itemWidget);
    }


}



////------Recent calls---
/// -----------------ZANGERI het kapvac ------------
///
void MainWindow::addToRecentCalls(const QString &name)
{
    if(name.isEmpty()) return;

    recentCalls.removeAll(name);
    recentCalls.prepend(name);

    while(recentCalls.size() > 10)
        recentCalls.removeLast();

    manager.saveRecentCalls(name);

    // Update UI with buttons
    updateRecentCallsUI();
}


void MainWindow::updateRecentCallsUI()
{
    // Clear old widgets first
    for (int i = 0; i < ui->listRecentCalls->count(); ++i) {
        QWidget *w = ui->listRecentCalls->itemWidget(ui->listRecentCalls->item(i));
        if (w) w->deleteLater();
    }
    ui->listRecentCalls->clear();

    // Add items with call buttons
    for (const QString &name : recentCalls) {
        QWidget *itemWidget = createRecentCallItem(name);
        QListWidgetItem *listItem = new QListWidgetItem(ui->listRecentCalls);
        listItem->setSizeHint(itemWidget->sizeHint());
        ui->listRecentCalls->setItemWidget(listItem, itemWidget);
    }
}


void MainWindow::on_btnCall_clicked()
{
    // Add current contact to memory list
    addToRecentCalls(currentContact);

    // Go to the call page
    goToPageWithAnimation(2);
}



void MainWindow::on_btnEndCall_clicked()
{
    ui->lblCalling->clear();
    currentContact.clear();
    goToPageWithAnimation(2);
}


void MainWindow::loadCallPage()
{
    updateRecentCallsUI();
}
QWidget* MainWindow::createRecentCallItem(const QString &displayName)
{
    QWidget *itemWidget = new QWidget(this);
    itemWidget->setFixedHeight(35);

    // Set the widget to center its contents
    itemWidget->setStyleSheet("background-color: transparent;");

    QHBoxLayout *layout = new QHBoxLayout(itemWidget);
    layout->setContentsMargins(6, 0, 6, 0);
    layout->setSpacing(8);

    // Add a spacer on the left
    layout->addStretch();

    QLabel *lblName = new QLabel(displayName);
    lblName->setAlignment(Qt::AlignCenter); // Center text in the label
    lblName->setStyleSheet(
    "background-color:222222 ;"   // dark background
    "color: #ffffff;"               // white text
    "border-radius: 0px;"           // keep rounded corners
    "padding: 4px;"
    "font-size: 12px;"
    "font-weight: normal;"
        );

    QPushButton *btnCall = new QPushButton("Call");
    btnCall->setFixedSize(50, 22);
    btnCall->setStyleSheet(
        "background-color: #2ECC71;"    // green button
        "color: #ffffff;"               // white text
        "border-radius: 5px;"
        "padding: 3px 6px;"
        "font-size: 10px;"
        "border: none;"
        );


    ui->contactsTable->setFont(QFont("Segoe UI", 14)); // Was: QFont("Arial", 8)

    // Add the centered label
    layout->addWidget(lblName);

    // Add another spacer on the right
    layout->addStretch();

    layout->addWidget(btnCall);

    connect(btnCall, &QPushButton::clicked, this, [this, displayName]() {
        currentContact = displayName;
        addToRecentCalls(displayName);
        ui->lblCalling->setText("Calling " + displayName + "...");
        goToPageWithAnimation(3);
    });

    return itemWidget;
}



void MainWindow::onContactDeleted(const QString &deletedName)
{
    for (int i = 0; i < ui->listRecentCalls->count(); ++i) {
        QWidget* itemWidget = ui->listRecentCalls->itemWidget(ui->listRecentCalls->item(i));
        if (!itemWidget) continue;

        QLabel* lblName = itemWidget->findChild<QLabel*>();
        if (lblName && lblName->text() == deletedName) {
            lblName->setText("Unknown");  // Անունը փոխում ենք «Unknown»
        }
    }
}

//---Scren---Data-----

QString MainWindow::getCurrentTime()
{
    return QTime::currentTime().toString("HH:mm:ss");
}

QString MainWindow::getCurrentDate()
{
    return QDate::currentDate().toString("dd.MM.yyyy");
}

QString MainWindow::getBatteryStatus()
{
    // Simple placeholder - you can expand later
    return "Battery: 98%";
}


void MainWindow::updateBlogInfo()
{
    if(ui->stackedWidget->currentIndex() != 0) {
        blogLabel->hide();
        return;
    }
    blogLabel->show();

    QString time = getCurrentTime();
    QString date = getCurrentDate();
    QString battery = getBatteryStatus();

    QString info = QString(
                       "<div style='"
                       "font-family: Arial, sans-serif;"
                       "color: white; "
                       "text-align: left;'>"
                       "<div style='font-size:16px; font-weight:bold;'>%1</div>"
                       "<div style='font-size:12px; opacity:0.7;'>%2</div>"
                       "<div style='font-size:12px; font-weight:bold; color:#4CAF50;'>%3</div>"
                       "<span style='font-size:13px;'>🔋</span>"
                       "</div>"
                       ).arg(time).arg(date).arg(battery);

    blogLabel->setText(info);

    blogLabel->setStyleSheet(
        "background-color: rgba(0, 0, 0, 0.4);"  // թափանցիկ մուգ ֆոն
        "border-radius: 10px;"
        "padding: 5px;"
        "color: white;"
        );
}

void MainWindow::on_backfirst_clicked()
{
    goToPageWithAnimation(0); // Calls Menu
}


