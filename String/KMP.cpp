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
    // m := i까지 봤을때, 끝부분이 want의 prefix와 일치하는 최대 길이
    kmp(const string& s, const string& w)
        : str(" " + s), want(" " + w), S(s.size()), W(w.size()) {}
    void getFail() {
        fail.assign(W + 1, 0);
        for (int i = 2, m = 0; i <= W; i++) { // i should start from 2
            while (m && want[m + 1] != want[i]) m = fail[m];
            if (want[m + 1] == want[i]) m++;
            fail[i] = m;
        }
    }
    void getStart() {
        for (int i = 1, m = 0; i <= S; i++) {
            while (m && str[i] != want[m + 1]) m = fail[m];
            if (str[i] == want[m + 1]) m++;
            if (m == W) {
                // str[i-W+1..i] == want[1..W]
                start.push_back(i - W + 1);
                m = fail[m];
            }
        }
    }
};
