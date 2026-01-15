#include <iostream>
using namespace std;

class Node
{
public:
    int val;
    Node *next;
    Node(int val)
    {
        this->val = val;
    }
};

// Two sorted linked lists are given. You need to traverse the lists, starting from any
// list and ending at any list. You can switch lists at common nodes.
// Return the maximum sum while traversing the linked lists.
int maxSum(Node *l1, Node *l2)
{
    int sum1 = 0, sum2 = 0;
    while (l1 and l2)
    {
        int val1 = l1->val, val2 = l2->val;
        if (val1 != val2)
        {
        }
        if (val1 < val2)
        {
            sum1 += val1;
            l1 = l1->next;
        }
        else if (val1 > val2)
        {
            sum2 += val2;
            l2 = l2->next;
        }
        else
        {
            sum1 = sum2 = max(sum1, sum2) + val1;
            l1 = l1->next;
            l2 = l2->next;
        }
    }
    while (l1)
    {
        sum1 += l1->val;
        l1 = l1->next;
    }
    while (l2)
    {
        sum2 += l2->val;
        l2 = l2->next;
    }
    return max(sum1, sum2);
}

int main()
{
    Node *l1 = nullptr, *l2 = nullptr;
    Node *temp = nullptr;
    int len1, len2;
    cin >> len1 >> len2;

    while (len1--)
    {
        int val;
        cin >> val;
        if (temp == nullptr)
        {
            l1 = new Node(val);
            temp = l1;
        }
        else
        {
            temp->next = new Node(val);
            temp = temp->next;
        }
    }

    temp = nullptr;
    while (len2--)
    {
        int val;
        cin >> val;
        if (temp == nullptr)
        {
            l2 = new Node(val);
            temp = l2;
        }
        else
        {
            temp->next = new Node(val);
            temp = temp->next;
        }
    }

    cout << maxSum(l1, l2);

    delete l1, l2, temp;
    return 0;
}