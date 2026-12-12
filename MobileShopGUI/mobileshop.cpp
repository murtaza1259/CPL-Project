#include "mobileshop.h"

#include <QLineEdit>
#include <QPushButton>
#include <QSpinBox>
#include <QTableWidget>
#include <QHeaderView>
#include <QLabel>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QFormLayout>
#include <QGridLayout>
#include <QFrame>
#include <QMessageBox>
#include <QFile>
#include <QTextStream>
#include <QCoreApplication>

// File is saved next to the program
static QString filePath()
{
    return QCoreApplication::applicationDirPath() + "/mobiles_gui.txt";
}

// ---------------------------------------------------------
// Constructor: builds the window (buttons, boxes, table)
// ---------------------------------------------------------
MobileShop::MobileShop(QWidget *parent) : QWidget(parent)
{
    totalSold = 0;
    totalSales = 0;

    setWindowTitle("Mobile Shop Management System");
    resize(1200, 680);
    setMinimumSize(1050, 600);
    setObjectName("mainWindow");                  // used by the style sheet below
    setAttribute(Qt::WA_StyledBackground, true);  // lets the window show its background colour

    // ----- Title bar at the top -----
    QLabel *titleLabel = new QLabel("Mobile Shop Management System");
    titleLabel->setObjectName("titleLabel");
    titleLabel->setAlignment(Qt::AlignCenter);

    // ----- Input boxes -----
    idEdit = new QLineEdit;
    brandEdit = new QLineEdit;
    modelEdit = new QLineEdit;
    priceEdit = new QLineEdit;
    qtyEdit = new QLineEdit;

    idEdit->setPlaceholderText("e.g. 101");
    brandEdit->setPlaceholderText("e.g. Samsung");
    modelEdit->setPlaceholderText("e.g. Galaxy A15");
    priceEdit->setPlaceholderText("e.g. 45000");
    qtyEdit->setPlaceholderText("e.g. 10");

    // Every input box is at least this tall, so the text is never cut off
    idEdit->setMinimumHeight(40);
    brandEdit->setMinimumHeight(40);
    modelEdit->setMinimumHeight(40);
    priceEdit->setMinimumHeight(40);
    qtyEdit->setMinimumHeight(40);

    QFormLayout *form = new QFormLayout;
    form->setVerticalSpacing(14);
    form->setHorizontalSpacing(16);
    form->setLabelAlignment(Qt::AlignLeft | Qt::AlignVCenter);
    form->addRow("Mobile ID:", idEdit);
    form->addRow("Brand:", brandEdit);
    form->addRow("Model:", modelEdit);
    form->addRow("Price (Rs.):", priceEdit);
    form->addRow("Quantity:", qtyEdit);

    // ----- Buttons (each one has a name so it can get its own colour) -----
    QPushButton *addBtn = new QPushButton("Add Mobile");
    QPushButton *updateBtn = new QPushButton("Update Selected");
    QPushButton *deleteBtn = new QPushButton("Delete Selected");
    QPushButton *clearBtn = new QPushButton("Clear Form");

    addBtn->setObjectName("addBtn");
    updateBtn->setObjectName("updateBtn");
    deleteBtn->setObjectName("deleteBtn");
    clearBtn->setObjectName("clearBtn");

    addBtn->setMinimumHeight(42);
    updateBtn->setMinimumHeight(42);
    deleteBtn->setMinimumHeight(42);
    clearBtn->setMinimumHeight(42);

    addBtn->setCursor(Qt::PointingHandCursor);
    updateBtn->setCursor(Qt::PointingHandCursor);
    deleteBtn->setCursor(Qt::PointingHandCursor);
    clearBtn->setCursor(Qt::PointingHandCursor);

    QGridLayout *buttonGrid = new QGridLayout;
    buttonGrid->setSpacing(12);
    buttonGrid->addWidget(addBtn, 0, 0);
    buttonGrid->addWidget(updateBtn, 0, 1);
    buttonGrid->addWidget(deleteBtn, 1, 0);
    buttonGrid->addWidget(clearBtn, 1, 1);

    // ----- Left card: Mobile Details -----
    QLabel *detailsTitle = new QLabel("Mobile Details");
    detailsTitle->setObjectName("cardTitle");

    QVBoxLayout *detailsLayout = new QVBoxLayout;
    detailsLayout->setContentsMargins(22, 20, 22, 22);
    detailsLayout->setSpacing(18);
    detailsLayout->addWidget(detailsTitle);
    detailsLayout->addLayout(form);
    detailsLayout->addLayout(buttonGrid);

    QFrame *detailsCard = new QFrame;
    detailsCard->setObjectName("card");
    detailsCard->setFixedWidth(420);
    detailsCard->setLayout(detailsLayout);

    // ----- Search box -----
    searchEdit = new QLineEdit;
    searchEdit->setPlaceholderText("Search by brand or model...");
    searchEdit->setMinimumHeight(40);

    // ----- Table -----
    table = new QTableWidget;
    table->setColumnCount(5);
    table->setHorizontalHeaderLabels(QStringList() << "ID" << "Brand" << "Model" << "Price" << "Stock");
    table->setSelectionBehavior(QAbstractItemView::SelectRows);
    table->setSelectionMode(QAbstractItemView::SingleSelection);
    table->setEditTriggers(QAbstractItemView::NoEditTriggers);
    table->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
    table->horizontalHeader()->setDefaultAlignment(Qt::AlignLeft | Qt::AlignVCenter);
    table->horizontalHeader()->setHighlightSections(false);
    table->setAlternatingRowColors(true);               // every second row is slightly grey
    table->setShowGrid(false);
    table->verticalHeader()->setVisible(false);         // hide the row numbers
    table->verticalHeader()->setDefaultSectionSize(42); // taller rows

    // ----- Sell area (bottom of the list card) -----
    QFrame *divider = new QFrame;
    divider->setObjectName("divider");
    divider->setFixedHeight(1);

    sellQty = new QSpinBox;
    sellQty->setMinimum(1);
    sellQty->setMaximum(10000);
    sellQty->setMinimumHeight(40);
    sellQty->setFixedWidth(120);

    QPushButton *sellBtn = new QPushButton("Sell Selected Mobile");
    sellBtn->setObjectName("sellBtn");
    sellBtn->setMinimumHeight(42);
    sellBtn->setMinimumWidth(240);
    sellBtn->setCursor(Qt::PointingHandCursor);
    sellBtn->setToolTip("Click a mobile in the table first");

    QHBoxLayout *sellRow = new QHBoxLayout;
    sellRow->setSpacing(12);
    sellRow->addWidget(new QLabel("Quantity to sell:"));
    sellRow->addWidget(sellQty);
    sellRow->addStretch();
    QPushButton *resetBtn = new QPushButton("Reset Sales");
    resetBtn->setObjectName("clearBtn");   // reuses the white outlined style
    resetBtn->setMinimumHeight(42);
    resetBtn->setCursor(Qt::PointingHandCursor);
    sellRow->addWidget(resetBtn);
    sellRow->addWidget(sellBtn);

    // ----- Right card: Mobile List -----
    QLabel *listTitle = new QLabel("Mobile List");
    listTitle->setObjectName("cardTitle");

    QVBoxLayout *listLayout = new QVBoxLayout;
    listLayout->setContentsMargins(22, 20, 22, 22);
    listLayout->setSpacing(14);
    listLayout->addWidget(listTitle);
    listLayout->addWidget(searchEdit);
    listLayout->addWidget(table, 1);
    listLayout->addWidget(divider);
    listLayout->addLayout(sellRow);

    QFrame *listCard = new QFrame;
    listCard->setObjectName("card");
    listCard->setLayout(listLayout);

    // ----- Sales report label (bar at the bottom) -----
    salesLabel = new QLabel;
    salesLabel->setObjectName("salesLabel");
    salesLabel->setAlignment(Qt::AlignCenter);

    // ----- Put everything together -----
    QVBoxLayout *leftColumn = new QVBoxLayout;
    leftColumn->addWidget(detailsCard);
    leftColumn->addStretch();

    QHBoxLayout *bodyLayout = new QHBoxLayout;
    bodyLayout->setContentsMargins(24, 22, 24, 22);
    bodyLayout->setSpacing(24);
    bodyLayout->addLayout(leftColumn);
    bodyLayout->addWidget(listCard, 1);

    QVBoxLayout *mainLayout = new QVBoxLayout;
    mainLayout->setContentsMargins(0, 0, 0, 0);
    mainLayout->setSpacing(0);
    mainLayout->addWidget(titleLabel);
    mainLayout->addLayout(bodyLayout, 1);
    mainLayout->addWidget(salesLabel);
    setLayout(mainLayout);

    // ----- Colours and fonts (like CSS for the window) -----
    setStyleSheet(R"(
        QWidget#mainWindow {
            background-color: #f1f5f9;
            font-family: "Segoe UI", Arial, sans-serif;
            font-size: 14px;
        }

        /* Top and bottom bars */
        QLabel#titleLabel {
            background-color: qlineargradient(x1:0, y1:0, x2:1, y2:0,
                                              stop:0 #1e3a5f, stop:1 #2c5282);
            color: white;
            font-size: 22px;
            font-weight: bold;
            padding: 12px;
        }
        QLabel#salesLabel {
            background-color: qlineargradient(x1:0, y1:0, x2:1, y2:0,
                                              stop:0 #1e3a5f, stop:1 #2c5282);
            color: white;
            font-size: 15px;
            font-weight: bold;
            padding: 11px;
        }

        /* White cards */
        QFrame#card {
            background-color: white;
            border: 1px solid #e2e8f0;
            border-radius: 12px;
        }
        QFrame#divider {
            background-color: #e2e8f0;
            border: none;
        }

        /* Text */
        QLabel {
            color: #334155;
            font-size: 14px;
            font-weight: normal;
            background: transparent;
        }
        QLabel#cardTitle {
            color: #0f172a;
            font-size: 18px;
            font-weight: bold;
        }

        /* Input boxes */
        QLineEdit, QSpinBox {
            background-color: white;
            color: #0f172a;
            border: 1px solid #cbd5e1;
            border-radius: 8px;
            padding: 6px 12px;
            font-size: 14px;
            font-weight: normal;
            selection-background-color: #2563eb;
            selection-color: white;
        }
        QLineEdit {
            placeholder-text-color: #94a3b8;
        }
        QLineEdit:hover, QSpinBox:hover {
            border: 1px solid #94a3b8;
        }
        QLineEdit:focus, QSpinBox:focus {
            border: 1px solid #2563eb;
        }

        /* Table */
        QTableWidget {
            background-color: white;
            alternate-background-color: #f8fafc;
            color: #0f172a;
            border: 1px solid #e2e8f0;
            font-size: 14px;
            font-weight: normal;
            outline: 0;
            selection-background-color: #2563eb;
            selection-color: white;
        }
        QTableWidget::item {
            padding: 0px 10px;
            border: none;
        }
        QTableWidget::item:selected {
            background-color: #2563eb;
            color: white;
        }
        QHeaderView::section {
            background-color: #f1f5f9;
            color: #475569;
            border: none;
            border-bottom: 1px solid #e2e8f0;
            padding: 10px;
            font-size: 13px;
            font-weight: bold;
        }

        /* Buttons */
        QPushButton {
            background-color: #2563eb;
            color: white;
            border: none;
            border-radius: 8px;
            padding: 9px 16px;
            font-size: 14px;
            font-weight: bold;
        }
        QPushButton:hover   { background-color: #1d4ed8; }
        QPushButton:pressed { background-color: #1e40af; }

        QPushButton#addBtn          { background-color: #059669; }
        QPushButton#addBtn:hover    { background-color: #047857; }
        QPushButton#addBtn:pressed  { background-color: #065f46; }

        QPushButton#updateBtn         { background-color: #2563eb; }
        QPushButton#updateBtn:hover   { background-color: #1d4ed8; }
        QPushButton#updateBtn:pressed { background-color: #1e40af; }

        QPushButton#deleteBtn         { background-color: #dc2626; }
        QPushButton#deleteBtn:hover   { background-color: #b91c1c; }
        QPushButton#deleteBtn:pressed { background-color: #991b1b; }

        QPushButton#clearBtn {
            background-color: white;
            color: #334155;
            border: 1px solid #cbd5e1;
        }
        QPushButton#clearBtn:hover   { background-color: #f1f5f9; }
        QPushButton#clearBtn:pressed { background-color: #e2e8f0; }

        QPushButton#sellBtn         { background-color: #ea580c; }
        QPushButton#sellBtn:hover   { background-color: #c2410c; }
        QPushButton#sellBtn:pressed { background-color: #9a3412; }

        /* Pop-up windows */
        QMessageBox { background-color: #f1f5f9; }
        QMessageBox QLabel { color: #1f2937; font-size: 14px; }
    )");

    // Connect buttons to functions (this replaces the console menu)
    connect(addBtn, &QPushButton::clicked, this, &MobileShop::addMobile);
    connect(updateBtn, &QPushButton::clicked, this, &MobileShop::updateMobile);
    connect(deleteBtn, &QPushButton::clicked, this, &MobileShop::deleteMobile);
    connect(clearBtn, &QPushButton::clicked, this, &MobileShop::clearForm);
    connect(sellBtn, &QPushButton::clicked, this, &MobileShop::sellMobile);
    connect(searchEdit, &QLineEdit::textChanged, this, &MobileShop::searchMobile);
    connect(table, &QTableWidget::itemSelectionChanged, this, &MobileShop::rowSelected);
    connect(resetBtn, &QPushButton::clicked, this, &MobileShop::resetSales);

    loadData();
    showTable();
    updateSalesLabel();
}

// ---------------------------------------------------------
// Helper functions
// ---------------------------------------------------------
int MobileShop::findMobile(int id)
{
    for (int i = 0; i < list.size(); i++)
    {
        if (list[i].id == id)
        {
            return i;
        }
    }
    return -1;
}

int MobileShop::selectedRow()
{
    QList<QTableWidgetSelectionRange> ranges = table->selectedRanges();
    if (ranges.isEmpty())
    {
        return -1;
    }
    return ranges.first().topRow();
}

// Reads and checks the form boxes
bool MobileShop::readForm(Mobile &m)
{
    bool okId, okPrice, okQty;

    m.id = idEdit->text().toInt(&okId);
    m.brand = brandEdit->text().trimmed();
    m.model = modelEdit->text().trimmed();
    m.price = priceEdit->text().toInt(&okPrice);
    m.quantity = qtyEdit->text().toInt(&okQty);

    if (!okId || m.id <= 0)
    {
        QMessageBox::warning(this, "Invalid Input", "ID must be a positive number.");
        return false;
    }
    if (m.brand.isEmpty() || m.model.isEmpty())
    {
        QMessageBox::warning(this, "Invalid Input", "Brand and Model cannot be empty.");
        return false;
    }
    if (m.brand.contains('|') || m.model.contains('|'))
    {
        QMessageBox::warning(this, "Invalid Input", "The | character is not allowed.");
        return false;
    }
    if (!okPrice || m.price <= 0)
    {
        QMessageBox::warning(this, "Invalid Input", "Price must be a positive number.");
        return false;
    }
    if (!okQty || m.quantity < 0)
    {
        QMessageBox::warning(this, "Invalid Input", "Quantity must be 0 or more.");
        return false;
    }
    return true;
}

// ---------------------------------------------------------
// File handling
// ---------------------------------------------------------
void MobileShop::saveData()
{
    QFile file(filePath());
    if (!file.open(QIODevice::WriteOnly | QIODevice::Text))
    {
        QMessageBox::warning(this, "Error", "Could not save data to file.");
        return;
    }

    QTextStream out(&file);
    out << totalSold << "|" << totalSales << "\n";

    for (int i = 0; i < list.size(); i++)
    {
        out << list[i].id << "|" << list[i].brand << "|" << list[i].model
            << "|" << list[i].price << "|" << list[i].quantity << "\n";
    }
}

void MobileShop::loadData()
{
    QFile file(filePath());
    if (!file.open(QIODevice::ReadOnly | QIODevice::Text))
    {
        return;   // first run: no file yet
    }

    QTextStream in(&file);
    if (in.atEnd())
    {
        return;
    }

    QStringList first = in.readLine().split('|');
    if (first.size() == 2)
    {
        totalSold = first[0].toInt();
        totalSales = first[1].toInt();
    }

    while (!in.atEnd())
    {
        QStringList part = in.readLine().split('|');
        if (part.size() != 5)
        {
            continue;   // skip damaged lines
        }

        Mobile m;
        m.id = part[0].toInt();
        m.brand = part[1];
        m.model = part[2];
        m.price = part[3].toInt();
        m.quantity = part[4].toInt();

        if (m.id > 0)
        {
            list.append(m);
        }
    }
}

// ---------------------------------------------------------
// Showing data on screen
// ---------------------------------------------------------
void MobileShop::showTable()
{
    table->setRowCount(int(list.size()));

    for (int i = 0; i < list.size(); i++)
    {
        table->setItem(i, 0, new QTableWidgetItem(QString::number(list[i].id)));
        table->setItem(i, 1, new QTableWidgetItem(list[i].brand));
        table->setItem(i, 2, new QTableWidgetItem(list[i].model));
        table->setItem(i, 3, new QTableWidgetItem(QString::number(list[i].price)));
        table->setItem(i, 4, new QTableWidgetItem(QString::number(list[i].quantity)));
    }

    searchMobile(searchEdit->text());   // keep the search filter active
}

void MobileShop::updateSalesLabel()
{
    salesLabel->setText("Mobiles Sold: " + QString::number(totalSold)
                        + "     |     Total Sales: Rs. " + QString::number(totalSales));
}

// ---------------------------------------------------------
// Main features (each button calls one of these)
// ---------------------------------------------------------
void MobileShop::addMobile()
{
    Mobile m;
    if (!readForm(m))
    {
        return;
    }

    if (findMobile(m.id) != -1)
    {
        QMessageBox::warning(this, "Duplicate ID", "This ID already exists!");
        return;
    }

    list.append(m);
    saveData();
    showTable();
    clearForm();
}

void MobileShop::updateMobile()
{
    int row = selectedRow();
    if (row == -1)
    {
        QMessageBox::information(this, "Update", "Please select a mobile from the table first.");
        return;
    }

    Mobile m;
    if (!readForm(m))
    {
        return;
    }

    if (m.id != list[row].id)
    {
        QMessageBox::warning(this, "Update", "The ID cannot be changed.");
        return;
    }

    list[row] = m;
    saveData();
    showTable();
    clearForm();
}

void MobileShop::deleteMobile()
{
    int row = selectedRow();
    if (row == -1)
    {
        QMessageBox::information(this, "Delete", "Please select a mobile from the table first.");
        return;
    }

    QMessageBox::StandardButton answer = QMessageBox::question(
        this, "Delete", "Are you sure you want to delete this mobile?");

    if (answer == QMessageBox::Yes)
    {
        list.remove(row);
        saveData();
        showTable();
        clearForm();
    }
}

void MobileShop::sellMobile()
{
    int row = selectedRow();
    if (row == -1)
    {
        QMessageBox::information(this, "Sell", "Please select a mobile from the table first.");
        return;
    }

    int qty = sellQty->value();

    if (qty > list[row].quantity)
    {
        QMessageBox::warning(this, "Sell", "Not enough stock!");
        return;
    }

    int bill = qty * list[row].price;

    list[row].quantity -= qty;
    totalSold += qty;
    totalSales += bill;

    saveData();
    showTable();
    updateSalesLabel();

    QMessageBox::information(this, "Bill",
                             "========== BILL ==========\n"
                             "Item: " + list[row].brand + " " + list[row].model + "\n"
                                                                             "Price: Rs. " + QString::number(list[row].price) + "\n"
                                                                      "Quantity: " + QString::number(qty) + "\n"
                                                          "Total: Rs. " + QString::number(bill) + "\n"
                                                           "==========================");
}

// Hides rows that do not match the search text
void MobileShop::searchMobile(const QString &text)
{
    for (int i = 0; i < list.size(); i++)
    {
        bool match = text.isEmpty()
        || list[i].brand.contains(text, Qt::CaseInsensitive)
            || list[i].model.contains(text, Qt::CaseInsensitive);

        table->setRowHidden(i, !match);
    }
}

// When a table row is clicked, copy its data into the form boxes
void MobileShop::rowSelected()
{
    int row = selectedRow();
    if (row == -1 || row >= list.size())
    {
        return;
    }

    idEdit->setText(QString::number(list[row].id));
    brandEdit->setText(list[row].brand);
    modelEdit->setText(list[row].model);
    priceEdit->setText(QString::number(list[row].price));
    qtyEdit->setText(QString::number(list[row].quantity));
}

void MobileShop::clearForm()
{
    table->clearSelection();
    idEdit->clear();
    brandEdit->clear();
    modelEdit->clear();
    priceEdit->clear();
    qtyEdit->clear();
}
void MobileShop::resetSales()
{
    QMessageBox::StandardButton answer = QMessageBox::question(
        this, "Reset Sales", "Reset Mobiles Sold and Total Sales to zero?");

    if (answer == QMessageBox::Yes)
    {
        totalSold = 0;
        totalSales = 0;
        saveData();
        updateSalesLabel();
    }
}