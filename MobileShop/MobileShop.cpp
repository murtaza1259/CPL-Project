#include <iostream>
#include <string>
#include <fstream>
using namespace std;

// Global variables
int mobileId[100];
string brand[100];
string model[100];
int price[100];
int quantity[100];
int total = 0;
int totalSold = 0, totalSales = 0;

// Function to find a mobile by its ID (returns -1 if not found)
int findMobile(int id)
{
    for (int i = 0; i < total; i++)
    {
        if (mobileId[i] == id)
        {
            return i;
        }
    }
    return -1;
}

// Function to save all data to file
void saveData()
{
    ofstream out("mobiles.txt");

    out << totalSold << " " << totalSales << endl;

    for (int i = 0; i < total; i++)
    {
        out << mobileId[i] << " " << brand[i] << " " << model[i]
            << " " << price[i] << " " << quantity[i] << endl;
    }

    out.close();
}

// Function to load all data from file
void loadData()
{
    ifstream in("mobiles.txt");

    if (!in)
    {
        return;   // no file yet (first run)
    }

    in >> totalSold >> totalSales;

    int id, p, q;
    string b, m;

    while (total < 100 && in >> id >> b >> m >> p >> q)
    {
        if (id > 0)   // ignore empty or damaged records
        {
            mobileId[total] = id;
            brand[total] = b;
            model[total] = m;
            price[total] = p;
            quantity[total] = q;
            total++;
        }
    }

    in.close();
}

// Function to add a new mobile
void addMobile()
{
    if (total >= 100)
    {
        cout << "\nStock is full!\n";
        return;
    }

    int id;
    cout << "\nEnter Mobile ID: ";
    cin >> id;

    if (findMobile(id) != -1)
    {
        cout << "This ID already exists!\n";
        return;
    }

    mobileId[total] = id;

    cout << "Enter Brand: ";
    cin >> brand[total];

    cout << "Enter Model: ";
    cin >> model[total];

    cout << "Enter Price: Rs. ";
    cin >> price[total];

    cout << "Enter Quantity: ";
    cin >> quantity[total];

    if (price[total] > 0 && quantity[total] >= 0)
    {
        total++;
        saveData();
        cout << "\nMobile Added Successfully!\n";
    }
    else
    {
        cout << "\nInvalid Price or Quantity!\n";
    }
}

// Function to view all mobiles
void viewMobiles()
{
    if (total == 0)
    {
        cout << "\nNo Mobiles in Stock!\n";
        return;
    }

    cout << "\n========== ALL MOBILES ==========\n";

    for (int i = 0; i < total; i++)
    {
        cout << i + 1 << ". ID: " << mobileId[i]
             << " | " << brand[i] << " " << model[i]
             << " | Rs. " << price[i]
             << " | Stock: " << quantity[i] << endl;
    }
}

// Function to search mobiles by brand
void searchMobile()
{
    string name;
    bool found = false;

    cout << "\nEnter Brand to Search: ";
    cin >> name;

    for (int i = 0; i < total; i++)
    {
        if (brand[i] == name)
        {
            cout << "ID: " << mobileId[i]
                 << " | " << brand[i] << " " << model[i]
                 << " | Rs. " << price[i]
                 << " | Stock: " << quantity[i] << endl;
            found = true;
        }
    }

    if (!found)
    {
        cout << "No mobile found with this brand!\n";
    }
}

// Function to update price and stock
void updateMobile()
{
    int id;
    cout << "\nEnter Mobile ID to Update: ";
    cin >> id;

    int pos = findMobile(id);

    if (pos == -1)
    {
        cout << "Mobile not found!\n";
        return;
    }

    cout << "Enter New Price: Rs. ";
    cin >> price[pos];

    cout << "Enter New Quantity: ";
    cin >> quantity[pos];

    saveData();
    cout << "\nMobile Updated Successfully!\n";
}

// Function to delete a mobile
void deleteMobile()
{
    int id;
    cout << "\nEnter Mobile ID to Delete: ";
    cin >> id;

    int pos = findMobile(id);

    if (pos == -1)
    {
        cout << "Mobile not found!\n";
        return;
    }

    // Move all next mobiles one step back
    for (int i = pos; i < total - 1; i++)
    {
        mobileId[i] = mobileId[i + 1];
        brand[i] = brand[i + 1];
        model[i] = model[i + 1];
        price[i] = price[i + 1];
        quantity[i] = quantity[i + 1];
    }

    total--;
    saveData();
    cout << "\nMobile Deleted Successfully!\n";
}

// Function to sell a mobile and print the bill
void sellMobile()
{
    int id, qty;

    cout << "\nEnter Mobile ID to Sell: ";
    cin >> id;

    int pos = findMobile(id);

    if (pos == -1)
    {
        cout << "Mobile not found!\n";
        return;
    }

    cout << "Enter Quantity: ";
    cin >> qty;

    if (qty <= 0 || qty > quantity[pos])
    {
        cout << "Invalid quantity or not enough stock!\n";
        return;
    }

    int bill = qty * price[pos];

    quantity[pos] -= qty;
    totalSold += qty;
    totalSales += bill;
    saveData();

    cout << "\n========== BILL ==========\n";
    cout << "Item     : " << brand[pos] << " " << model[pos] << endl;
    cout << "Price    : Rs. " << price[pos] << endl;
    cout << "Quantity : " << qty << endl;
    cout << "Total    : Rs. " << bill << endl;
    cout << "==========================\n";
}

// Function to show sales report
void salesReport()
{
    cout << "\n========== SALES REPORT ==========\n";
    cout << "Mobiles Sold: " << totalSold << endl;
    cout << "Total Sales: Rs. " << totalSales << endl;
}

// Main function
int main()
{
    int choice;

    loadData();

    cout << "========================================\n";
    cout << "     MOBILE SHOP MANAGEMENT SYSTEM\n";
    cout << "========================================\n";

    do
    {
        cout << "\n1. Add Mobile";
        cout << "\n2. View All Mobiles";
        cout << "\n3. Search Mobile";
        cout << "\n4. Update Mobile";
        cout << "\n5. Delete Mobile";
        cout << "\n6. Sell Mobile";
        cout << "\n7. Sales Report";
        cout << "\n8. Exit";

        cout << "\n\nEnter Your Choice: ";
        cin >> choice;

        switch (choice)
        {
            case 1:
                addMobile();
                break;

            case 2:
                viewMobiles();
                break;

            case 3:
                searchMobile();
                break;

            case 4:
                updateMobile();
                break;

            case 5:
                deleteMobile();
                break;

            case 6:
                sellMobile();
                break;

            case 7:
                salesReport();
                break;

            case 8:
                cout << "\nThank You for Using Mobile Shop System!\n";
                break;

            default:
                cout << "\nInvalid Choice! Please Try Again.\n";
        }

    } while (choice != 8);

    return 0;
}
