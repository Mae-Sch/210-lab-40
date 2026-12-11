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
    int quantity = 0;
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

    // grocery list input
    // creates the queue for the shopping list and reads from console
    queue<string> shoppingList;
    cout << "Enter the items you would like to shop for. when you are done, type 'Done'\n";
    string currentItem;
    cin >> currentItem;
    shoppingList.push(currentItem);
    while (currentItem != "Done") {
        cin >> currentItem;
        shoppingList.push(currentItem);
    }

    // program menu (for final project)
    const string MENU = "S - continue shopping\nC - checkout\nE - exit and cancel order\nV - view cart\n";
    char input = 'S';

    stack<Product> cart;

    // variables used in switch case
    bool itemFound = false;
    string userProd;
    int cartTotal = 0;
    int storeSelect;
    int itemSelect;
    stack<Product> tempStack;

    while(input != 'E') {
        switch(input) {
            case 'S':
        // continue shopping
        // reads next item in shopping queue, then deletes it at the end of the case
            userProd = shoppingList.front();

        // iterate through all stores, searching for item
            itemFound = false;
            /*for (int i = 0; i < Stores.size(); ++i) {
                if (Stores.at(i).display(userProd)) {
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
                cout << userProd << " is not available at any store\n";
            }
            shoppingList.pop();

        // 'add to cart' menu
        if (itemFound == true) {
            cout << "Would you like to add any of the above to your cart?\n"
            "Type the number of the store to buy from, or '0' for none: ";
            cin >> storeSelect;
            if (storeSelect != 0) {
                cout << "Type the item number from this store you would like: ";
            cin >> itemSelect;
            currentNode = &head;
            while (currentNode != nullptr) {
                if (currentNode->store.ID == storeSelect) {
                    for (auto it : currentNode->store.stock) {
                        if (it.at(0).category == userProd) {
                            for (int curItemNum = 1; curItemNum <= it.size(); ++curItemNum) {
                                if (curItemNum == itemSelect) {
                                    cout << "how many " << userProd << " would you like? ";
                                    int quantity;
                                    cin >> quantity;

                                    // add it.at(curItemNum) to cart, with quantity
                                    Product tempProd = it.at(curItemNum - 1);
                                    tempProd.quantity = quantity;
                                    cart.push(tempProd);

                                    cartTotal += (it.at(curItemNum - 1).price) * quantity;
                                    cout << "current cart total is: $" << float(cartTotal) / 100 << endl;
                                }
                            }
                        }
                    }
                }
                currentNode = currentNode->next;
            }
            }
            }
            break;

            case 'C':
        // show 'recipt' and chechout
            cout << "Here is your reciept\n";
            tempStack = cart;
            cout << setw(4) << "#" << setw(20) << "Product" << setw(7) << "$" << endl;
            while (!tempStack.empty()) {
                cout << setw(4) << tempStack.top().quantity << setw(20) << tempStack.top().name << setw(7) << float(tempStack.top().price * tempStack.top().quantity)  / 100 << endl;
                tempStack.pop();
            }
            cout << "Total cost: " << float(cartTotal) / 100 << endl;
            cout << "Thank you for shopping!\n";
            input = 'E';
            break;

            case 'V':
        // display cart so far
            tempStack = cart;
            cout << setw(4) << "#" << setw(20) << "Product" << setw(7) << "$" << endl;
            while (!tempStack.empty()) {
                cout << setw(4) << tempStack.top().quantity << setw(20) << tempStack.top().name << setw(7) << float(tempStack.top().price * tempStack.top().quantity)  / 100 << endl;
                tempStack.pop();
            }
            cout << "Total cost: $" << float(cartTotal) / 100 << endl;
            break;

            default:
            cout << "invalid input, try again\n";
        }
        if (input != 'E') {
            cout << MENU;
            cin >> input;
        }
    }

    return 0;
}