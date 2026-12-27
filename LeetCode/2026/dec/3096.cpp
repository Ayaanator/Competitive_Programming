// https://leetcode.com/problems/minimum-levels-to-gain-more-points/

#include <bits/stdc++.h>
using namespace std;

class Solution {
public:
  int minimumLevels(vector<int>& possible) {
    int n = possible.size();
    int total = 0;
    for (int level : possible) {
      total += (level == 1) ? 1 : -1;
    }

    int alice = 0;

    for (int i = 0; i < n - 1; i++) {
      alice += (possible[i] == 1) ? 1 : -1;
      int bob = total - alice;

      if (alice > bob) {
        return i + 1;  
      }
    }
    return -1;
  }
};