#include <iostream>
#include <string>
using namespace std;

// An application (DataAnalytics) that needs some JSON data. 
// It uses a 3rd party library (XMLlib) to fetch XML data and converts it to JSON format.

// Third-party library (Adaptee)
class XMLlib{
public:
    std::string getXML(){
        return "<name>Rashid Siddiqui</name><age>20</age>";
    }
};

// Client
class DataAnalytics{ 
protected:
    std::string jsonData;
public: 
    virtual void fetchXMLdata() = 0;
    string getJSONdata(){
        return this->jsonData;
    }
};

// Abstract Adapter interface, is a DataAnalytics, and 
// has an instance of Adaptee (in concrete implementation classes).
class XMLAdapter: public DataAnalytics{
public:
    virtual std::string getXMLData() = 0;
    virtual ~XMLAdapter() {}
};

// Concrete Adapter: adapts XMLlib to our system
class XMLlibAdapter: public XMLAdapter{
    XMLlib* xmlLib;
public:
    XMLlibAdapter(XMLlib* lib): xmlLib(lib) {}

    void fetchXMLdata() override{
        this->jsonData = xmlLib->getXML();
    }

    std::string getXMLData() override {
        return xmlLib->getXML();
    }
};

// Very naive XML → JSON converter (only handles simple tags)
std::string xmlToJson(const std::string& xml){
    string json = "{";
    size_t pos = 0;

    while ((pos = xml.find("<", pos)) != string::npos) {
        size_t startTagOpen = pos + 1;
        size_t startTagClose = xml.find(">", startTagOpen);
        string tag = xml.substr(startTagOpen, startTagClose - startTagOpen);

        size_t endTagOpen = xml.find("</" + tag + ">", startTagClose);
        string value = xml.substr(startTagClose + 1, endTagOpen - startTagClose - 1);

        if (json.size() > 1) json += ", ";
        json += "\"" + tag + "\": \"" + value + "\"";

        pos = endTagOpen + tag.size() + 3; // move after </tag>
    }

    json += "}";
    return json;
}

int main(){
    // Create adaptee
    XMLlib* xmllib = new XMLlib();

    // Wrap it with adapter
    XMLAdapter* adapter = new XMLlibAdapter(xmllib);

    // Use adapter in client
    DataAnalytics* app = adapter;

    app->fetchXMLdata();
    cout << app->getJSONdata() << endl;

    // Cleanup  
    delete xmllib;
    delete adapter;

    return 0;
}
