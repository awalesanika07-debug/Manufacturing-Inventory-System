#include <iostream>
#include <fstream>
#include <string>
#include <iomanip>

using namespace std;

class Inventory {
    int itemID;
    char itemName[30];
    int quantity;
    double price;

public:
    void addNewItem() {
        cout << "\n--- Add New Material ---";
        cout << "\nEnter Material ID: ";
        cin >> itemID;
        cin.ignore();
        cout << "Enter Material Name: ";
        cin.getline(itemName, 30);
        cout << "Enter Quantity: ";
        cin >> quantity;
        cout << "Enter Price per Unit: ";
        cin >> price;
    }

    void displayItem() const {
        cout << setw(10) << itemID 
             << setw(20) << itemName 
             << setw(15) << quantity 
             << setw(15) << price << endl;
    }

    int getItemID() const { return itemID; }
};

void saveToFile() {
    ofstream outFile("inventory.dat", ios::binary | ios::app);
    Inventory item;
    item.addNewItem();
    outFile.write(reinterpret_cast<char*>(&item), sizeof(Inventory));
    outFile.close();
    cout << "\nMaterial added successfully!";
}

void displayAll() {
    ifstream inFile("inventory.dat", ios::binary);
    if (!inFile) {
        cout << "\nNo record found. Add items first.";
        return;
    }
    Inventory item;
    cout << "\n" << string(60, '=') << "\n";
    cout << setw(10) << "ID" << setw(20) << "Material Name" << setw(15) << "Quantity" << setw(15) << "Price\n";
    cout << string(60, '=') << "\n";
    while (inFile.read(reinterpret_cast<char*>(&item), sizeof(Inventory))) {
        item.displayItem();
    }
    cout << string(60, '=') << "\n";
    inFile.close();
}

int main() {
    int choice;
    do {
        cout << "\n\n=== Manufacturing Inventory System ===";
        cout << "\n1. Add New Material Stock";
        cout << "\n2. View Current Inventory Stock";
        cout << "\n3. Exit";
        cout << "\nEnter your choice (1-3): ";
        cin >> choice;

        switch (choice) {
            case 1: saveToFile(); break;
            case 2: displayAll(); break;
            case 3: cout << "\nExiting System. Thank you!"; break;
            default: cout << "\nInvalid choice! Try again.";
        }
    } while (choice != 3);
    return 0;
}
