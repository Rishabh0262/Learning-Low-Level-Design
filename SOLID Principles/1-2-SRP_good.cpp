#include <iostream>
#include <vector>

using namespace std;

class Product {
    public:
        string name;
        double price;

        Product(string name, double price) {
            this -> name = name;
            this -> price = price;
        }
};

// Correct way would be to separate these responsibilities into different classes.
// 1. Shopping Cart : Should be responsible for 
class ShoppingCart {
    private:
        vector< Product* > products;

    public:
        void addProduct(Product* p) {
            products.push_back(p);
        }
    
        const vector<Product*>& getProducts() {
            return products;
        }

        double calcTotal() {
            double total = 0;
            for (auto p: products) {
                total += p->price;
            }
            return total;
        }
};

// 2. to print Invoice.
class ShoppingCartPrinter {
    private:
        ShoppingCart* cart;

    public:
        ShoppingCartPrinter(ShoppingCart* cart) {
            this -> cart = cart;
        }

        void printInvoice() {
            cout << "Shopping Cart Invoice:\n";
            for (auto p: cart->getProducts()) {
                cout << p->name << " - Rs. " << p->price << endl;
            }
            cout << "Total: Rs. " << cart->calcTotal() << endl;
        }
};

// 3. For Saving cart to DB
class ShoppingCartStorage {
    private:
        ShoppingCart* cart;

    public:
        ShoppingCartStorage(ShoppingCart* cart) {
            this->cart = cart;
        }

        void saveToDB() {
            cout << "Saving shopping cart to DB..." << endl;
        }
};


int main() {
    
    ShoppingCart* cart = new ShoppingCart();

    cart->addProduct(new Product("Mouse", 500));
    cart->addProduct(new Product("Keyboard", 1000));

    ShoppingCartPrinter* printer = new ShoppingCartPrinter(cart);
    printer->printInvoice();

    ShoppingCartStorage* db = new ShoppingCartStorage(cart);
    db->saveToDB();

    return 0;
}

