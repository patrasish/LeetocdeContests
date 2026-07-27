#include<bits/stdc++.h>
using namespace std;

class Solution {
public:
    int largestInteger(int n, int s) {
        int res = 0;
        while(n--){
            int contri = min(9, s);
            res = res * 10 + contri;
            s -= contri;
        }
        return (s == 0) ? res : -1;
    }
};