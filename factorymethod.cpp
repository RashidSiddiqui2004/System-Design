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

class BasicWheatBurger: public Burger{
    public:
    void prepare() override{
        cout<<"Preparing Basic Wheat burger...\n";
    }
};

class StandardWheatBurger: public Burger{
public:
    void prepare() override{
        cout<<"Preparing Standard Wheat burger...\n";
    }
};

class BurgerFactory{
public:
    virtual Burger* createBurger(string type) = 0;
    virtual ~BurgerFactory(){}
};

class SinghBurgerFactory : public BurgerFactory{
public:
    Burger* createBurger(string type) override{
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

class KingBurgerFactory : public BurgerFactory{
public:
    Burger* createBurger(string type) override{
        if(type=="Basic"){
            return new BasicWheatBurger();
        }
        else if(type=="Standard"){
            return new StandardWheatBurger();
        }
        cout<<"Invalid Burger type!\n";
        return nullptr;
    }
};

int main(){
    // Singh's Burger Shop
    BurgerFactory* singhBurgerFactory = new SinghBurgerFactory();
    // basic burger
    Burger* burger = singhBurgerFactory->createBurger("Basic");
    burger->prepare();
    // standard burger
    burger = singhBurgerFactory->createBurger("Standard");
    burger->prepare();
    
    // King's Burger Shop
    BurgerFactory* kingBurgerFactory = new KingBurgerFactory();
    // basic wheat burger
    burger = kingBurgerFactory->createBurger("Basic");
    burger->prepare();
    // standard wheat burger
    burger = kingBurgerFactory->createBurger("Standard");
    burger->prepare();
    return 0;
}