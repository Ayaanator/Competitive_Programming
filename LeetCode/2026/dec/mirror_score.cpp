// https://leetcode.com/problems/find-mirror-score-of-a-string/
#include <bits/stdc++.h>
using namespace std;

class Solution {
public:
    long long calculateScore(string s) {
      vector<stack<int>> m(26);
      long long score = 0;

      for (int i = 0; i < s.size(); i++) {
        int curr = s[i] - 'a';
        int mirror = 25 - curr;

        if (!m[mirror].empty()) {
          int j = m[mirror].top();
          m[mirror].pop();
          score += i - j;
        } else {
          m[curr].push(i);
        }
      }

      return score;
    }
};