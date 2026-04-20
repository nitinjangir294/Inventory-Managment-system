#include <iostream>
#include <fstream>
#include <iomanip>
#include <cstring>
#include <vector>
#include <algorithm>
#include <map>
using namespace std;

class Product {
public:
    int id, qty;
    char name[50], cat[30];
    float price;

    void input() {
        cout << "Enter ID: ";
        cin >> id;
        cin.ignore();

        cout << "Enter Name: ";
        cin.getline(name, 50);

        cout << "Enter Category: ";
        cin.getline(cat, 30);

        cout << "Enter Quantity: ";
        cin >> qty;

        cout << "Enter Price: ";
        cin >> price;

        if (qty < 0 || price < 0) {
            cout << "Invalid input!\n";
            qty = 0;
            price = 0;
        }
    }

    void display() const {
        cout << left << setw(8) << id
             << setw(20) << name
             << setw(15) << cat
             << setw(8) << qty
             << "$" << fixed << setprecision(2) << price << endl;
    }
};

// 🔹 Load
vector<Product> loadAll() {
    vector<Product> v;
    Product p;

    ifstream f("inv.dat", ios::binary);
    if (!f) return v;

    while (f.read((char*)&p, sizeof(p)))
        v.push_back(p);

    return v;
}

// 🔹 Save
void saveAll(const vector<Product>& v) {
    ofstream f("inv.dat", ios::binary);
    for (auto& p : v)
        f.write((char*)&p, sizeof(p));
}

int countProducts() {
    return loadAll().size();
}

// 🔹 Add
void add() {
    Product p;
    p.input();

    auto v = loadAll();
    for (auto &x : v) {
        if (x.id == p.id) {
            cout << "❌ Duplicate ID!\n";
            return;
        }
    }

    ofstream f("inv.dat", ios::binary | ios::app);
    f.write((char*)&p, sizeof(p));
    cout << "✅ Added!\n";
}

// 🔹 View
void view() {
    auto v = loadAll();

    cout << "\nID      Name                Category        Qty     Price\n";
    cout << string(65, '-') << endl;

    for (auto& p : v)
        p.display();

    cout << "Total: " << v.size() << " products\n";
}

// 🔹 Search
void search() {
    auto v = loadAll();
    int ch;
    cout << "1.ID 2.Name 3.Category: ";
    cin >> ch;

    bool found = false;

    if (ch == 1) {
        int id;
        cin >> id;
        for (auto& p : v)
            if (p.id == id) { p.display(); found = true; }
    } else {
        char str[50];
        cin.ignore();
        cin.getline(str, 50);

        for (auto& p : v)
            if ((ch==2 && strstr(p.name,str)) || (ch==3 && strstr(p.cat,str)))
                { p.display(); found = true; }
    }

    if (!found) cout << "❌ Not found!\n";
}

// 🔹 Update
void update() {
    auto v = loadAll();
    int id;
    cout << "Enter ID: ";
    cin >> id;

    for (auto& p : v) {
        if (p.id == id) {
            cout << "New Qty Price: ";
            cin >> p.qty >> p.price;
            saveAll(v);
            cout << "✅ Updated!\n";
            return;
        }
    }
    cout << "❌ Not found!\n";
}

// 🔹 Delete
void del() {
    auto v = loadAll();
    int id;
    cout << "Enter ID: ";
    cin >> id;

    bool found = false;

    v.erase(remove_if(v.begin(), v.end(),
        [&](Product p){
            if (p.id == id) { found = true; return true; }
            return false;
        }), v.end());

    saveAll(v);
    cout << (found ? "✅ Deleted!\n" : "❌ Not found!\n");
}

// 🔹 Low Stock
void lowStock() {
    auto v = loadAll();
    int th;
    cout << "Threshold: ";
    cin >> th;

    for (auto& p : v)
        if (p.qty <= th)
            p.display();
}

