#include <iostream>
using namespace std;

// Returns the first occurence of character `ch` in the string `s`.
int bisectleft(const string &s, char ch)
{
    int l = 0, r = s.size(), mid, ans = -1;
    while (l <= r)
    {
        mid = (l + r) / 2;
        if (s[mid] == ch)
        {
            ans = mid;
            r = mid - 1;
        }
        else if (s[mid] < ch)
        {
            l = mid + 1;
        }
        else
        {
            r = mid - 1;
        }
    }
    return ans;
}

// Returns the last occurence of character `ch` in the string `s`.
int bisectright(const string &s, char ch)
{
    int l = 0, r = s.size(), mid, ans = -1;
    while (l <= r)
    {
        mid = (l + r) / 2;
        if (s[mid] == ch)
        {
            ans = mid;
            l = mid + 1;
        }
        else if (s[mid] < ch)
        {
            l = mid + 1;
        }
        else
        {
            r = mid - 1;
        }
    }
    return ans;
}

// Returns the frequency of character `ch` in the string `s`.
// For example - getCount("aabbccd", 'b') returns 2.
int getCount(const string &s, char ch)
{
    int leftmost = bisectleft(s, ch);
    int rightmost = bisectright(s, ch);
    return (leftmost == -1) ? 0 : rightmost - leftmost + 1;
}

int main()
{
    string s;
    cin >> s;

    int q;
    cin >> q;

    while (q--)
    {
        char ch;
        cin >> ch;
        cout << getCount(s, ch) << endl;
    }

    return 0;
}