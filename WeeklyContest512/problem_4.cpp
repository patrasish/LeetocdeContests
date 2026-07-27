#include<bits/stdc++.h>
using namespace std;

class Solution {
    struct Node{
        int row;
        int col;
        int parity;
        long long cost;
        Node(int r, int c, int p, long long co) : row{r}, col{c}, parity{p}, cost{co}{}
    };
    struct Comp{
        bool operator()(const Node& a, const Node& b){
            return a.cost > b.cost;
        }
    };
public:
    long long minCost(int m, int n, vector<vector<int>>& penalty) {
        vector<vector<vector<long long>>> dp(m, vector<vector<long long>>(n, vector<long long>(2, -1)));
        priority_queue<Node, vector<Node>, Comp> pq;
        pq.push(Node(0, 0, 1, 1LL));
        long long maxi = 0;
        while(!pq.empty()){
            Node cur_node = pq.top(); pq.pop();
            int r = cur_node.row, c = cur_node.col, p = cur_node.parity;
            long long cost = cur_node.cost;
            if(dp[r][c][p] != -1) continue;
            dp[r][c][p] = cost;
            maxi = max(maxi, cost);
            // wait
            long long temp = cost + penalty[r][c];
            pq.push(Node(r, c, 1 - p, temp));

            // right
            if(c + 1 < n){
                long long t_cost = 1LL * (r + 1) * (c + 2) + cost;
                if(p == 0)
                    t_cost += penalty[r][c];
                pq.push(Node(r, c + 1, 1 - p, t_cost));
            }
            // down
            if(r + 1 < m){
                long long t_cost = 1LL * (r + 2) * (c + 1) + cost;
                if(p == 0)
                    t_cost += penalty[r][c];
                pq.push(Node(r + 1, c, 1 - p, t_cost));
            }
            // up
            if(r > 0){
                long long t_cost = 1LL * r * (c + 1) + cost;
                if(p == 1)
                    t_cost += penalty[r][c];
                pq.push(Node(r - 1, c, 1 - p, t_cost));
            }
            // left
            if(c > 0){
                long long t_cost = 1LL * c * (r + 1) + cost;
                if(p == 1)
                    t_cost += penalty[r][c];
                pq.push(Node(r, c - 1, 1 - p, t_cost));
            }
        }
        return min(dp[m-1][n-1][0], dp[m-1][n-1][1]);
    }
};