// 🔹 Sort
void sortView() {
    auto v = loadAll();
    int ch;
    cout << "1.ID 2.Name 3.Price 4.Qty 5.Category: ";
    cin >> ch;

    sort(v.begin(), v.end(), [ch](Product a, Product b){
        if (ch==1) return a.id < b.id;
        if (ch==2) return strcmp(a.name,b.name)<0;
        if (ch==3) return a.price < b.price;
        if (ch==4) return a.qty < b.qty;
        return strcmp(a.cat,b.cat)<0;
    });

    for (auto& p : v)
        p.display();
}

// 🔹 Report
void report() {
    auto v = loadAll();

    if (v.empty()) {
        cout << "No products!\n";
        return;
    }

    float total=0; int items=0;
    map<string,pair<int,float>> cats;

    Product *maxP=&v[0], *minP=&v[0];

    for (auto& p : v) {
        total += p.qty * p.price;
        items += p.qty;

        cats[p.cat].first += p.qty;
        cats[p.cat].second += p.qty * p.price;

        if (p.price > maxP->price) maxP = &p;
        if (p.price < minP->price) minP = &p;
    }

    cout << "\n=== REPORT ===\n";
    cout << "Products: " << v.size() << "\nItems: " << items
         << "\nValue: $" << total
         << "\nAvg: $" << (items?total/items:0) << endl;

    cout << "\nMost Expensive: " << maxP->name;
    cout << "\nCheapest: " << minP->name;

    cout << "\n\nCategory Analysis:\n";
    for (auto& c : cats)
        cout << c.first << ": " << c.second.first
             << " items, $" << c.second.second << endl;
}

// 🔹 Bulk Update
void bulkUpdate() {
    auto v = loadAll();
    float pct;
    cout << "Price change %: ";
    cin >> pct;

    for (auto& p : v)
        p.price *= (1 + pct/100);

    saveAll(v);
    cout << "Updated all products!\n";
}

// 🔹 Export CSV
void exportCSV() {
    ofstream csv("report.csv");

    csv << "ID,Name,Category,Quantity,Price,Value\n";

    for (auto& p : loadAll())
        csv << p.id << ",\"" << p.name << "\",\"" << p.cat
            << "\"," << p.qty << "," << p.price
            << "," << p.qty*p.price << "\n";

    cout << "Exported!\n";
}

// 🔹 Backup
void backup() {
    ifstream s("inv.dat", ios::binary);
    ofstream d("backup.dat", ios::binary);
    d << s.rdbuf();
    cout << "Backup done!\n";
}

// 🔹 Restore
void restore() {
    ifstream s("backup.dat", ios::binary);
    ofstream d("inv.dat", ios::binary);
    d << s.rdbuf();
    cout << "Restored!\n";
}

// 🔹 Main
int main() {
    string pass;
    cout << "Enter Password: ";
    cin >> pass;

    if (pass != "admin") {
        cout << "Denied!\n";
        return 0;
    }

    int ch;
    do {
        cout << "\n========================================\n";
        cout << "        INVENTORY MANAGEMENT SYSTEM\n";
        cout << "========================================\n";
        cout << "Total Products: " << countProducts() << "\n\n";

        cout << " 1. Add Product\n";
        cout << " 2. View All Products\n";
        cout << " 3. Search Product\n";
        cout << " 4. Update Product\n";
        cout << " 5. Delete Product\n";
        cout << " 6. Low Stock Alert\n";
        cout << " 7. Sort Products\n";
        cout << " 8. Generate Report\n";
        cout << " 9. Bulk Price Update\n";
        cout << "10. Export to CSV\n";
        cout << "11. Backup Data\n";
        cout << "12. Restore Data\n";
        cout << " 0. Exit\n";

        cout << "----------------------------------------\n";
        cout << "Enter your choice: ";
        cin >> ch;

        switch(ch) {
            case 1: add(); break;
            case 2: view(); break;
            case 3: search(); break;
            case 4: update(); break;
            case 5: del(); break;
            case 6: lowStock(); break;
            case 7: sortView(); break;
            case 8: report(); break;
            case 9: bulkUpdate(); break;
            case 10: exportCSV(); break;
            case 11: backup(); break;
            case 12: restore(); break;
        }

    } while (ch != 0);

    cout << "Goodbye!\n";
}