#include <iostream>
using namespace std;

// ----------------------------
// Data structure for payment details
// ----------------------------
struct PaymentRequest
{
    string sender;
    string reciever;
    double amount;
    string currency;

    PaymentRequest(const string &sender, const string &reciever, double amt, const string &curr)
    {
        this->sender = sender;
        this->reciever = reciever;
        this->amount = amt;
        this->currency = curr;
    }
};

// Remote Proxy
class IBankingSystem
{
public:
    virtual bool processPayment(string username, double amount) = 0;
    virtual ~IBankingSystem() {}
};

class PaytmBankingSystem : public IBankingSystem
{
public:
    bool processPayment(string username, double amount) override
    {
        cout << "[BankingSystem-Paytm]Banking system in service...\n";
        int r = rand() % 100;
        // simulate 20% success rate
        if (r < 80)
        {
            cout << "Amount: " << amount << " credited from " << username << endl;
            return true;
        }
        cout << "[BankingSystem-Paytm]Payment failed...";
        return true;
    }
};

class StripeBankingSystem : public IBankingSystem
{
public:
    bool processPayment(string username, double amount) override
    {
        cout << "[BankingSystem-Stripe]Banking system in service...\n";
        // simulate 60% success rate
        int r = rand() % 100;
        if (r < 40)
        {
            cout << "Amount: " << amount << " credited from " << username << endl;
            return true;
        }
        cout << "[BankingSystem-Stripe]Payment failed...";
        return true;
    }
};

class PaymentGateway
{
protected:
    IBankingSystem *bankingSystem;

public:
    // Template Design Pattern
    virtual bool processPayment(PaymentRequest *pq)
    {
         if (!validate(pq))
        {
            cout << "[PaymentGateway] Validation failed for " << pq->sender << "." << endl;
            return false;
        }
        if (!initiate(pq))
        {
            cout << "[PaymentGateway] Initialization failed for " << pq->sender << "." << endl;
            return false;
        }
        if (!confirm(pq))
        {
            cout << "[PaymentGateway] Confirmation failed for " << pq->sender << "." << endl;
            return false;
        }
        return true;
    }

    virtual bool initiate(PaymentRequest *pq) = 0;
    virtual bool validate(PaymentRequest *pq) = 0;
    virtual bool confirm(PaymentRequest *pq) = 0;

    virtual ~PaymentGateway()
    {
        delete bankingSystem;
    }
};

class PayTMPaymentGateway : public PaymentGateway
{
public:
    PayTMPaymentGateway()
    {
        bankingSystem = new PaytmBankingSystem();
    }
    bool initiate(PaymentRequest *pq) override
    {
        cout << "Paytm initiate method activated...\n";
        return bankingSystem->processPayment(pq->sender, pq->amount);
    }

    bool validate(PaymentRequest *pq) override
    {
        cout << "Paytm validate method activated...\n";
        if (pq->amount < 0 || pq->currency != "INR")
        {
            return false;
        }
        return true;
    }

    bool confirm(PaymentRequest *pq) override
    {
        cout << "Paytm confirm method activated...\n";
        return true;
    }
};

class StripePaymentGateway : public PaymentGateway
{
public:
    StripePaymentGateway()
    {
        bankingSystem = new StripeBankingSystem();
    }
    bool initiate(PaymentRequest *pq) override
    {
        cout << "Stripe initiate method activated...\n";
        return bankingSystem->processPayment(pq->sender, pq->amount);
    }

    bool validate(PaymentRequest *pq) override
    {
        cout << "Stripe validate method activated...\n";
        if (pq->amount < 0)
        {
            return false;
        }
        return true;
    }

    bool confirm(PaymentRequest *pq) override
    {
        cout << "Stripe confirm method activated...\n";
        return true;
    }
};

class PaymentGatewayProxy : public PaymentGateway
{
    PaymentGateway *realGateway;
    int retries;

public:
    PaymentGatewayProxy(PaymentGateway *gateway, int maxRetries)
    {
        realGateway = gateway;
        retries = maxRetries;
    }
    ~PaymentGatewayProxy()
    {
        delete realGateway;
    }

