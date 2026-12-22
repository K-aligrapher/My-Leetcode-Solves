class Solution {
public:
    vector<int> dailyTemperatures(vector<int>& temperatures) {
        vector<int> r(temperatures.size(),0),st;
        for(int i=0;i<temperatures.size();i++)
        {
            while(st.size() && temperatures[i]>temperatures[st.back()])
            {
                r[st.back()]=i-st.back();
                st.pop_back();
            }
            st.push_back(i);
        }
        return r;
    }
};