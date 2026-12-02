#include <bits/.stdc++.h>
#define ll long long
using namespace std;

// reference: https://daisylum.tistory.com/15
struct kmp {  // 1-based
    string str, want;
    int S, W;
    vector<int> fail, start;
    // fail[i]  := want[1..i]의 proper prefix == suffix 최대 길이
    // start[]  := str에서 want가 등장하는 시작 인덱스 (1-based)
    kmp(const string& s, const string& w)
        : str(" " + s), want(" " + w), S(s.size()), W(w.size()) {}
    void getFail() {
        fail.assign(W + 1, 0);
        for (int i = 2, j = 0; i <= W; i++) {
            while (j && want[j + 1] != want[i]) j = fail[j];
            if (want[j + 1] == want[i]) j++;
            fail[i] = j;
        }
    }
    void getStart() {
        int i = 1, m = 0;
        while (i <= S) {
            for (; i <= S; i++, m++)
                if (m == W || str[i] != want[m + 1]) break;
            if (m == W) start.push_back(i - W);
            if (!m)
                i++;
            else
                m = fail[m];
        }
    }
};
