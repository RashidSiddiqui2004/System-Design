#include <iostream>
using namespace std;

// q - number of queries
// n - number of words in dictionary
// O(q*n*log(n))

class ShortestWordDistance
{
    unordered_map<string, vector<int>> locations;

public:
    ShortestWordDistance(vector<std::string> words)
    {
        locations.clear();
        int n = words.size();
        for (int i = 0; i < n; i++)
        {
            locations[words[i]].push_back(i);
        }
    }
    int findShortestDist(const string &a, const string &b)
    {
        int minDistance = INT_MAX;
        auto v = locations[b];
        int sz = v.size();
        for (auto i : locations[a])
        {
            // upper_bound returns smallest j such that v[j] > i
            auto itr = upper_bound(v.begin(), v.end(), i) - v.begin();
            if(itr!=sz){
                minDistance = min(minDistance, abs(v[itr] - i));
            }
            --itr;
            if(itr>=0){
                minDistance = min(minDistance, abs(v[itr] - i));
            }
        }
        return minDistance;
    }
};

int main(){
    int n;
    cin>>n;
    vector<string> words(n);
    for (size_t i = 0; i < n; i++)
    {
        cin>>words[i];
    }
    
    ShortestWordDistance obj = ShortestWordDistance(words);
    
    int q;cin>>q;

    for (size_t i = 0; i < q; i++)
    {
        string a,b;
        cin>>a>>b; 
        cout<<obj.findShortestDist(a,b)<<endl;
    }
    
    return 0;
}