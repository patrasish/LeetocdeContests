#include<bits/stdc++.h>
using namespace std;

class BC{
private:
    const int MOD;
    vector<int> factorial;
    vector<int> inv_factorial;

    int mod_mul(int a, int b){
        return (1LL * a * b) % MOD;
    }
    int get_power(int a, int n){
        if(n == 0) return 1;
        int res = get_power(a, (n >> 1));
        res = mod_mul(res, res);
        if(n & 1)
            res = mod_mul(res, a);
        return res;
    }
public:
    BC(int n, int mod) : MOD{mod}
    {
        factorial.resize(n+1);
        inv_factorial.resize(n+1);
        factorial[0] = 1;
        for(int i = 1; i <= n; ++i) factorial[i] = mod_mul(i, factorial[i-1]);
        inv_factorial[n] = get_power(factorial[n], MOD-2);
        for(int i = n-1; i >= 0; --i)
            inv_factorial[i] = mod_mul(i+1, inv_factorial[i+1]);
    }
    int get_ncr(int n, int k){
        if(k > n)
            return 0;
        int u = factorial[n], l = mod_mul(inv_factorial[k], inv_factorial[n-k]);
        return mod_mul(u, l);
    }

};
class Solution {
    const int MOD = (int)1e9 + 7;
public:
    int countValidSequences(int n, int k) {
        BC obj(n + k, MOD);
        int res = obj.get_ncr(n - 1, k - 1);
        int N = n - k;
        if(N & 1)
            return res;
        N >>= 1;
        res -= obj.get_ncr(N + k - 1, k - 1);
        if(res < 0)
            res += MOD;
        return res;
    }
};