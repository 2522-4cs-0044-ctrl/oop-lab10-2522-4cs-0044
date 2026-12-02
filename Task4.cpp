#include <iostream>
#include <string>
using namespace std;
// MODEL
class Item {
private:
    string name;
    double price;
    int qty;
public:
    Item() {
        name = "";
        price = 0;
        qty = 0;
    }
Item(string n, double p, int q) {
        name = n;
        price = p;
        qty = q;
    }
double subtotal() const {
        return price * qty;
    }
int getQty() const {
        return qty;
    }
void addQty(int amount) {
        qty += amount;
    }
string getName() const {
        return name;
    }
bool operator==(const Item& other) const {
        return name == other.name;
    }
friend ostream& operator<<(ostream& out, const Item& item) {
        out << item.name << " x" << item.qty
            << " = Rs. " << item.subtotal();
        return out;
    }
};
// MODEL
class Catalog {
private:
    string names[4];
    double prices[4];
public:
    Catalog() {
        names[0] = "Milk";
        prices[0] = 220;
        names[1] = "Bread";
        prices[1] = 100;
        names[2] = "Eggs";
        prices[2] = 30;
        names[3] = "Rice";
        prices[3] = 250;
    }
bool isValid(int number) const {
        return number >= 1 && number <= 4;
    }
Item makeItem(int number, int qty) const {
        return Item(names[number - 1],
                    prices[number - 1], qty);
    }
const string* getNames() const {
        return names;
    }
    int size() const {
        return 4;
    }
};
// MODEL
class Bill {
private:
    Item items[20];
    int count;
public:
    Bill() {
        count = 0;
    }
Bill& operator+=(const Item& item) {
        for (int i = 0; i < count; i++) {
            if (items[i] == item) {
                items[i].addQty(item.getQty());
                return *this;
            }
        }
if (count < 20) {
            items[count] = item;
            count++;
        }

        return *this;
    }
    double total() const {
        double sum = 0;
        for (int i = 0; i < count; i++) {
            sum += items[i].subtotal();
        }
        return sum;
    }
const Item* getItems() const {
        return items;
    }
int size() const {
        return count;
    }
};
// VIEW
class BillView {
public:
    template <typename T>
    void showList(string heading, const T list[], int n) {
        cout << heading << endl;

        for (int i = 0; i < n; i++) {
            cout << "  " << i + 1 << ". "
                 << list[i] << endl;
        }
    }
int askProduct() {
        int number;
        cout << "Product number (0 = finish): ";
        cin >> number;
        return number;
    }
int askQty() {
        int qty;
        cout << "Quantity: ";
        cin >> qty;
        return qty;
    }
void showTotal(double total) {
        cout << "TOTAL: Rs. " << total << endl;
    }
void showMessage(string message) {
        cout << message << endl;
    }
};
// CONTROLLER
class BillController {
private:
    Catalog& catalog;
    Bill& bill;
    BillView& view;
public:
    BillController(Catalog& c, Bill& b, BillView& v)
        : catalog(c), bill(b), view(v) {
    }
void run() {
        view.showList(
            "Products:",
            catalog.getNames(),
            catalog.size()
        );
int number;
    while (true) {
            number = view.askProduct();
            if (number == 0) {
                break;
            }
            if (!catalog.isValid(number)) {
                view.showMessage("No such product");
                continue;
            }
            int qty = view.askQty();
            if (qty <= 0) {
                view.showMessage("Invalid quantity");
                continue;
            }
            Item item = catalog.makeItem(number, qty);
            bill += item;
        }
        view.showList(
            "Your bill:",
            bill.getItems(),
            bill.size()
        );
        view.showTotal(bill.total());
    }
};
// MAIN
int main() {
    Catalog catalog;
    Bill bill;
    BillView view;
    BillController controller(catalog, bill, view);
    controller.run();
    return 0;
}
/*
Check Your Understanding:
1. showList works for Item because operator<< is overloaded.
   Without operator<<, cout cannot print an Item object directly.
2. operator== checks whether product names are the same.
   operator+= combines the quantities of matching products.
3. Catalog is part of the Model because it stores product
   names and prices and creates Item objects.
*/
