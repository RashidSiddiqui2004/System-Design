#include<iostream>
using namespace std;
 
// Principle of least Knowledge 😍 (Imp. principle)

// This principle states that if a class wants to achieve a functionality,
// it should do it without knowing the internal impl. of other classes,
// just use the arguments to achieve the task.
 
// Talk only to immediate friends
// A has B
// B has C
// A should only talk to B, not to C 

// RULES
// An object's methods can invoke only methods that belong to
// 1. object itself
// 2. any object that method creates
// 3. any object passed in as a parameter to the method
// 4. class with which current class is having 'has a' relationship

#define print(s) cout<<s<<endl

class A{
public:
    void run(){
        print("run");
    }
};

class B{
    A* a;
public: 
    B(A* aObj) : a(aObj) {}
    void run(){
        a->run();
    }
};

class C{
    B* b;
public:
    C(B* bObj) : b(bObj) {}
    void run(){
        b->run();
        // not b->a->run();
    }
};

int main(){
    A* a = new A();
    B* b = new B(a);
    C* c = new C(b);

    a->run();
    b->run();
    c->run();

    delete c;
    delete b;
    delete a;

    return 0;
}