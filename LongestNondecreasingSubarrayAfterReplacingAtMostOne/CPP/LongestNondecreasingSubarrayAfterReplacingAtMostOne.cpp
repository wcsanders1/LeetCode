// https://leetcode.com/problems/longest-non-decreasing-subarray-after-replacing-at-most-one-element/description/?envType=daily-question&envId=2026-12-16
#include <vector>
#include <unordered_set>
#include <queue>
#include <stack>
#include <string>
#include <unordered_map>
#include <numeric>
#include <algorithm>

using namespace std;

class Solution
{
public:
  int longestSubarray(vector<int> &nums)
  {
    int longest = 1;
    int n = nums.size();
    vector<int> pre(n, 1);
    vector<int> suf(n, 1);

    for (int i = 1; i < n; i++)
    {
      if (nums[i] >= nums[i - 1])
      {
        pre[i] += pre[i - 1];
        longest = max(longest, pre[i]);
      }
      else
      {
        longest = max(longest, pre[i - 1] + 1);
      }
    }

    for (int i = n - 2; i >= 0; i--)
    {
      if (nums[i + 1] >= nums[i])
      {
        suf[i] += suf[i + 1];
        longest = max(longest, suf[i]);
      }
      else
      {
        longest = max(longest, suf[i + 1] + 1);
      }
    }

    for (int i = 0; i < n - 2; i++)
    {
      if (nums[i] <= nums[i + 2])
      {
        longest = max(longest, pre[i] + suf[i + 2] + 1);
      }
    }

    return longest;
  }
};

int main()
{
  Solution solution;

  int result1 = solution.longestSubarray(*new vector<int>{1, 2, 3, 1, 2});  // 4
  int result2 = solution.longestSubarray(*new vector<int>{2, 2, 2, 2, 2});  // 5
  int result3 = solution.longestSubarray(*new vector<int>{3, -4, -2});      // 3
  int result4 = solution.longestSubarray(*new vector<int>{8, -8});          // 2
  int result5 = solution.longestSubarray(*new vector<int>{6, 3, 7, -3});    // 3
  int result6 = solution.longestSubarray(*new vector<int>{6, -2, 1, 0, 0}); // 4
}