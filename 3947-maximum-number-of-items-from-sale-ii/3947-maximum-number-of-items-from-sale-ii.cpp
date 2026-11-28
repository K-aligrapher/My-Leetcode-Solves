#include <vector>
#include <algorithm>
#include <climits>

using namespace std;

class Solution {
public:
    long long maximumSaleItems(vector<vector<int>>& items, int budget) {
        int n = items.size();
        vector<int> freq(n + 1, 0);
        long long min_price = LLONG_MAX;

        // 1. Count factor frequencies and find the minimum item price
        for (const auto& item : items) {
            freq[item[0]]++;
            min_price = min(min_price, (long long)item[1]);
        }

        // 2. Sieve-like step: count how many items have a factor divisible by f
        vector<int> multiples_count(n + 1, 0);
        for (int f = 1; f <= n; ++f) {
            if (freq[f] == 0) continue;
            for (int m = f; m <= n; m += f) {
                multiples_count[f] += freq[m];
            }
        }

        // 3. Sort items by price ascending
        sort(items.begin(), items.end(), [](const vector<int>& a, const vector<int>& b) {
            return a[1] < b[1];
        });

        long long rem_budget = budget;
        long long total_items = 0;

        // 4. Greedily buy "doubles" (1 paid + 1 free) while price < 2 * min_price
        for (const auto& item : items) {
            int factor = item[0];
            long long price = item[1];

            if (price >= 2 * min_price) {
                break;
            }

            // Exclude the item itself (i != j)
            long long max_doubles = multiples_count[factor] - 1;
            if (max_doubles <= 0) continue;

            long long can_buy = min(max_doubles, rem_budget / price);
            total_items += can_buy * 2;
            rem_budget -= can_buy * price;
        }

        // 5. Spend remaining budget on single copies of the cheapest item
        total_items += rem_budget / min_price;

        return total_items;
    }
};
