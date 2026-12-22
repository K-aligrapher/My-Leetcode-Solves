class Solution {
public:
    int change(int amount, vector<int>& coins) {
        int n=coins.size();
        vector<unsigned> d(amount+1,0);
        d[0]=1;
        for(int c:coins)
        {
            for(int a=c;a<=amount;a++)
            d[a]+=d[a-c];
        }
        return d[amount];
    }
};