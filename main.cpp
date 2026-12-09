// Mae Schweller
// COMSC-210 lab 40-42
#include <iostream>
#include <queue>
#include <stack>
#include 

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

};