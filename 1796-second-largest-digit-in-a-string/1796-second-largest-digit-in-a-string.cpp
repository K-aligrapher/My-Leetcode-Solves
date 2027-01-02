class Solution {
public:
    int secondHighest(string s) {
        vector<int> arr;
        for(char c : s)
        {
            if(isdigit(c))
            {
            arr.push_back(int(c-'0'));
            }
        }

        sort(arr.begin(), arr.end());
        arr.erase(unique(arr.begin(), arr.end()), arr.end());

        if(arr.size()<=1)
        return -1;

        else
        return arr[arr.size()-2];
    }
};