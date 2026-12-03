#include <iostream>
#include <vector>
#include <map>
#include <set>
#include <queue>
#include <algorithm>

using namespace std;

struct Product {
    int id;
    string name, category;
    double price, discount;
};

struct Compare {
    bool operator()(Product a, Product b) {
        return a.discount < b.discount;
    }
};

int main() {
    map<int, Product> catalog;
    vector<Product> cart;
    set<string> categories;
    priority_queue<Product, vector<Product>, Compare> featured;

    catalog[1] = {1, "Laptop", "Electronics", 55000, 10};
    catalog[2] = {2, "Headphones", "Electronics", 2000, 15};
    catalog[3] = {3, "Shoes", "Fashion", 3000, 20};
    catalog[4] = {4, "Watch", "Accessories", 5000, 25};
    catalog[5] = {5, "Keyboard", "Electronics", 1500, 5};

    for (auto p : catalog) {
        categories.insert(p.second.category);
        featured.push(p.second);
    }

    cout << "========== PRODUCT CATALOG ==========\n";

    for (auto p : catalog) {
        cout << p.second.id << ". " << p.second.name
             << " - Rs." << p.second.price
             << " (" << p.second.discount << "% off)\n";
    }

    cart.push_back(catalog[1]);
    cart.push_back(catalog[2]);
    cart.push_back(catalog[3]);

    cout << "\n========== PRODUCT CATEGORIES ==========\n";

    for (string c : categories)
        cout << c << endl;

    cout << "\n========== FEATURED PRODUCTS ==========\n";

    while (!featured.empty()) {
        Product p = featured.top();

        cout << p.name << " - " << p.discount << "% discount\n";

        featured.pop();
    }

    sort(cart.begin(), cart.end(),
         [](Product a, Product b) {
             return a.price < b.price;
         });

    cout << "\n========== CART (SORTED BY PRICE) ==========\n";

    for (Product p : cart)
        cout << p.name << " - Rs." << p.price << endl;

    auto it = find_if(catalog.begin(), catalog.end(),
        [](const pair<const int, Product>& p) {
            return p.second.name == "Shoes";
        });

    cout << "\n========== PRODUCT SEARCH ==========\n";

    if (it != catalog.end())
        cout << "Product Found: " << it->second.name << endl;
    else
        cout << "Product Not Found!\n";

    cout << "\n========== CATEGORY-WISE CART COUNT ==========\n";

    for (string c : categories) {
        int count = count_if(cart.begin(), cart.end(),
            [c](Product p) {
                return p.category == c;
            });

        cout << c << ": " << count << " products\n";
    }

    cout << "\n========== SHOPPING INVOICE ==========\n";

    double total = 0, savings = 0;

    for (Product p : cart) {
        double discountAmount = p.price * p.discount / 100;
        double finalPrice = p.price - discountAmount;

        cout << p.name << " - Rs." << p.price
             << " - Discount: " << p.discount << "%"
             << " - Final: Rs." << finalPrice << endl;

        total += finalPrice;
        savings += discountAmount;
    }

    cout << "--------------------------------------\n";
    cout << "Total Savings : Rs." << savings << endl;
    cout << "Final Amount  : Rs." << total << endl;
    cout << "======================================\n";

    return 0;
}
