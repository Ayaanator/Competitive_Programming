// https://codeforces.com/contest/2148/problem/F

#include <bits/stdc++.h>

using namespace std;



int findSmallest(vector<vector<int>>& a, vector<int>& candidates, int idx, vector<bool>& u) {
  if (candidates.empty()) return -1;

  int best = -1;

  for (int i = 0; i < candidates.size(); i++) {
    int curr = candidates[i];
    if(u[curr]) continue;
    int j = idx;

    if (best == -1) {
      best = curr;
      continue;
    }

    while (j < a[curr].size() && j < a[best].size() && a[curr][j] == a[best][j]) {
      j++;
    }

    bool currIsSmaller = false;
    if (j == a[curr].size() && j < a[best].size()) {
      currIsSmaller = true;
    } else if (j < a[curr].size() && j < a[best].size() && a[curr][j] < a[best][j]) {
      currIsSmaller = true;
    }

    if (currIsSmaller) {
      best = curr;
    }
  }

  return best;
}

void solve() {
  vector<pair<int, vector<int>>> mn(3 * 1e5, {(int)(3 * 1e5), {}});
  
  vector<vector<int>> arr;
  int n = 0;
  cin >> n;
  int biggest = 0;

  vector<bool> used(n + 1, false);

  for(int i = 0; i < n; i++) {
    int k = 0;
    cin >> k;
    biggest = max(biggest, k);
    if (k > (int)mn.size()) mn.resize(k, {(int)(3 * 1e5), {}});
    vector<int> v;

    for(int j = 0; j < k; j++) {
      int x;
      cin >> x;

      if(x < mn[j].first) {
        mn[j] = {x, {i}};
      } else if(x == mn[j].first) {
        mn[j].second.push_back(i);
      }

      v.push_back(x);
    }

    arr.push_back(v);
  }

  vector<int> ans(biggest, -1);

  int ctr = 0;

  while(ctr < biggest) {
    int smallest = findSmallest(arr, mn[ctr].second, ctr, used);
    for(int i = ctr; i < arr[smallest].size(); i++) {
      ans[i] = arr[smallest][i];
      ctr++;
    } 

    used[smallest] = true;
  }

  //cout << "DEBUG\n";

  for(auto c : ans) {
    cout << c << " ";
  }

  cout << "\n";
}

int main() {
  int t;
  cin >> t;
  while(t--) {
    solve();
  }

  return 0;
}