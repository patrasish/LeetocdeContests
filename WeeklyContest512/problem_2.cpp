#include<bits/stdc++.h>
using namespace std;

class Solution {
public:
    vector<vector<int>> aggregateTimeSeries(vector<vector<int>>& series1, vector<vector<int>>& series2) {
        int n1 = (int)series1.size(), n2 = (int)series2.size();
        int ptr1 = 0, ptr2 = 0;
        vector<vector<int>>res;
        while((ptr1 < n1) && (ptr2 < n2)){
            int key1 = series1[ptr1][0], val1 = series1[ptr1][1];
            int key2 = series2[ptr2][0], val2 = series2[ptr2][1];
            vector<int>contri(2);
            contri[0] = min(key1, key2); contri[1] = val1 + val2;
            if(key1 == key2){
                ++ptr1;
                ++ptr2;
            }
            else if(key1 < key2)
                ++ptr1;
            else
                ++ptr2;
            res.push_back(contri);
        }
        while(ptr1 < n1) res.push_back(series1[ptr1++]);
        while(ptr2 < n2) res.push_back(series2[ptr2++]);
        return res;
    }
};