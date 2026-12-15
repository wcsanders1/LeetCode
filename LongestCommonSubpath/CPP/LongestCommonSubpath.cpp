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
  int longestCommonSubpath(int n, vector<vector<int>> &paths)
  {
    if (paths.size() < 2)
    {
      return 0;
    }

    int end = INT32_MAX;
    for (auto &p : paths)
    {
      end = min(end, (int)p.size());
    }

    int start = 0;
    while (start <= end)
    {
      int pathSize = (end + start) / 2;
      if (pathExists(pathSize, paths))
      {
        start = pathSize + 1;
      }
      else
      {
        end = pathSize - 1;
      }
    }

    return end;
  }

private:
  static constexpr long long BASE = 165131;
  static constexpr long long MOD = 8417508174513;
  bool pathExists(int pathSize, vector<vector<int>> &paths)
  {
    if (pathSize < 1)
    {
      return true;
    }
    vector<int> &initialPath = paths[0];
    vector<long long> powers(pathSize + 1, 1);
    unordered_set<long long> hashes;

    for (int i = 1; i <= pathSize; i++)
    {
      powers[i] = (powers[i - 1] * BASE) % MOD;
    }

    long long currentHash = 0;
    for (int i = 0; i < pathSize; i++)
    {
      currentHash = (currentHash * BASE + initialPath[i]) % MOD;
    }

    hashes.insert(currentHash);

    for (int i = 1; i <= initialPath.size() - pathSize; i++)
    {
      currentHash = (currentHash - powers[pathSize - 1] * initialPath[i - 1]) % MOD;
      currentHash = currentHash < 0 ? currentHash + MOD : currentHash;
      currentHash = (currentHash * BASE + initialPath[i + pathSize - 1]) % MOD;
      hashes.insert(currentHash);
    }

    for (int i = 1; i < paths.size(); i++)
    {
      currentHash = 0;
      unordered_set<long long> next;

      for (int j = 0; j < pathSize; j++)
      {
        currentHash = (currentHash * BASE + paths[i][j]) % MOD;
      }

      if (hashes.find(currentHash) != hashes.end())
      {
        next.insert(currentHash);
      }

      for (int j = 1; j <= paths[i].size() - pathSize; j++)
      {
        currentHash = (currentHash - powers[pathSize - 1] * paths[i][j - 1]) % MOD;
        currentHash = currentHash < 0 ? currentHash + MOD : currentHash;
        currentHash = (currentHash * BASE + paths[i][j + pathSize - 1]) % MOD;

        if (hashes.find(currentHash) != hashes.end())
        {
          next.insert(currentHash);
        }
      }

      if (next.empty())
      {
        return false;
      }

      hashes = next;
    }

    return !hashes.empty();
  }
};

int main()
{
  Solution solution;

  int result1 = solution.longestCommonSubpath(5, *new vector<vector<int>>{{0, 1, 2, 3, 4}, {2, 3, 4}, {4, 0, 1, 2, 3}});
  int result2 = solution.longestCommonSubpath(3, *new vector<vector<int>>{{0}, {1}, {2}});
  int result3 = solution.longestCommonSubpath(5, *new vector<vector<int>>{{0, 1, 2, 3, 4}, {4, 3, 2, 1, 0}});
  int result4 = solution.longestCommonSubpath(3, *new vector<vector<int>>{{1, 2}, {1, 2}, {1, 3}});
}