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

    Store(string n, vector<vector<Product>> s){
        name = n;
        stock = s;
    }

    void display(string searchCat, int num) {
        bool hasCat = false;
        vector<Product> prodVect;
        for (auto it : stock) {
            if (it.at(0).category == searchCat) {
                hasCat = true;
                prodVect = it;
            }
        }
        cout << num << ") " << 
    }

};

int main() {
    

    return 0;
}