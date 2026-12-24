// https://leetcode.com/problems/parallel-courses-iii/

#include <bits/stdc++.h>
using namespace std;

class Solution {
public:
    int minimumTime(int n, vector<vector<int>>& relations, vector<int>& time) {
      vector<vector<int>> adj(n);
      vector<int> indegree(n, 0);

      for(auto x : relations) {
        adj[x[0] - 1].push_back(x[1] - 1);
        indegree[x[1] - 1]++;
      }

      queue<int> q;
      vector<int> topo;

      for(int i = 0; i < indegree.size(); i++) {
        if(indegree[i] == 0) q.push(i);
      }

      while(!q.empty()) {
        int top = q.front();
        topo.push_back(q.front());
        q.pop();
        for(auto x : adj[top]) {
          indegree[x]--;
          if(indegree[x] == 0) q.push(x);
        }
      }

      vector<int> dist = time;
      int mx = -1;

      for (int u : topo) {
        mx = max(mx, dist[u]);
        for (int x : adj[u]) {
          dist[x] = max(dist[x], dist[u] + time[x]);
        }
      }

      return mx;
    }
};