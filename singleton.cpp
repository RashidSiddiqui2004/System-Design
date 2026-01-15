#include <iostream>
#include <thread>
#include <mutex>
using namespace std;

enum RobotType
{
    HUMANOID,
    AERIAL,
    FLUID
};

string getRobotType(RobotType robotType)
{
    switch (robotType)
    {
    case HUMANOID:
        return "Humanoid";
    case AERIAL:
        return "Aerial";
    case FLUID:
        return "Fluid";

    default:
        return "Humanoid";
    }
}

class Robot
{
    static int idCount;
    string id;
    string name;
    RobotType type;

public:
    Robot(string name, RobotType type) : name(name), type(type)
    {
        id = to_string(idCount++);
    }

    void introduce()
    {
        string introduction = "Hi! My name is " + this->name + ". I am a " + getRobotType(this->type) + " robot. My ID is " + id + ".\n";
        cout << introduction;
    }
};
int Robot::idCount = 0;

class RobotFactory
{
    static RobotFactory *instance;
    static mutex mtx;
    RobotFactory() {}

public:
    static RobotFactory *getInstance()
    {
        if (instance == nullptr)
        {
            // initialize the instance
            lock_guard<mutex> lock(mtx);
            if (instance == nullptr)
            {
                instance = new RobotFactory();
            }
        }
        return instance;
    }

    Robot *createRobot(string name, RobotType type)
    {
        return new Robot(name, type);
    }
};
// allocates storage to static variables
mutex RobotFactory::mtx;
RobotFactory *RobotFactory::instance = nullptr;

void buildRobot(string name, RobotType type)
{
    Robot *r = RobotFactory::getInstance()->createRobot(name, type);
    r->introduce();
    delete r;
}

int main()
{
    thread t1(buildRobot, "Alex", HUMANOID);
    thread t2(buildRobot, "Skyhawk", AERIAL);
    thread t3(buildRobot, "Nemo", FLUID);

    t1.join();
    t2.join();
    t3.join();

    return 0;
}