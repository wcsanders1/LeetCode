// NOT MINE: https://leetcode.com/problems/distinct-echo-substrings/solutions/492704/intuitive100-sliding-counter-with-pictur-2tsl/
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
  static constexpr long long R = 256;
  static constexpr long long Q = 1000000009;
  vector<long long> powers;
  vector<long long> hashes;

public:
  int distinctEchoSubstrings(string text)
  {
    int n = text.size();
    powers.assign(n + 1, 1);
    hashes.assign(n + 1, 0);

    for (int i = 1; i <= n; i++)
    {
      hashes[i] = (hashes[i - 1] * R + text[i - 1]) % Q;
      powers[i] = (powers[i - 1] * R) % Q;
    }

    unordered_set<long long> seen;
    for (int len = 1; len <= n / 2; len++)
    {
      int count = 0;
      for (int l = 0, r = len; l < n - len; l++, r++)
      {
        if (text[l] == text[r])
        {
          count++;
        }
        else
        {
          count = 0;
        }

        if (count == len)
        {
          seen.insert(getHash(l - len + 1, l + 1));
          count--;
        }
      }
    }

    return seen.size();
  }

private:
  long long getHash(int l, int r)
  {
    return (hashes[r] + Q - hashes[l] * powers[r - l] % Q) % Q;
  }
};

int main()
{
  Solution solution;

  int result1 = solution.distinctEchoSubstrings("abcabcabc");
  int result2 = solution.distinctEchoSubstrings("leetcodeleetcode");
  int result3 = solution.distinctEchoSubstrings("tiduxtiduxtiduxtiduxtiduxtiduxtiduxtiduxtiduxtiduxtiduxtiduxtiduxtiduxtiduxtiduxtiduxtiduxtiduxtiduxtiduxtiduxtiduxtiduxtiduxtiduxtiduxtiduxtiduxtiduxtiduxtiduxtiduxtiduxtiduxtiduxtiduxtiduxtiduxtiduxtiduxtiduxtiduxtiduxtiduxtiduxtiduxtiduxtiduxtiduxtiduxtiduxtiduxtiduxtiduxtiduxtiduxtiduxtiduxtiduxtiduxtiduxtiduxtidux");
}