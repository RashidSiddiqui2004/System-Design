#include<iostream>

using namespace std;

// A virtual function is a member function in a base class that you expect to be overridden in derived classes.

class Burger{
public:
    // pure virtual function
    virtual void prepare() = 0;
    virtual ~Burger(){}
};

class BasicBurger: public Burger{
public:
    void prepare() override{
        cout<<"Preparing Basic burger...\n";
    }
};

class StandardBurger: public Burger{
public:
    void prepare() override{
        cout<<"Preparing Standard burger...\n";
    }
};

class BurgerFactory{
public:
    Burger* createBurger(string type){
        if(type=="Basic"){
            return new BasicBurger();
        }
        else if(type=="Standard"){
            return new StandardBurger();
        }
        cout<<"Invalid Burger type!\n";
        return nullptr;
    }
};

int main(){
    BurgerFactory burgerFactory = BurgerFactory();
    // basic burger
    Burger* burger = burgerFactory.createBurger("Basic");
    burger->prepare();
    // standard burger
    burger = burgerFactory.createBurger("Standard");
    burger->prepare();
    // back to basic
    burger = burgerFactory.createBurger("Basic");
    burger->prepare();
    return 0;
}