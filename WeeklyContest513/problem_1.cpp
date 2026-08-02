#include<bits/stdc++.h>
using namespace std;

class Solution {
public:
    long long maxPairStrength(vector<int>& nums) {
        int n = (int)nums.size();
        long long res = 0;
        for(int l = 0; l < n; ++l){
            for(int r = l + 1; r < n; ++r){
                int g = __gcd(nums[l], nums[r]);
                int a = nums[l] / g, b = nums[r] / g;
                res = max(res, 1LL * a * b);
            }
        }
        return res;
    }
};