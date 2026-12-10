#include <bits/stdc++.h>
using namespace std;

using ll = long long;

const int MAXS = 105;

string boundS;
ll memo[20][2][MAXS];
bool vis[20][2][MAXS];

// 以下三個函式依題目修改
bool allowed(int pos, int digit, bool started) {
    return true;
}

int trans(int state, int digit, int pos) {
    return state;
}

bool accept(bool started, int state) {
    // 全程未 started 代表數字 0
    return true;
}

ll dfs(int pos, bool tight, bool started, int state) {
    if (pos == (int)boundS.size())
        return accept(started, state);

    // tight=false 後，未來只與 pos、started、state 有關
    if (!tight && vis[pos][started][state])
        return memo[pos][started][state];

    int boundDigit = boundS[pos] - '0';
    int high = tight ? boundDigit : 9;

    ll ans = 0;

    for (int digit = 0; digit <= high; digit++) {
        bool nextTight = tight && (digit == boundDigit);
        bool nextStarted = started || (digit != 0);
        int nextState = state;

        if (nextStarted) {
            if (!allowed(pos, digit, started))
                continue;

            nextState = trans(state, digit, pos);
        }

        ans += dfs(pos + 1, nextTight,
                   nextStarted, nextState);
    }

    if (!tight) {
        vis[pos][started][state] = true;
        memo[pos][started][state] = ans;
    }

    return ans;
}

ll F(ll x) {
    if (x < 0) return 0;

    boundS = to_string(x);
    memset(vis, false, sizeof(vis));

    const int INITIAL_STATE = 0;
    return dfs(0, true, false, INITIAL_STATE);
}

ll solve(ll L, ll R) {
    return F(R) - F(L - 1);
}