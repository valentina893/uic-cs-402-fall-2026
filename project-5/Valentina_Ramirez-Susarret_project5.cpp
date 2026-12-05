#include <vector>
#include <string>
#include <utility>
#include <algorithm>
#include <climits>
#include <cmath>
#include <iostream>

#include "Valentina_Ramirez-Susarret_project5.h"

using namespace std;

/****************
 * INSTRUCTIONS *
 ****************
 *
 * - Replace all instances of "Firstname_Lastname" with your firstname and
 *   your last name. This include the .h and .cpp files, along with the
 *   header guards at the top of the .h file.
 *
 * - Implement solutions to the problems described below.
 *   You must follow the specifications as written below.
 *
 * - Certain function signatures may not be modified (as it will affect auto
 *   grading). These functions will be specified.
 *
 * - You are allowed to add helper functions. Be sure to add the appropriate
 *   function prototypes in "Firstname_Lastname_project5.h."
 *
 * - If you are working in a group, please modify the comments directly below.
 *   
 * - IMPORTANT: If you are working in a group, every member is expected to submit their
 *   source code individually.
 *
 */


/*** GROUP PROJECT ***/
// Please list ALL of your other group members as comments below.
//   Member 1
//   Member 2


/* Problem 1: Light Post Problem (Trees + Dynamic Programming) */
static void light_post_dfs(int u, int p, const vector<vector<int>>& adj, 
                           const vector<int>& costs, 
                           vector<vector<int>>& dp) {
    dp[u][0] = costs[u];
    dp[u][1] = 0;
    dp[u][2] = 0;

    int sum_children_012 = 0;
    int min_child_diff = 1e9; // To ensure at least one child covers u for state 1 if needed
    bool has_children = false;

    for (int v : adj[u]) {
        if (v == p) continue;
        has_children = true;
        light_post_dfs(v, u, adj, costs, dp);

        dp[u][0] += min({dp[v][0], dp[v][1], dp[v][2]});
        
        int best_v = min(dp[v][0], dp[v][1]);
        sum_children_012 += best_v;
        min_child_diff = min(min_child_diff, dp[v][0] - best_v);
    }

    if (!has_children) {
        dp[u][1] = 1e9; // Leaf node cannot be covered by children
        dp[u][2] = 1e9; // Leaf node cannot be covered by parent alone without being addressed
    } else {
        dp[u][1] = sum_children_012 + max(0, min_child_diff);
        dp[u][2] = sum_children_012;
    }
}

static void light_post_reconstruct(int u, int p, int state, const vector<vector<int>>& adj, 
                                   const vector<int>& costs, const vector<vector<int>>& dp, 
                                   vector<int>& chosen) {
    if (state == 0) {
        chosen.push_back(u);
        for (int v : adj[u]) {
            if (v == p) continue;
            int next_state = 0;
            int b0 = dp[v][0], b1 = dp[v][1], b2 = dp[v][2];
            if (b0 <= b1 && b0 <= b2) next_state = 0;
            else if (b1 <= b0 && b1 <= b2) next_state = 1;
            else next_state = 2;
            light_post_reconstruct(v, u, next_state, adj, costs, dp, chosen);
        }
    } else if (state == 1) {
        // At least one child must be in state 0
        int forced_idx = -1;
        int best_diff = 1e9;
        for (int v : adj[u]) {
            if (v == p) continue;
            int diff = dp[v][0] - min(dp[v][0], dp[v][1]);
            if (diff < best_diff) {
                best_diff = diff;
                forced_idx = v;
            }
        }
        for (int v : adj[u]) {
            if (v == p) continue;
            int next_state = 0;
            if (v == forced_idx) {
                next_state = 0;
            } else {
                next_state = (dp[v][0] < dp[v][1]) ? 0 : 1;
            }
            light_post_reconstruct(v, u, next_state, adj, costs, dp, chosen);
        }
    } else {
        // state == 2: covered by parent, children can be in state 0 or 1
        for (int v : adj[u]) {
            if (v == p) continue;
            int next_state = (dp[v][0] < dp[v][1]) ? 0 : 1;
            light_post_reconstruct(v, u, next_state, adj, costs, dp, chosen);
        }
    }
}

pair<int, vector<int>> light_post_problem(int n, const vector<Edge>& edges, const vector<int>& costs) {
    if (n == 0) return {0, {}};
    if (n == 1) return {costs[0], {0}};

    vector<vector<int>> adj(n);
    for (const auto& edge : edges) {
        adj[edge.u].push_back(edge.v);
        adj[edge.v].push_back(edge.u);
    }

    vector<vector<int>> dp(n, vector<int>(3, 0));
    light_post_dfs(0, -1, adj, costs, dp);

    int root_state = 0;
    int min_cost = min({dp[0][0], dp[0][1], dp[0][2]});
    if (min_cost == dp[0][0]) root_state = 0;
    else if (min_cost == dp[0][1]) root_state = 1;
    else root_state = 2;

    vector<int> chosen;
    light_post_reconstruct(0, -1, root_state, adj, costs, dp, chosen);
    sort(chosen.begin(), chosen.end());
    return {min_cost, chosen};
}


