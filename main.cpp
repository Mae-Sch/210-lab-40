//////////////////////
// Mae Schweller
// COMSC-210 lab 40-42
//////////////////////
#include <iostream>
#include <queue>
#include <stack>
#include <vector>
#include <iomanip>

using namespace std;

struct Product {
    string name;
    string category;
    int price;
};

class Store {
public:
    string name;
    vector<vector<Product>> stock;
    int ID;

    Store(string n, vector<vector<Product>> s, int d){
        name = n;
        stock = s;
        // using nagative value to make initializiation errors obvious
        ID = d;
    }

    bool display(string searchCat) {
        bool hasCat = false;
        vector<Product> prodVect;
        for (auto it : stock) {
            if (it.at(0).category == searchCat) {
                hasCat = true;
                prodVect = it;
            }
        }
        if (hasCat) {
            cout << ID << ") " << name << ":\n";
            for (int i = 0; i < prodVect.size(); ++i) {
                cout << setw(6) << (i + 1) << ") " << prodVect.at(i).name << " $" << float(prodVect.at(i).price) / 100;
                cout << endl;
            }
            return true;
        } else {
            return false;
        }
    }
};

// node for Stores singley linked list
struct Node {
    Store store;
    Node* next = nullptr;
};

int main() {
    // hardcoded store data
    vector<vector<Product>> TJstock = {{Product("Gala", "Apple", 122), Product("Fuji", "Apple", 89)}, {Product("Cheerios", "Cereal", 599)}, {Product("Sweet Potato", "Potato", 45)}};
    vector<vector<Product>> Walmartstock = {{Product("Red Delicious", "Apple", 72), Product("Granny Smith", "Apple", 102)}, {Product("Russet", "Potato", 56)}, {Product("Ham and Cheese", "Sandwich", 499), Product("PB&J", "Sandwich", 299)}};
    vector<vector<Product>> Safewaystock = {{Product("Gala", "Apple", 109)}, {Product("Raisin Bran", "Cereal", 674), Product("Apple Jack", "Cereal", 399)}, {Product("Caprese Sandwich", "Sandwich", 1200)}, {Product("Half-sour", "Pickle", 699)}};
    vector<vector<Product>> WholeFoodstock = {{Product("Fuji", "Apple", 67)}, {Product("Yukon Gold", "Potato", 62), Product("Russet", "Potato", 51)}, {Product("Ham and Cheese", "Sandwich", 399), Product{"PB&J", "Sandwich", 322}}, {Product("Dill", "Pickle", 599)}};

    vector<Store> Stores = {Store("Trader Joe's", TJstock, 1), Store("Walmart", Walmartstock, 2), Store("Safeway", Safewaystock, 3), Store("Whole Foods", WholeFoodstock, 4)};

    // reading data into linked list
    Node head = Node(Stores.at(0));
    Node *currentNode = &head;
    for (int i = 1; i < Stores.size(); ++i) {
        currentNode->next = new Node(Stores.at(i));
        currentNode = currentNode->next;
    }

    // beginning user menu for this alpha of the program
    cout << "What would you like to buy?\n";
    string userProd;
    cin >> userProd;

    // iterate through all stores, searching for item
    bool itemFound = false;
    /*for (int i = 0; i < Stores.size(); ++i) {
        if (Stores.at(i).display(userProd, i + 1)) {
            itemFound = true;
        }
    }*/
    currentNode = &head;
    while (currentNode != nullptr) {
        if (currentNode->store.display(userProd)) {
            itemFound = true;
        }
        currentNode = currentNode->next;
    }
    if (itemFound == false) {
        cout << "this item is not available at any store\n";
    }

    // program menu (for final project)
    const string MENU = "S - continue shopping\nC - checkout\nE - exit and cancel order\nV - view cart\n";
    char input;
    cout << MENU;
    cin >> input;
    while(input != 'E') {
        switch(input) {
            case 'S':
        // continue shopping
            cout << "What would you like to buy?\n";
            cin >> userProd;

        // iterate through all stores, searching for item
            itemFound = false;
            for (int i = 0; i < Stores.size(); ++i) {
                if (Stores.at(i).display(userProd)) {
                    itemFound = true;
                }
            }
            if (itemFound == false) {
            cout << "this item is not available at any store\n";
        }
            break;
            case 'C':
        // show 'recipt' and chechout
            cout << "coming soon\n";
            break;
            case 'V':
        // display cart so far
            cout << "coming soon\n";
            break;
            default:
            cout << "invalid input, try again\n";
        }
        cout << MENU;
        cin >> input;
    }

    return 0;
}