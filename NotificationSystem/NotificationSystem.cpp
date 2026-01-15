#include<iostream>  
using namespace std;

// utility function
std::string getCurrentTimestamp(){
    time_t now = time(0);
    return string(ctime(&now));
}

// Notification and Decorator
class INotification{
public:
    virtual string getContent() const = 0;
    virtual ~INotification(){}
};

class SimpleNotification: public INotification{
    string text;
public:
    SimpleNotification(const string& text){
        this->text=text;
    }
    string getContent() const override{
        return text;
    }
};

// Decorator pattern components

// abstract decorator -> wraps a notification object
class INotificationDecorator{
protected:
    INotification* notification;
public:
    INotificationDecorator(INotification* notification){
        this->notification=notification;
    }

    virtual ~INotificationDecorator(){
        delete notification;
    }
};

class SignDecorator: public INotificationDecorator{
private:
    string signature;
public:
    SignDecorator(INotification* notification, string signature): INotificationDecorator(notification){
        this->signature=signature;
    }

    string getContent(){
        return notification->getContent() + "/n/t/t-- " + signature + "--\n";
    }
};

class TimeStampDecorator: public INotificationDecorator{
public:
    TimeStampDecorator(INotification* notification): INotificationDecorator(notification){}

    std::string getContent(){
        std::string content = getCurrentTimestamp() + notification->getContent();
        return content;
    }
};

// Observor pattern components

// Observor interface : each observor gets an update with a Notification pointer
// subscriber
class IObservor{ 
public:
    virtual void update() = 0;
    virtual ~IObservor(){}
};

// publisher
class IObservable{
protected:
    vector<IObservor*> observors;
public:
    virtual void addObservor(IObservor* o) = 0;
    virtual void removeObservor(IObservor* o) = 0;
    virtual void notifyObservors() = 0;
};

// concrere observable for notification service
class NotificationObservable : public IObservable{
private:
    INotification* notification;
public:
    void addObservor(IObservor* o) override{
        observors.push_back(o);
    }

    void removeObservor(IObservor* o) override{
        observors.erase(remove(observors.begin(),observors.end(),o), observors.end());
    }

    void notifyObservors() override{
        for(auto &obs : observors){
            obs->update();
        }
    }

    void setNotification(INotification* notification){
        this->notification = notification;
        notifyObservors();
    }

    void deleteNotification(){
        notification=nullptr;
    }

    INotification* getNotification(){
        return notification;
    }

    string getNotificationContent(){
        return notification->getContent();
    }

    ~NotificationObservable(){
        if(notification!=nullptr){
            delete notification;
        }
    }
};

// Concrete Observor 1
class Logger: public IObservor{
private:
    NotificationObservable* notificationObservable;
public:
    Logger(NotificationObservable* notificationObservable){
        this->notificationObservable=notificationObservable;
    }

    void update() override{
        cout<<"Logging New Notification \t" + getCurrentTimestamp();
        cout<<notificationObservable->getNotificationContent()<<endl;
    }
};

// Strategy Pattern components (Concrete Observor 2)
class INotificationStrategy{
public:
    virtual void sendNotification() = 0;
    virtual ~INotificationStrategy(){};
};

class PopupNotification: public INotificationStrategy{
public:
    void sendNotification() override{
        cout<<"Showing Pop-up notification...\n";
    } 
};

class EmailStrategy: public INotificationStrategy{
private:
    string email;
public:
    EmailStrategy(string email){
        this->email = email;
    }
    void sendNotification() override{
        cout<<"Sending mail notification to " + email + "\n";
    } 
};

class NotificationEngine: public IObservor{
private:
    NotificationObservable* notificationObservable;
    vector<INotificationStrategy*> notificationStrategies;
public:
    NotificationEngine(NotificationObservable* notificationObservable) : 
    notificationObservable(notificationObservable){}

    void addNotificationStrategy(INotificationStrategy* ns){
        this->notificationStrategies.push_back(ns);
    }

    void update(){
        for(auto &notificationStrategy : notificationStrategies){
            notificationStrategy->sendNotification();
        }
    }
};

// NotificationService
// it is the main service class the client interacts with.
// it manages notifications, keeps tracks of notifications.
class NotificationService{
private:
    NotificationObservable* notificationObservable;
    static NotificationService* instance;
    vector<INotification*> notifications;
    NotificationService(){
        // Private constructor 
        // following singleton design patern
        notificationObservable = new NotificationObservable();
    }
public:
    static NotificationService* getNotificationService(){
        if(instance==nullptr){
            instance = new NotificationService();
        }
        return instance;
    }

    NotificationObservable* getObservable(){
        return notificationObservable;
    }

    void setNotification(INotification* notification){
        notifications.push_back(notification); // to maintain history
        notificationObservable->setNotification(notification);
    }

    void getAllNotifications(){
        cout<<"\n----- History of notifications -----\n";
        for(auto notification : notifications){
            cout<<notification->getContent()<<endl;
        }
    }

    ~NotificationService(){
        delete notificationObservable;
    }
};

NotificationService* NotificationService::instance = nullptr;

int main() { 
    static NotificationService* notificationService = NotificationService::getNotificationService();
    NotificationObservable* notificationObservable = notificationService->getObservable();
    Logger* logger = new Logger(notificationObservable);
    notificationObservable->addObservor(logger);
    INotification* helloWorldNotification = new SimpleNotification("Hello World!!");
    notificationService->setNotification(helloWorldNotification);
    INotification* successMessageNotification = new SimpleNotification("Product added to cart");
    notificationService->setNotification(successMessageNotification); 

    notificationService->getAllNotifications();
    return 0;
}