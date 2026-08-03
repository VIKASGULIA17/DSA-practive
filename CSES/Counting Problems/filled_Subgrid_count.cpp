#include <bits/stdc++.h>
using namespace std;
int n;
void solve(vector<string> &grid, char ch)
{
    long long res = 0;
    vector<long long> dp(n, 0);

    for (int i = 0; i < n; i++)
    {
        vector<long long> temp(n, 0);

        for (int j = 0; j < n; j++)
        {
            if (grid[i][j] != ch)
            {

                continue;
            }

            if (i == 0 || j == 0)
            {

                temp[j] = 1;
            }
            else
            {

                temp[j] = min({dp[j], temp[j - 1], dp[j - 1]}) + 1;
            }

            res += temp[j];
        }

        dp = temp;
    }

    cout << res << "\n";
}
int main()
{

    int m, k;
    cin >> m >> k;

    vector<string> grid(m);
    set<char> t;

    for (int i = 0; i < m; i++)
    {
        string s;
        cin >> s;
        grid[i] = s;
        for (char ch : s)
            t.insert(ch);
    }
    n = m;

    // cout<<t.size();
    for (auto &ch : t)
        // res.push_back(solve(grid,ch));
        solve(grid, ch);

    // for(auto i:res)cout<<i<<endl;
}