/* Problem 2: Smallest Subset Sum (Dynamic Programming) */
vector<pair<unsigned int,string>> smallest_subset_sum(unsigned int n, unsigned int t, const vector<pair<unsigned int, string>>& values) {
    // DP table: dp[i][j] stores {min_size, valid}
    // To reconstruct lexicographically first minimum-size subset, we track choices.
    const int INF = 1e9;
    vector<vector<int>> min_size(n + 1, vector<int>(t + 1, INF));
    vector<vector<bool>> take(n + 1, vector<bool>(t + 1, false));

    for (unsigned int i = 0; i <= n; ++i) {
        min_size[i][0] = 0;
    }

    for (unsigned int i = 1; i <= n; ++i) {
        unsigned int val = values[i - 1].first;
        for (unsigned int j = 0; j <= t; ++j) {
            // Option 1: Do not take item i-1
            int size_not_take = min_size[i - 1][j];
            int size_take = INF;

            if (j >= val && min_size[i - 1][j - val] != INF) {
                size_take = min_size[i - 1][j - val] + 1;
            }

            if (size_not_take <= size_take && size_not_take != INF) {
                min_size[i][j] = size_not_take;
                take[i][j] = false;
            } else if (size_take != INF) {
                min_size[i][j] = size_take;
                take[i][j] = true;
            } else {
                min_size[i][j] = INF;
                take[i][j] = false;
            }
        }
    }

    vector<pair<unsigned int, string>> result;
    if (min_size[n][t] == INF) return result;

    unsigned int curr_j = t;
    vector<unsigned int> indices;
    for (int i = n; i >= 1; --i) {
        if (take[i][curr_j]) {
            indices.push_back(i - 1);
            curr_j -= values[i - 1].first;
        }
    }

    reverse(indices.begin(), indices.end());
    for (unsigned int idx : indices) {
        result.push_back({idx, values[idx].second});
    }

    return result;
}


/* Tree Optimization (Trees + Dynamic Programming) */
static int get_tree_size(TreeNode* v) {
    if (!v) return 0;
    return 1 + get_tree_size(v->left_child) + get_tree_size(v->right_child);
}

static vector<double> solve_tree_opt(TreeNode* v, const vector<double>& node_upgrade, unsigned int max_budget) {
    if (!v) {
        return {0.0};
    }

    vector<double> left_dp = solve_tree_opt(v->left_child, node_upgrade, max_budget);
    vector<double> right_dp = solve_tree_opt(v->right_child, node_upgrade, max_budget);

    int sz_left = left_dp.size() - 1;
    int sz_right = right_dp.size() - 1;
    int my_max_budget = min((int)max_budget, 1 + sz_left + sz_right);

    vector<double> dp(my_max_budget + 1, 1e18);

    for (int k = 0; k <= my_max_budget; ++k) {
        // Case 1: v is not upgraded
        double delay_not = v->delay;
        for (int k1 = 0; k1 <= min(k, sz_left); ++k1) {
            int k2 = k - k1;
            if (k2 >= 0 && k2 <= sz_right) {
                double lat = max(left_dp[k1], right_dp[k2]) + delay_not;
                dp[k] = min(dp[k], lat);
            }
        }

        // Case 2: v is upgraded (requires at least 1 budget)
        if (k >= 1) {
            double delay_up = node_upgrade[v->id];
            int rem_k = k - 1;
            for (int k1 = 0; k1 <= min(rem_k, sz_left); ++k1) {
                int k2 = rem_k - k1;
                if (k2 >= 0 && k2 <= sz_right) {
                    double lat = max(left_dp[k1], right_dp[k2]) + delay_up;
                    dp[k] = min(dp[k], lat);
                }
            }
        }
    }

    return dp;
}

double tree_optimization(int n, TreeNode* root, vector<double>& node_upgrade, unsigned int upgrade_budget) {
    if (!root) return 0.0;
    vector<double> root_dp = solve_tree_opt(root, node_upgrade, upgrade_budget);
    unsigned int best_k = min((int)upgrade_budget, (int)(root_dp.size() - 1));
    return root_dp[best_k];
}

void test_light_post() {
    int n1 = 1;
    std::vector<Edge> e1 = {};
    std::vector<int> c1 = {5};

    int n2 = 2;
    std::vector<Edge> e2 = { Edge(0,1) };
    std::vector<int> c2 = {1, 2};

    int n3 = 3;
    std::vector<Edge> e3 = { Edge(0,1), Edge(0,2) };
    std::vector<int> c3 = {50, 2, 3};

    std::pair<int, std::vector<int>> sol1 = {5, {0}};
    std::pair<int, std::vector<int>> sol2 = {1, {0}};
    std::pair<int, std::vector<int>> sol3 = {5, {1,2}};

    auto ans1 = light_post_problem(n1, e1, c1);
    auto ans2 = light_post_problem(n2, e2, c2);
    auto ans3 = light_post_problem(n3, e3, c3);

    double total_score = 3.0;
    double score = 0.0;

    if(ans1 == sol1) {
        ++score;
    } else {
        cout << "light_post test1 failed\n";
    }
    if(ans2 == sol2) {
        ++score;
    } else {
        cout << "light_post test2 failed\n";
    }
    if(ans3 == sol3) {
        ++score;
    } else {
        cout << "light_post test3 failed\n";
    }

    cout << score << " light_post tests passed, " << 3 - score << " failed\n";
}

int main() {
    test_light_post();
    return 0;
}