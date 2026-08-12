#include <bits/stdc++.h>
using namespace std;

int bitcnt(int x) {
    return __builtin_popcount((unsigned)x);
}

bool check(int n, int a, int b) {
    ofstream input("duipai.in");
    input << 1 << '\n';
    input << n << ' ' << a << ' ' << b << '\n';
    input.close();

    system("./Hyperspace_Pairing.bin < duipai.in > duipai.out");

    ifstream output("duipai.out");
    string s;
    if (!(output >> s)) {
        cout << "没有输出\n";
        return false;
    }
    for (char &c : s) c = tolower(c);

    if (s != "yes") {
        cout << "应该输出 Yes，却输出了 " << s << '\n';
        return false;
    }

    int total = 1 << n;
    int need = (1 << (n - 1)) - 1;
    vector<int> vis(total);

    for (int i = 1; i <= need; i++) {
        int u, v;
        if (!(output >> u >> v)) {
            cout << "pair 数量不够\n";
            return false;
        }
        if (bitcnt(u ^ v) != 2) {
            cout << "两个点不相邻: " << u << ' ' << v << ", xor = " << (u ^ v) << '\n';
            return false;
        }
        vis[u] = vis[v] = 1;
    }

    return true;
}

int main() {
    for (int n = 2; n <= 22; n++) {
        cout << "正在遍历 n = " << n << '\n';
        for (int a = 0; a < (1 << n); a++) {
            for (int b = a + 1; b < (1 << n); b++) {
                if (bitcnt(a) % 2 != bitcnt(b) % 2) continue;
                if (!check(n, a, b)) {
                    cout << "找到错误样例:\n";
                    cout << "1\n" << n << ' ' << a << ' ' << b << '\n';
                    return 0;
                }
            }
        }
        cout << "n = " << n << " 全部通过\n";
    }

    cout << "题目范围内没有发现错误\n";
    return 0;
}