    bool processPayment(PaymentRequest *request) override
    {
        bool result = false;
        for (int attempt = 0; attempt < retries; ++attempt)
        {
            if (attempt > 0)
            {
                cout << "[Proxy] Retrying payment (attempt " << (attempt + 1)
                     << ") for " << request->sender << ".\n";
            }
            result = realGateway->processPayment(request);
            if (result)
                break;
        }
        if (!result)
        {
            cout << "[Proxy] Payment failed after " << (retries)
                 << " attempts for " << request->sender << ".\n";
        }
        return result;
    }

    bool initiate(PaymentRequest *pq) override
    {
        return realGateway->initiate(pq);
    };
    bool validate(PaymentRequest *pq) override
    {
        return realGateway->validate(pq);
    }
    bool confirm(PaymentRequest *pq) override
    {
        return realGateway->confirm(pq);
    }
};

enum PaymentGatewayType
{
    PAYTM,
    STRIPE
};

class PaymentGatewayFactory
{
    static PaymentGatewayFactory *instance;
    // Private constructor and delete copy/assignment to ensure no one can clone or reassign your singleton.
    PaymentGatewayFactory() {}
    PaymentGatewayFactory(const PaymentGatewayFactory &) = delete;
    PaymentGatewayFactory &operator=(const PaymentGatewayFactory &) = delete;

public:
    static PaymentGatewayFactory *getInstance()
    {
        if (instance == nullptr)
        {
            instance = new PaymentGatewayFactory();
        }
        return instance;
    }

    PaymentGateway *getGateway(PaymentGatewayType type)
    {
        if (type == PaymentGatewayType::PAYTM)
        {
            PaymentGateway *paymentGateway = new PayTMPaymentGateway();
            return new PaymentGatewayProxy(paymentGateway, 2);
        }
        else
        {
            PaymentGateway *paymentGateway = new StripePaymentGateway();
            return new PaymentGatewayProxy(paymentGateway, 10);
        }
    }
};
PaymentGatewayFactory *PaymentGatewayFactory::instance = nullptr;

// ----------------------------
// Unified API service (Singleton)
// ----------------------------
class PaymentService
{
    static PaymentService instance;
    PaymentGateway *paymentGateway;

    PaymentService()
    {
        paymentGateway = nullptr;
    }
    ~PaymentService()
    {
        delete paymentGateway;
    }

    // Private constructor and delete copy/assignment to ensure no one can clone or reassign your singleton.
    PaymentService(const PaymentService &) = delete;
    PaymentService &operator=(const PaymentService &) = delete;

public:
    static PaymentService &getInstance()
    {
        return instance;
    }
    void setgateway(PaymentGateway *pq)
    {
        if (paymentGateway)
        {
            delete paymentGateway;
        }
        paymentGateway = pq;
    }

    bool processPayment(PaymentRequest *request)
    {
        if (!paymentGateway)
        {
            cout << "[PaymentService] No payment gateway selected.\n";
            return false;
        }
        return paymentGateway->processPayment(request);
    }
};
PaymentService PaymentService::instance;

class PaymentController
{
    static PaymentController instance;
    PaymentController() {}
    PaymentController(const PaymentController &controller) = delete;
    PaymentController &operator=(const PaymentController) = delete;

public:
    static PaymentController &getInstance()
    {
        return instance;
    }
    bool handlePayment(PaymentGatewayType type, PaymentRequest *pr)
    {
        PaymentGateway *gateway = PaymentGatewayFactory::getInstance()->getGateway(type);
        PaymentService::getInstance().setgateway(gateway);
        return PaymentService::getInstance().processPayment(pr);
    }
};

PaymentController PaymentController::instance;

int main()
{
    srand(static_cast<unsigned>(time(nullptr)));

    PaymentRequest *req1 = new PaymentRequest("Aditya", "Shubham", 1000.0, "INR");

    cout << "Processing via Paytm\n";
    cout << "------------------------------\n";
    bool res1 = PaymentController::getInstance().handlePayment(PaymentGatewayType::PAYTM, req1);
    cout << "Result: " << (res1 ? "SUCCESS" : "FAIL") << "\n";
    cout << "------------------------------\n\n";

    PaymentRequest *req2 = new PaymentRequest("Shubham", "Aditya", 500.0, "USD");

    cout << "Processing via Razorpay\n";
    cout << "------------------------------\n";
    bool res2 = PaymentController::getInstance().handlePayment(PaymentGatewayType::STRIPE, req2);
    cout << "Result: " << (res2 ? "SUCCESS" : "FAIL") << "\n";
    cout << "------------------------------\n";

    return 0;
}