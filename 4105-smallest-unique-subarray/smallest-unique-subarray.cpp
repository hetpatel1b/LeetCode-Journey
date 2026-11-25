
class Solution {
public:
    struct State {
        int len = 0;
        int link = -1;
        int cnt = 0;
        unordered_map<int, int> next;
    };

    int smallestUniqueSubarray(vector<int>& nums) {
        int n = nums.size();
        vector<State> st(2 * n + 1);

        int sz = 1, last = 0;

        // Build suffix automaton
        for (int x : nums) {
            int cur = sz++;
            st[cur].len = st[last].len + 1;
            st[cur].cnt = 1;

            int p = last;

            while (p != -1 && !st[p].next.count(x)) {
                st[p].next[x] = cur;
                p = st[p].link;
            }

            if (p == -1) {
                st[cur].link = 0;
            } else {
                int q = st[p].next[x];

                if (st[p].len + 1 == st[q].len) {
                    st[cur].link = q;
                } else {
                    int clone = sz++;
                    st[clone] = st[q];
                    st[clone].len = st[p].len + 1;
                    st[clone].cnt = 0;

                    while (p != -1 &&
                           st[p].next.count(x) &&
                           st[p].next[x] == q) {
                        st[p].next[x] = clone;
                        p = st[p].link;
                    }

                    st[q].link = st[cur].link = clone;
                }
            }

            last = cur;
        }

        // Sort states by length using counting sort
        vector<int> freq(n + 1, 0), order(sz);

        for (int i = 0; i < sz; i++)
            freq[st[i].len]++;

        for (int i = 1; i <= n; i++)
            freq[i] += freq[i - 1];

        for (int i = sz - 1; i >= 0; i--)
            order[--freq[st[i].len]] = i;

        // Calculate occurrence counts
        for (int i = sz - 1; i > 0; i--) {
            int v = order[i];
            st[st[v].link].cnt += st[v].cnt;
        }

        // Find minimum unique subarray length
        int ans = n;

        for (int i = 1; i < sz; i++) {
            if (st[i].cnt == 1) {
                ans = min(ans, st[st[i].link].len + 1);
            }
        }

        return ans;
    }
};
