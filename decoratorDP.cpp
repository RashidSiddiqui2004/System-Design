#include<iostream>
using namespace std;

class ICharacter{
    string name;
public:
    virtual void getAbilities()=0;
    virtual ~ICharacter(){}
};

class Mario: public ICharacter{
public:
    void getAbilities() override{
        cout<<"I can run.";
    }
};

class Decorator: public ICharacter{
protected:
    ICharacter* character;
public:
    Decorator(ICharacter* character): character(character){}
    virtual void getAbilities() = 0;
};

class HeightUpDecorator: public Decorator{
public:
    HeightUpDecorator(ICharacter* character): Decorator(character){}
    void getAbilities() override{
        character->getAbilities();
        cout<<"Height up.";
    }
};

class GunShootDecorator: public Decorator{
public:
    GunShootDecorator(ICharacter* character): Decorator(character){}
    void getAbilities() override{
        character->getAbilities();
        cout<<"Gun shoot.";
    }
};

class StarPowerDecorator: public Decorator{
public:
    StarPowerDecorator(ICharacter* character): Decorator(character){}
    void getAbilities() override{
        character->getAbilities();
        cout<<"Star power.";
    }
};

// we can stack multiple decorators together
// to get different combinations of characteristics 
int main(){  
    ICharacter* mario = new Mario();
    mario->getAbilities();
    cout<<endl;
    ICharacter* gunshoot = new GunShootDecorator(mario);
    gunshoot->getAbilities();
    cout<<endl;
    ICharacter* comboMario = new HeightUpDecorator(new GunShootDecorator(mario));
    comboMario->getAbilities();
    cout<<endl;
    ICharacter* mariowithAllAbiltities = new StarPowerDecorator(new HeightUpDecorator(new GunShootDecorator(mario)));
    mariowithAllAbiltities->getAbilities();
    cout<<endl;
}