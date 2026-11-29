#include <vector>
#include <numeric>

using namespace std;

class Solution {
private:
    vector<int> parent;

    int find(int x) {
        if (parent[x] != x) {
            parent[x] = find(parent[x]);
        }
        return parent[x];
    }

public:
    vector<bool> friendRequests(int n, vector<vector<int>>& restrictions, vector<vector<int>>& requests) {
        parent.resize(n);
        iota(parent.begin(), parent.end(), 0);

        vector<bool> ans;
        ans.reserve(requests.size());

        for (const auto& req : requests) {
            int pu = find(req[0]);
            int pv = find(req[1]);

            if (pu == pv) {
                ans.push_back(true);
                continue;
            }

            bool isValid = true;
            for (const auto& res : restrictions) {
                int px = find(res[0]);
                int py = find(res[1]);

                if ((pu == px && pv == py) || (pu == py && pv == px)) {
                    isValid = false;
                    break;
                }
            }

            ans.push_back(isValid);
            if (isValid) {
                parent[pu] = pv;
            }
        }

        return ans;
    }
};
