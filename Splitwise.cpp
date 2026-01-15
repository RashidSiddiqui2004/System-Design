#include <iostream>
#include <set>
#include <map>
using namespace std;

// Subscriber for app notifications
// A notification is sent when
// 1. an expense is added for the user
// 2. an expense is paid by any other user
// 3. any user adds to a group
// 4. any user leaves a group
// 5. someone adds current user to any group
class Observor
{
public:
    virtual void update(const string &message) = 0;
};

class User : public Observor
{
    static int nextUserid;
    string id;
    string username;
    string emailId;
    // userid -> amount to be paid
    // positive amount means current user will receive that amount from other user
    // negative amount means current user has to give that amount to the other user

    // this is for 1-1 transactions, not for groups
    // because we also need to support individual transactions
    map<string, double> balances;

public:
    User(const string &username, const string &emailId)
    {
        this->id = "user" + std::to_string(++nextUserid);
        this->username = username;
        this->emailId = emailId;
    }

    const string getId()
    {
        return id;
    }

    const string getUsername()
    {
        return username;
    }

    const string getEmailId()
    {
        return emailId;
    }

    void update(const string &message) override
    {
        cout << message << endl;
    }

    void updateBalance(string userid, double amount)
    {
    }
};
int User::nextUserid = 0;

struct Split
{
    string userid;
    double amount;
};

class SplitStrategy
{
public:
    virtual vector<Split> calculateSplits(double totalAmountPaid,
                                          const vector<string> &userIds,
                                          const vector<double> amounts = {}) = 0;
};

class EqualSplitStrategy : public SplitStrategy
{
public:
    vector<Split> calculateSplits(double totalAmountPaid,
                                  const vector<string> &userIds,
                                  const vector<double> __ = {}) override
    {
        vector<Split> splits;
        int numberOfUsers = userIds.size();
        for (int i = 0; i < numberOfUsers; i++)
        {
            splits.push_back({userIds[i], totalAmountPaid / (double)numberOfUsers});
        }
        return splits;
    };
};

class PercentageSplitStrategy : public SplitStrategy
{
public:
    vector<Split> calculateSplits(double totalAmountPaid,
                                  const vector<string> &userIds,
                                  const vector<double> percentages = {}) override
    {
        vector<Split> splits;
        int numberOfUsers = userIds.size();
        for (int i = 0; i < numberOfUsers; i++)
        {
            double amountTobePaid = (percentages[i] * totalAmountPaid) / (100.0);
            splits.push_back({userIds[i], amountTobePaid});
        }
        return splits;
    };
};

class ExactSplitStrategy : public SplitStrategy
{
public:
    vector<Split> calculateSplits(double totalAmountPaid,
                                  const vector<string> &userIds,
                                  const vector<double> amounts = {}) override
    {
        vector<Split> splits;
        int numberOfUsers = userIds.size();
        for (int i = 0; i < numberOfUsers; i++)
        {
            splits.push_back({userIds[i], amounts[i]});
        }
        return splits;
    };
};

enum SplitStrategyType
{
    EQUALSPLIT,
    PERCENTAGESPLIT,
    EXACTSPLIT,
};

// strategt factory to abstact out the strategy creation logic
class SplitFactory
{
public:
    static SplitStrategy *createSplitStrategy(SplitStrategyType splitType)
    {
        switch (splitType)
        {
        case SplitStrategyType::EQUALSPLIT:
            return new EqualSplitStrategy();
        case SplitStrategyType::PERCENTAGESPLIT:
            return new PercentageSplitStrategy();
        case SplitStrategyType::EXACTSPLIT:
            return new ExactSplitStrategy();
        default:
            return new EqualSplitStrategy();
        }
    }
};

class Expense
{
    static int nextExpenseId;
    string expenseId;
    string paidUserId;
    string groupId; // group associated with the group
    string description;
    double totalPayment;
    SplitStrategy *splitStrategy;
    vector<Split> splits;

public:
    Expense(double totalPayment, string paiduserid, string groupid, string description,
            vector<string> &userIds, vector<double> &amounts, SplitStrategyType splitType)
    {
        this->expenseId = "expense" + to_string(++nextExpenseId);
        this->totalPayment = totalPayment;
        this->paidUserId = paiduserid;
        this->description = description;
        this->groupId = groupid;
        splitStrategy = SplitFactory::createSplitStrategy(splitType);
        this->splits = splitStrategy->calculateSplits(totalPayment, userIds, amounts);
    }

    string getDescription()
    {
        return description;
    }

    double getTotalPayment()
    {
        return totalPayment;
    }

    vector<Split> getSplits()
    {
        return splits;
    }

    string amountPaidBy()
    {
        return paidUserId;
    }

    string getId()
    {
        return expenseId;
    }
};
int Expense::nextExpenseId = 0;

