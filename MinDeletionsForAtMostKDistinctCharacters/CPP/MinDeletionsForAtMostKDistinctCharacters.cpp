// https://leetcode.com/problems/minimum-deletions-for-at-most-k-distinct-characters/description/?envType=daily-question&envId=2026-12-22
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
  int minDeletion(string s, int k)
  {
    vector<int> num(26, 0);
    for (char &c : s)
    {
      num[(int)c - (int)'a']++;
    }

    sort(num.begin(), num.end());
    queue<int> counts;
    for (int i = 0; i < num.size(); i++)
    {
      if (num[i] > 0)
      {
        counts.push(num[i]);
      }
    }

    int answer = 0;
    while (counts.size() > k)
    {
      answer += counts.front();
      counts.pop();
    }

    return answer;
  }
};

int main()
{
  Solution solution;

  int result1 = solution.minDeletion("abc", 2);
  int result2 = solution.minDeletion("aabb", 2);
  int result3 = solution.minDeletion("yyyzz", 1);
}