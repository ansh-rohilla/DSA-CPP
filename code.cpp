#include <iostream>
#include <vector>
#include <climits>
using namespace std;

int main() {
    int n;
    cout << "Enter number of locations: ";
    cin >> n;

    vector<vector<int>> cost(n, vector<int>(n));
    cout << "Enter travel time matrix (" << n << "x" << n << "):\n";
    for (int i = 0; i < n; i++)
        for (int j = 0; j < n; j++)
            cin >> cost[i][j];

    int FULL_MASK = (1 << n) - 1;
    vector<vector<int>> dp(1 << n, vector<int>(n, INT_MAX));
    vector<vector<int>> parent(1 << n, vector<int>(n, -1));

    dp[1][0] = 0; // start at city 0, only city 0 visited

    for (int mask = 1; mask <= FULL_MASK; mask++) {
        for (int i = 0; i < n; i++) {
            if (!(mask & (1 << i)) || dp[mask][i] == INT_MAX) continue;

            for (int j = 0; j < n; j++) {
                if (mask & (1 << j)) continue; // already visited

                int newMask = mask | (1 << j);
                int newCost = dp[mask][i] + cost[i][j];

                if (newCost < dp[newMask][j]) {
                    dp[newMask][j] = newCost;
                    parent[newMask][j] = i;
                }
            }
        }
    }

    int minCost = INT_MAX, lastCity = -1;
    for (int i = 1; i < n; i++) {
        if (dp[FULL_MASK][i] == INT_MAX) continue;
        int total = dp[FULL_MASK][i] + cost[i][0];
        if (total < minCost) {
            minCost = total;
            lastCity = i;
        }
    }

    vector<int> route;
    int mask = FULL_MASK, curr = lastCity;
    while (curr != -1) {
        route.push_back(curr);
        int prevCity = parent[mask][curr];
        mask ^= (1 << curr);
        curr = prevCity;
    }
    route.push_back(0);

    cout << "\nMinimum travel time for full loop: " << minCost << endl;
    cout << "Optimal route: ";
    for (int i = route.size() - 1; i >= 0; i--)
        cout << route[i] << " -> ";
    cout << "0 (back to start)\n";

    return 0;
}