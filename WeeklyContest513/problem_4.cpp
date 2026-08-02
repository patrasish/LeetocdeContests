#include<bits/stdc++.h>
using namespace std;

class Solution {
    long long res;
    void merge(int l, int r, vector<long long>& nums){
        int mid = l + (r - l) / 2;
        vector<long long>left, right;
        for(int i = l; i <= mid; ++i) left.push_back(nums[i]);
        for(int i = mid + 1; i <= r; ++i) right.push_back(nums[i]);
        int n1 = (int)left.size(), n2 = (int)right.size();
        int ptr1 = 0, ptr2 = 0, ptr = l;
        while((ptr1 < n1) || (ptr2 < n2)){
            if((ptr1 < n1) && ((ptr2 == n2) || (left[ptr1] <= right[ptr2]))){
                res += n2 - ptr2;
                nums[ptr++] = left[ptr1++];
            }
            else
                nums[ptr++] = right[ptr2++];
        }
    }
    void merge_sort(int l, int r, vector<long long>& nums){
        if(l == r)
            return;
        int mid = l + (r - l) / 2;
        merge_sort(l, mid, nums);
        merge_sort(mid + 1, r, nums);
        merge(l, r, nums);
        return;
    }
public:
    long long countRatioSubarrays(vector<int>& nums, int a, int b) {
        int n = (int)nums.size();
        for(int& x : nums)
            x = (x & 1) ? a : -b;
        res = 0;
        vector<long long> v(n + 1);
        for(int i = 1; i <=n; ++i) v[i] = nums[i-1] + v[i-1];
        merge_sort(0, n, v);
        // for(long long x : v) cout<<x<<" ";
        return res;
    }
};