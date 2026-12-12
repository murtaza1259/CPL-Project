#ifndef MOBILESHOP_H
#define MOBILESHOP_H

#include <QWidget>
#include <QVector>
#include <QString>

class QLineEdit;
class QSpinBox;
class QTableWidget;
class QLabel;

// One mobile phone (same idea as the struct in the console version)
struct Mobile
{
    int id;
    QString brand;
    QString model;
    int price;
    int quantity;
};

class MobileShop : public QWidget
{
    Q_OBJECT

public:
    MobileShop(QWidget *parent = nullptr);

private slots:
    void addMobile();
    void updateMobile();
    void deleteMobile();
    void sellMobile();
    void searchMobile(const QString &text);
    void rowSelected();
    void clearForm();
    void resetSales();

private:
    void saveData();
    void loadData();
    void showTable();
    void updateSalesLabel();
    int findMobile(int id);
    int selectedRow();
    bool readForm(Mobile &m);

    QVector<Mobile> list;   // replaces the arrays
    int totalSold;
    int totalSales;

    QLineEdit *idEdit;
    QLineEdit *brandEdit;
    QLineEdit *modelEdit;
    QLineEdit *priceEdit;
    QLineEdit *qtyEdit;
    QLineEdit *searchEdit;
    QSpinBox *sellQty;
    QTableWidget *table;
    QLabel *salesLabel;
};

#endif // MOBILESHOP_H
