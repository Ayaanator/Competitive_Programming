// https://leetcode.com/problems/maximum-good-subarray-sum/description/

#include <bits/stdc++.h>
using namespace std;

class Solution {
public:
    long long maximumSubarraySum(vector<int>& nums, int k) {
      vector<long long> prefix(nums.size() + 1, 0);
      for(int i = 1; i < prefix.size(); i++) prefix[i] = prefix[i - 1] + nums[i - 1];
      unordered_map<long long, long long> m;
      long long mx = LLONG_MIN;
      
      for(int i = 0; i < nums.size(); i++) {
        long long x = nums[i];
        if (!m.count(x) || prefix[i] < m[x]) m[x] = prefix[i];

        for (long long start : {x - k, x + k}) {
          if (m.count(start)) mx = max(mx, prefix[i + 1] - m[start]);
        }
      }

      return mx == LLONG_MIN ? 0 : mx;
    }
};