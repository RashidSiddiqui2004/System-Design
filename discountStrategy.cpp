#include<iostream>
using namespace std;

class Product {
private:
    string name;
    string category;
    double price;
public:
    Product(string name, string category, double price) {
        this->name = name;
        this->category = category;
        this->price = price;
    }
    string getName() {
        return name;
    }
    string getCategory() const {
        return category;
    }
    double getPrice() {
        return price;
    }
};

class CartItem {
private:
    Product* product;
    int quantity;
public:
    CartItem(Product* prod, int qty) {
        product = prod;
        quantity = qty;
    }
    double itemTotal() {
        return product->getPrice() * quantity;
    }
    // I’m giving you access to this object, but you’re not supposed to change it.
    const Product* getProduct() {
        return product;
    }
};

class Cart {
private:
    vector<CartItem*> items;
    double originalTotal;
    double currentTotal;
    bool loyaltyMember;
    string paymentBank;
public:
    Cart() {
        originalTotal = 0.0;
        currentTotal = 0.0;
        loyaltyMember = false;
        paymentBank = "";
    }

    void addProduct(Product* prod, int qty = 1) {
        CartItem* item = new CartItem(prod, qty);
        items.push_back(item);
        originalTotal += item->itemTotal();
        currentTotal  += item->itemTotal();
    }

    double getOriginalTotal() {
        return originalTotal;
    }

    double getCurrentTotal() {
        return currentTotal;
    }

    void applyDiscount(double d) {
        currentTotal -= d;
        if (currentTotal < 0) {
            currentTotal = 0;
        }
    }

    void setLoyaltyMember(bool member) {
        loyaltyMember = member;
    }

    bool isLoyaltyMember() {
        return loyaltyMember;
    }

    void setPaymentBank(string bank) {
        paymentBank = bank;
    }

    string getPaymentBank() {
        return paymentBank;
    }

    const vector<CartItem*> getItems() {
        return items;
    }
};

// Strategy Design Pattern
class DiscountStrategy{
public:
    virtual double getPriceAfterDiscount(double originalPrice) = 0;
};

class FlatDiscountStrategy: public DiscountStrategy{
    double discountPrice;
public:
    FlatDiscountStrategy(double discountPrice) : discountPrice(discountPrice){}

    double getPriceAfterDiscount(double originalPrice) override{
        return max(0.00, originalPrice - discountPrice);
    }
};

class PercentageDiscountStrategy: public DiscountStrategy{
    double discountPercentage;
public:
    PercentageDiscountStrategy(double discountPercentage) : discountPercentage(discountPercentage){}

    double getPriceAfterDiscount(double originalPrice) override{
        double discountPrice = (discountPercentage * originalPrice) / 100.00;
        return max(0.00, originalPrice - discountPrice);
    }
};

class PercentageWithCapStrategy: public DiscountStrategy{
    double discountPercentage, capPrice;
public:
    PercentageWithCapStrategy(double discountPercentage, double capPrice) : 
        discountPercentage(discountPercentage), capPrice(capPrice){}

    double getPriceAfterDiscount(double originalPrice) override{
        double discountPrice = (discountPercentage * originalPrice) / 100.00;
        return max(capPrice, originalPrice - discountPrice);
    }
};

enum StrategyType {
    FLAT,
    PERCENT,
    PERCENT_WITH_CAP
};

// ----------------------------
// DiscountStrategyManager (Singleton)
// ----------------------------
class DiscountStrategyManager {
private:
    static DiscountStrategyManager* instance;
    DiscountStrategyManager() {}
    DiscountStrategyManager(const DiscountStrategyManager&) = delete;
    DiscountStrategyManager& operator=(const DiscountStrategyManager&) = delete;
public:
    static DiscountStrategyManager* getInstance() {
        if (!instance) {
            instance = new DiscountStrategyManager();
        }
        return instance;
    }
    DiscountStrategy* getStrategy(StrategyType type, double param1, double param2 = 0.0) const {
        if (type == StrategyType::FLAT) {
            return new FlatDiscountStrategy(param1);
        }
        if (type == StrategyType::PERCENT) {
            return new PercentageDiscountStrategy(param1);
        }
        if (type == StrategyType::PERCENT_WITH_CAP) {
            return new PercentageWithCapStrategy(param1, param2);
        }
        return nullptr;
    }
};
// Initialize static member
DiscountStrategyManager* DiscountStrategyManager::instance = nullptr;

// Chain of Responsibility Pattern
class DiscountCoupon{
    DiscountCoupon* next;
public:
    DiscountCoupon(){
        next = nullptr;
    }

    virtual ~DiscountCoupon() {
        if (next) {
            delete next;
        }
    }

    void setNext(DiscountCoupon* nxt){
        next = nxt;
    }

    const DiscountCoupon* getNext(){
        return next;
    }

    void applyDiscount(Cart* cart){
        if(isApplicable){
            double discount = getDiscount(cart);
            cart->applyDiscount(discount);
            cout << name() << " applied: " << discount << endl;
            if (!isCombinable()) {
                return;
            }
        }
        if(next){
            this->next->applyDiscount(cart);
        }
    }

    virtual bool isApplicable(Cart* cart) = 0;
    virtual double getDiscount(Cart* cart) = 0;
    virtual bool isCombinable() {
        return true;
    }
    virtual string name() = 0;
};

// ----------------------------
// Concrete Coupons
// ----------------------------
class SeasonalOffer : public DiscountCoupon {
private:
    double percent;
    string category;
    DiscountStrategy* strat;
public:
    SeasonalOffer(double pct, string cat) {
        percent = pct;
        category = cat;
        strat = DiscountStrategyManager::getInstance()->getStrategy(StrategyType::PERCENT, percent);
    }
    ~SeasonalOffer() {
        delete strat;
    }
    bool isApplicable(Cart* cart) override {
        for (CartItem* item : cart->getItems()) {
            if (item->getProduct()->getCategory() == category) {
                return true;
            }
        }
        return false;
    }
    double getDiscount(Cart* cart) override {
        double subtotal = 0.0;
        for (CartItem* item : cart->getItems()) {
            if (item->getProduct()->getCategory() == category) {
                subtotal += item->itemTotal();
            }
        }
        return strat->calculate(subtotal);
    }
    bool isCombinable() override {
        return true;
    }
    string name() override {
        return "Seasonal Offer " + to_string((int)percent) + " % off " + category;
    }
};

class LoyaltyDiscount : public DiscountCoupon {
private:
    double percent;
    DiscountStrategy* strat;
public:
    LoyaltyDiscount(double pct) {
        percent = pct;
        strat = DiscountStrategyManager::getInstance()->getStrategy(StrategyType::PERCENT, percent);
    }
    ~LoyaltyDiscount() {
        delete strat;
    }
    bool isApplicable(Cart* cart) override {
        return cart->isLoyaltyMember();
    }
    double getDiscount(Cart* cart) override {
        return strat->calculate(cart->getCurrentTotal());
    }
    string name() override {
        return "Loyalty Discount " + to_string((int)percent) + "% off";
    }
};