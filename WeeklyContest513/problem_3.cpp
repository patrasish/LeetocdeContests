#include<bits/stdc++.h>
using namespace std;

class Solution {
public:
    vector<int> countTasks(vector<int>& tasks, vector<int>& shifts) {
        int n1 = (int)tasks.size(), n2 = (int)shifts.size();

        vector<long long>pref_sum(n1); pref_sum[0] = tasks[0];
        for(int i = 1; i < n1; ++i) pref_sum[i] = pref_sum[i-1] + tasks[i];

        vector<int>res(n2);
        long long in_hand = 0;

        for(int i = 0, ptr = 0; i < n2; ++i){
            if(ptr == n1){
                in_hand = 0;
                ptr = 0;
            }
            int l = ptr, r = n1 - 1, upto = -1;
            long long available = in_hand + shifts[i];
            while(l <= r){
                int mid = l + (r - l) / 2;
                long long req = pref_sum[mid] - ((ptr > 0) ? pref_sum[ptr-1] : 0);
                if(available >= req){
                    upto = mid;
                    l = mid + 1;
                }
                else
                    r = mid - 1;
            }
            if(upto == -1){
                in_hand = available;
                res[i] = n1 - ptr;
            }
            else{
                long long spending = pref_sum[upto] - ((ptr > 0) ? pref_sum[ptr-1] : 0);
                in_hand = available - spending;
                res[i] = n1 - 1 - upto;
                ptr = upto + 1;
            }
        }
        return res;
    }
};