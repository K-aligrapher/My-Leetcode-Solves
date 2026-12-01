#include <numeric>

class Solution {
public:
    int nthUglyNumber(int n, int a, int b, int c) {
        long long la = a, lb = b, lc = c;
        
        long long ab = lcm(la, lb);
        long long bc = lcm(lb, lc);
        long long ac = lcm(la, lc);
        long long abc = lcm(ab, lc);
        
        long long left = 1;
        long long right = 2e9; 
        
        while (left < right) {
            long long mid = left + (right - left) / 2;
            
            long long count = (mid / la) + (mid / lb) + (mid / lc)
                            - (mid / ab) - (mid / bc) - (mid / ac)
                            + (mid / abc);
            
            if (count < n) {
                left = mid + 1;
            } else {
                right = mid;
            }
        }
        
        return static_cast<int>(left);
    }
};