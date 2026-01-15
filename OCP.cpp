#include<iostream>

using namespace std;

// OCP Principle
// A class should be open for extension but closed for modification.
// Abstract classes should be used in client, which can be changed with any of
// its concrete implementations.

class Product{
    string name;
    double price;
public:
    Product(const string &name, double price): name(name), price(price){}

    string getName(){return this->name;}
    double getPrice(){return this->price;}
};

class Cart{
    vector<Product*> products;
public:
    void addProduct(Product* prod){
        products.push_back(prod);
    }

    double getTotalPrice(){
        double totalPrice = 0;
        for(auto product: products){
            totalPrice+=product->getPrice();
        }
        return totalPrice;
    }
    
    vector<Product*> getProducts(){
        return products;
    }
};

class StoragePersistence{
protected:
    Cart* cart;
public:
    StoragePersistence(Cart* cart){
        this->cart = cart;
    }
    virtual void savetodb()=0;
    virtual ~StoragePersistence(){}
};

class SavetoSQL: public StoragePersistence{
public: 
    SavetoSQL(Cart* cart) : StoragePersistence(cart){}
    
    void savetodb(){
        vector<Product*> productsInCart = cart->getProducts();
        cout<<"List of Products: \n";
        for(auto prod: productsInCart){
            cout<<prod->getName()<<endl;
        }
        cout<<"Total cost: "<<cart->getTotalPrice()<<endl;
        cout<<"Saved to SQL\n\n";
    }
};

class SavetoMongoDB: public StoragePersistence{
public:
    SavetoMongoDB(Cart* cart): StoragePersistence(cart){}
    void savetodb(){
        vector<Product*> productsInCart = cart->getProducts();
        cout<<"List of Products: \n";
        for(auto prod: productsInCart){
            cout<<prod->getName()<<endl;
        }
        cout<<"Total cost: "<<cart->getTotalPrice()<<endl;
        cout<<"Saved to MongoDB\n\n";
    }
};

int main(){
    Product* milk = new Product("Amul Milk", 29.00);
    Product* dahi = new Product("Amul Dahi", 30.00);
    Cart* cart = new Cart();
    cart->addProduct(milk);
    cart->addProduct(dahi);

    StoragePersistence* datapersistence = new SavetoMongoDB(cart);
    datapersistence->savetodb();

    datapersistence = new SavetoSQL(cart);
    datapersistence->savetodb();
    return 0;
}