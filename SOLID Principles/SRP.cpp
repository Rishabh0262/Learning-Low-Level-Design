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

        // responsibility 1
        double calcTotal() {
            double total = 0;
            for (auto p: products) {
                total += p->price;
            }
            return total;
        }

        // responsibility 2
        void printInvoice() {
            cout << "Shopping Cart Invoice:\n";
            for (auto p: products) {
                cout << p->name << " - Rs " << p->price << endl;
            }
            cout << "Total: Rs " << calcTotal() << endl;
        }

        // responsibility 3
        void saveToDB() {
            cout << "Saving Shopping Cart to DB..." << endl;
        }
};


int main() {
    
    ShoppingCart* cart = new ShoppingCart();

    cart->addProduct(new Product("Mouse", 500));
    cart->addProduct(new Product("Keyboard", 1000));

    cart->printInvoice();
    cart->saveToDB();

    return 0;
}

