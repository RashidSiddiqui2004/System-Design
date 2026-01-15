#include<iostream>
using namespace std;

// ------Dependency Inversion Principle----
// Any high level module should not directly interact with any low level module 
// any vice-versa.

// ABSTRACTION (interface )
class Database{
public:
    virtual void save() = 0;
};

class SqlDB: public Database { // low-level module
public:
    void save() override{
        cout<<"Data saved to SQL DB successfully\n";
    }
};

class MongoDB: public Database{ // low-level module
public:
    void save() override{
        cout<<"Data saved to MongoDB successfully\n";
    }
};

class DataPersistence{
    vector<Database*> databases; // Dependency Injection 
public:
    void save(){
        for(auto &db: databases){
            db->save();
        }
    }

    void addDB(Database* db){
        databases.push_back(db);
    }
};

class Client{
    DataPersistence* persistence;
public:
    Client(DataPersistence* p): persistence(p){}

    void setDatabase(Database* db){
        persistence->addDB(db);
    }

    void save(){
        persistence->save();
    }
};


int main(){
    Database* sql = new SqlDB();
    Database* mongo = new MongoDB();
    Client* client = new Client(new DataPersistence());
    client->setDatabase(sql);
    client->setDatabase(mongo);
    client->save();
    return 0;
}