// https://leetcode.com/problems/count-fertile-pyramids-in-a-land/description/?envType=daily-question&envId=2026-12-14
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
  int countPyramids(vector<vector<int>> &grid)
  {
    int rows = grid.size();
    int cols = grid[0].size();
    vector<vector<int>> dp1(rows, vector<int>(cols));
    vector<vector<int>> dp2(rows, vector<int>(cols));

    int total = 0;
    for (int row = rows - 2; row >= 0; row--)
    {
      for (int col = 1; col < cols - 1; col++)
      {
        if (grid[row][col] == 1 && grid[row + 1][col - 1] == 1 && grid[row + 1][col] == 1 && grid[row + 1][col + 1] == 1)
        {
          int mn = min(dp1[row + 1][col - 1], min(dp1[row + 1][col], dp1[row + 1][col + 1]));
          int nxt = 1 * (mn + 1);
          total += nxt;
          dp1[row][col] = nxt;
        }
      }
    }

    for (int row = 1; row < rows; row++)
    {
      for (int col = 1; col < cols - 1; col++)
      {
        if (grid[row][col] == 1 && grid[row - 1][col - 1] == 1 && grid[row - 1][col] == 1 && grid[row - 1][col + 1] == 1)
        {
          int mn = min(dp2[row - 1][col - 1], min(dp2[row - 1][col], dp2[row - 1][col + 1]));
          int nxt = 1 * (mn + 1);
          total += nxt;
          dp2[row][col] = nxt;
        }
      }
    }

    return total;
  }
};

int main()
{
  Solution solution;

  int result1 = solution.countPyramids(*new vector<vector<int>>{{1, 1, 1}, {1, 1, 1}});
  int result2 = solution.countPyramids(*new vector<vector<int>>{{1, 1, 1, 1, 0}, {1, 1, 1, 1, 1}, {1, 1, 1, 1, 1}, {0, 1, 0, 0, 1}});
}