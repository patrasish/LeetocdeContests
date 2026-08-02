#include<bits/stdc++.h>
using namespace std;

class Solution {
public:
    int countRatioSubarrays(vector<int>& nums, int a, int b) {
        int res = 0, n = (int)nums.size();
        for(int l = 0; l < n; ++l){
            for(int r = l, cur = 0; r < n; ++r){
                cur += (nums[r] & 1) ? a : -b;
                res += (cur >= 0);
            }
        }
        return res;
    }
};