class Group
{
    static int nextGroupId;
    string groupId;
    string groupName;
    vector<User *> users;
    // for each user, we'll have a map to store the amount for remaining users
    // For N users in a group,
    // Space complexity : O(N*(N-1)) ~ O(N*N)
    map<string, map<string, double>> balance;
    // expenses for current group
    map<string, Expense *> expenses;

public:
    Group(string groupName) : groupId("group" + std::to_string(++nextGroupId)), groupName(groupName) {}

    void addUser(User *user)
    {
        users.push_back(user);
        balance[user->getId()] = {};
    }

    // check if all expenses are settled for this user
    bool removeUser(User *user)
    {
        if (balance[user->getId()].empty())
        {
            users.erase(find(users.begin(), users.end(), user), users.end());
            balance.erase(user->getId());
            cout << "User successfully removed from the group " << groupName << endl;
            return true;
        }
        cout << "All expenses are not settled yet!\n";
        for (auto i : balance[user->getId()])
        {
            if (i.second != 0)
            {
                cout << "User " << user->getUsername() << " has not settled balance with user : " << i.first << endl;
            }
        }
        return false;
    }

    void notifyAll(string message)
    {
        for (auto user : users)
        {
            user->update(message);
        }
    }

    void addExpense(double totalPayment, User *user,
                    string description, vector<string> &usersInvolved,
                    vector<double> &amounts, SplitStrategyType splitType)
    {
        Expense *expense = new Expense(totalPayment, user->getId(), groupId, description, usersInvolved, amounts, splitType);
        expenses[expense->getId()] = expense;
        for (auto i : expense->getSplits())
        {
            updateBalance(i.userid, user->getId(), -i.amount);
            updateBalance(user->getId(), i.userid, i.amount);
        }
        string message = "User " + user->getUsername() + " paid " + to_string(totalPayment) + " for " + description;
        notifyAll(message);
    }

    void settleExpense(string fromUserid, string toUserid, double amount)
    {
        updateBalance(fromUserid, toUserid, amount);
        updateBalance(toUserid, fromUserid, -amount);
        string message = "User " + fromUserid + " paid " + to_string(amount) + " to " + toUserid;
        notifyAll(message);
    }

    void updateBalance(string fromUserid, string toUserid, double amount)
    {
        // check if the current user already exists in the user's balance sheet
        // if not, add with default value of 0
        if (!balance[fromUserid].count(toUserid))
        {
            balance[fromUserid][toUserid] = 0;
        }
        balance[fromUserid][toUserid] += amount;
        if (balance[fromUserid][toUserid] == 0)
        {
            balance[fromUserid].erase(toUserid);
        }
    }

    void printAllExpenses()
    {
        cout << "Expenses in the group - " << groupName << "\n\n";
        for (auto i : expenses)
        {
            auto expenseId = i.first;
            auto expense = i.second;
            cout << "Expense ID: " << expenseId << endl;
            cout << "Description: " << expense->getDescription() << endl;
            cout << "Amount paid by user with id " << expense->amountPaidBy() << endl;
            cout << "Splits \n";
            for (auto i : expense->getSplits())
            {
                cout << i.userid << " " << i.amount << endl;
            }
            cout << "\n";
        }
    }

    void printAllBalances()
    {
        cout << "Balance sheet for group - " << groupName << endl;
        for (auto i : balance)
        {
            cout << "For user " << i.first << endl;
            for (auto j : i.second)
            {
                cout << j.first << " : " << j.second << endl;
            }
            cout << endl;
        }
    }

    void getGroupData()
    {
        cout << endl;
        cout << "Description of - " << groupName << "\n";
        cout << "Users present in the group: \n";
        for (auto i : users)
        {
            cout << i->getUsername() << endl;
        }
        cout << endl;
        printAllExpenses();
    }
};
int Group::nextGroupId = 0;

int main()
{
    User *user1 = new User("Rohan", "rohan@gmail.com");
    User *user2 = new User("Mohan", "mohan@gmail.com");
    User *user3 = new User("Mohit", "mohit@gmail.com");
    Group *friends = new Group("Furious 3");

    friends->addUser(user1);
    friends->addUser(user2);
    friends->addUser(user3);
    vector<string> usersInvolved = {user1->getId(), user2->getId(), user3->getId()};
    vector<double> amounts = {};
    friends->addExpense(300.00, user1, "For groceries", usersInvolved, amounts, SplitStrategyType::EQUALSPLIT);
    friends->getGroupData();
    friends->printAllBalances();

    friends->removeUser(user2);

    friends->settleExpense(user2->getId(), user1->getId(), 100.00);
    friends->printAllBalances();

    friends->removeUser(user2);

    delete user1;
    delete user2;
    delete user3;
    delete friends;
    return 0;
}