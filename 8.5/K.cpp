#include <cassert>
#include <cmath>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <algorithm>
#include <bitset>
#include <chrono>
#include <complex>
#include <deque>
#include <functional>
#include <iostream>
#include <limits>
#include <map>
#include <numeric>
#include <queue>
#include <random>
#include <set>
#include <sstream>
#include <string>
#include <unordered_map>
#include <unordered_set>
#include <utility>
#include <vector>

using namespace std;

using Int = long long;

template <class T> ostream &operator<<(ostream &os, const vector<T> &as);
template <class T1, class T2> ostream &operator<<(ostream &os, const pair<T1, T2> &a) { return os << "(" << a.first << ", " << a.second << ")"; };
template <class T> ostream &operator<<(ostream &os, const vector<T> &as) { const int sz = as.size(); os << "["; for (int i = 0; i < sz; ++i) { if (i >= 256) { os << ", ..."; break; } if (i > 0) { os << ", "; } os << as[i]; } return os << "]"; }
template <class T> void pv(T a, T b) { for (T i = a; i != b; ++i) cerr << *i << " "; cerr << endl; }
template <class T> bool chmin(T &t, const T &f) { if (t > f) { t = f; return true; } return false; }
template <class T> bool chmax(T &t, const T &f) { if (t < f) { t = f; return true; } return false; }
#define COLOR(s) ("\x1b[" s "m")


#ifdef LOCAL
constexpr int E = 16;
#else
constexpr int E = 16;
#endif
constexpr int MAX_U = 11451;

int U;
int nxt[MAX_U][2], wrt[MAX_U][2], mov[MAX_U][2];
int Q0, QH, P0;

void judge() {
  for (int u = 0; u < U; ++u) for (int c = 0; c < 2; ++c) {
    assert(0 <= nxt[u][c]); assert(nxt[u][c] < U);
    assert(0 <= wrt[u][c]); assert(wrt[u][c] <= 1);
    assert(-1 <= mov[u][c]); assert(mov[u][c] <= +1);
  }
  assert(0 <= Q0); assert(Q0 < U);
  assert(0 <= QH); assert(QH < U);
  assert(0 <= P0);
  
  constexpr int LIM = 1 << E;
  for (int seed = 0; seed < 10; ++seed) {
    mt19937_64 rng(seed);
    const int N = 1 + rng() % (LIM - 1);
    const int K = rng() % LIM;
    vector<int> A(N);
    for (int i = 0; i < N; ++i) A[i] = rng() % LIM;
    int expected = 0;
    for (int i = 0; i < N; ++i) if (A[i] > K) ++expected;
cerr<<"seed = "<<seed<<": N = "<<N<<", K = "<<K<<", A = "<<A<<endl;
    
    const int tapeLen = (3 + N + 1) * E;
    vector<int> tape(tapeLen, 0);
    for (int e = 0; e < E; ++e) tape[1 * E + e] = N >> e & 1;
    for (int e = 0; e < E; ++e) tape[2 * E + e] = K >> e & 1;
    for (int i = 0; i < N; ++i) for (int e = 0; e < E; ++e) tape[(3 + i) * E + e] = A[i] >> e & 1;
    
    int step = 0;
    int u = Q0;
    int p = P0;
    for (step = 0; ; ++step) {
      ++step;
      assert(0 <= p); assert(p < tapeLen);
      /*
      for (int x = 0; x < tapeLen; ++x) {
        if (x == p) cerr << COLOR("91");
        cerr << tape[x];
        if (x == p) cerr << COLOR();
        if (x % E == E - 1) cerr << " ";
      }
      cerr << " u = " << u << endl;
      */
      if (u == QH) break;
      const int c = tape[p];
      assert(!(nxt[u][c] == u && wrt[u][c] == c && mov[u][c] == 0));
      tape[p] = wrt[u][c];
      p += mov[u][c];
      u = nxt[u][c];
    }
    
    int actual = 0;
    for (int e = 0; e < E; ++e) actual |= tape[e] << e;
    if (expected != actual) {
      cerr << "WA " << expected << " " << actual << endl;
      assert(false);
    }
  }
}

int Q1;
int decrR[E], decrL[E], decrRR[E], decrLL[E];
int cmpR[E][E + 1][2][2], cmpL[E][E + 1][2];
int copR[2][E + E][E + 1][2], copL[2][E + E][E + 1];
int agg0, agg1[2], agg2[2][2];
int pocL[2][2][E][E + 1][2], pocR[2][2][E][E + 1], pocLL[2][E];
int incrR[E], incrL[E];

int main() {
  freopen("out.txt","w",stdout);
  P0 = E - 2;
  Q0 = U++;
  Q1 = U++;
  for (int e = 0; e < E; ++e) decrR[e] = U++;
  for (int e = 0; e < E; ++e) decrL[e] = U++;
  for (int e = 0; e < E; ++e) decrRR[e] = U++;
  for (int e = 0; e < E; ++e) decrLL[e] = U++;
  for (int e = 0; e < E; ++e) for (int f = 0; f <= E; ++f) for (int r = 0; r < 2; ++r) for (int k = 0; k < 2; ++k) cmpR[e][f][r][k] = U++;
  for (int e = 0; e < E; ++e) for (int f = 0; f <= E; ++f) for (int r = 0; r < 2; ++r) cmpL[e][f][r] = U++;
  for (int r = 0; r < 2; ++r) for (int e = 0; e < E + E; ++e) for (int f = 0; f <= E; ++f) for (int v = 0; v < 2; ++v) copR[r][e][f][v] = U++;
  for (int r = 0; r < 2; ++r) for (int e = 0; e < E + E; ++e) for (int f = 0; f <= E; ++f) copL[r][e][f] = U++;
  agg0 = U++;
  for (int r = 0; r < 2; ++r) agg1[r] = U++;
  for (int l = 0; l < 2; ++l) for (int r = 0; r < 2; ++r) agg2[l][r] = U++;
  for (int l = 0; l < 2; ++l) for (int r = 0; r < 2; ++r) for (int e = 0; e < E; ++e) for (int f = 0; f <= E; ++f) for (int v = 0; v < 2; ++v) pocL[l][r][e][f][v] = U++;
  for (int l = 0; l < 2; ++l) for (int r = 0; r < 2; ++r) for (int e = 0; e < E; ++e) for (int f = 0; f <= E; ++f) pocR[l][r][e][f] = U++;
  for (int r = 0; r < 2; ++r) for (int e = 0; e < E; ++e) pocLL[r][e] = U++;
  for (int e = 0; e < E; ++e) incrR[e] = U++;
  for (int e = 0; e < E; ++e) incrL[e] = U++;
  QH = U++;
#ifdef LOCAL
cerr<<"U = "<<U<<endl;
cerr<<"decrLL = ";pv(decrLL,decrLL+E);
cerr<<"agg0 = "<<agg0<<endl;
for(int r=0;r<2;++r){cerr<<"pocLL["<<r<<"] = ";pv(pocLL[r],pocLL[r]+E);}
cerr<<"incrR = ";pv(incrR,incrR+E);
cerr<<"incrL = ";pv(incrL,incrL+E);
#endif
  for (int u = 0; u < U; ++u) for (int c = 0; c < 2; ++c) { nxt[u][c] = u; wrt[u][c] = c; mov[u][c] = 0; }
  
  nxt[Q0][0] = Q1; wrt[Q0][0] = 1; mov[Q0][0] = +1;
  nxt[Q1][0] = decrR[0]; mov[Q1][0] = +1;
  for (int e = 0; e < E; ++e) {
    const int u = decrR[e];
    if (e == E - 1) { nxt[u][0] = decrLL[e]; } else { nxt[u][0] = decrR[e + 1]; mov[u][0] = +1; }
    if (e == 0) { nxt[u][1] = decrRR[0]; wrt[u][1] = 0; } else { nxt[u][1] = decrL[e - 1]; wrt[u][1] = 0; mov[u][1] = -1; }
  }
  for (int e = 0; e < E; ++e) {
    const int u = decrL[e];
    if (e == 0) { nxt[u][0] = decrRR[0]; wrt[u][0] = 1; } else { nxt[u][0] = decrL[e - 1]; wrt[u][0] = 1; mov[u][0] = -1; }
  }
  for (int e = 0; e < E; ++e) for (int c = 0; c < 2; ++c) {
    const int u = decrRR[e];
    if (e == E - 1) { nxt[u][c] = cmpR[0][0][0][0]; mov[u][c] = +1; } else { nxt[u][c] = decrRR[e + 1]; mov[u][c] = +1; }
  }
  for (int e = 0; e < E; ++e) for (int c = 0; c < 2; ++c) {
    const int u = decrLL[e];
    if (e == 0) { nxt[u][c] = agg0; mov[u][c] = -1; } else { nxt[u][c] = decrLL[e - 1]; mov[u][c] = -1; }
  }
  for (int e = 0; e < E; ++e) for (int f = 0; f <= E; ++f) for (int r = 0; r < 2; ++r) for (int k = 0; k < 2; ++k) for (int c = 0; c < 2; ++c) {
    const int u = cmpR[e][f][r][k];
    if (f == E) { nxt[u][c] = cmpL[e][f][(k != c) ? (k < c) : r]; } else { nxt[u][c] = cmpR[e][f + 1][r][(f == 0) ? c : k]; mov[u][c] = +1; }
  }
  for (int e = 0; e < E; ++e) for (int f = 0; f <= E; ++f) for (int r = 0; r < 2; ++r) for (int c = 0; c < 2; ++c) {
    const int u = cmpL[e][f][r];
    if (f == 0) { if (e < E - 1) { nxt[u][c] = cmpR[e + 1][0][r][0]; mov[u][c] = +1; } } else { nxt[u][c] = cmpL[e][f - 1][r]; mov[u][c] = -1; }
  }
  for (int r = 0; r < 2; ++r) for (int c = 0; c < 2; ++c) {
    const int u = cmpL[E - 1][0][r];
    nxt[u][c] = copR[r][E + E - 1][0][0];
  }
  for (int r = 0; r < 2; ++r) for (int e = 0; e < E + E; ++e) for (int f = 0; f <= E; ++f) for (int v = 0; v < 2; ++v) for (int c = 0; c < 2; ++c) {
    const int u = copR[r][e][f][v];
    if (f == E) { nxt[u][c] = copL[r][e][f]; wrt[u][c] = v; } else { nxt[u][c] = copR[r][e][f + 1][(f == 0) ? c : v]; wrt[u][c] = 0; mov[u][c] = +1; }
  }
  for (int r = 0; r < 2; ++r) for (int e = 0; e < E + E; ++e) for (int f = 0; f <= E; ++f) for (int c = 0; c < 2; ++c) {
    const int u = copL[r][e][f];
    if (f == 0) { if (e > 0) { nxt[u][c] = copR[r][e - 1][0][0]; mov[u][c] = -1; } } else { nxt[u][c] = copL[r][e][f - 1]; mov[u][c] = -1; }
  }
  for (int r = 0; r < 2; ++r) {
    const int u = copL[r][0][E - 1];
    nxt[u][0] = decrR[0]; wrt[u][0] = r; mov[u][0] = +1;
  }
  for (int c = 0; c < 2; ++c) {
    const int u = agg0;
    nxt[u][c] = agg1[c]; mov[u][c] = -1;
  }
  for (int r = 0; r < 2; ++r) for (int c = 0; c < 2; ++c) {
    const int u = agg1[r];
    nxt[u][c] = agg2[c][r]; mov[u][c] = +1;
  }
  for (int l = 0; l < 2; ++l) for (int r = 0; r < 2; ++r) for (int c = 0; c < 2; ++c) {
    const int u = agg2[l][r];
    nxt[u][c] = pocL[l][r][0][E][0]; mov[u][c] = +1;
  }
  for (int l = 0; l < 2; ++l) for (int r = 0; r < 2; ++r) for (int e = 0; e < E; ++e) for (int f = 0; f <= E; ++f) for (int v = 0; v < 2; ++v) for (int c = 0; c < 2; ++c) {
    const int u = pocL[l][r][e][f][v];
    if (f == 0) { nxt[u][c] = pocR[l][r][e][f]; wrt[u][c] = v; } else { nxt[u][c] = pocL[l][r][e][f - 1][(f == E) ? c : v]; mov[u][c] = -1; }
  }
  for (int l = 0; l < 2; ++l) for (int r = 0; r < 2; ++r) for (int e = 0; e < E; ++e) for (int f = 0; f <= E; ++f) for (int c = 0; c < 2; ++c) {
    const int u = pocR[l][r][e][f];
    if (f == E) { if (e < E - 1) { nxt[u][c] = pocL[l][r][e + 1][E][0]; mov[u][c] = +1; } } else { nxt[u][c] = pocR[l][r][e][f + 1]; mov[u][c] = +1; }
  }
  for (int l = 0; l < 2; ++l) for (int r = 0; r < 2; ++r) for (int v = 0; v < 2; ++v) for (int c = 0; c < 2; ++c) {
    const int u = pocR[l][r][E - 1][0];
    nxt[u][c] = l ? QH : pocLL[r][E - 1];
    mov[u][c] = 0;
  }
  for (int r = 0; r < 2; ++r) for (int e = 0; e < E; ++e) for (int c = 0; c < 2; ++c) {
    const int u = pocLL[r][e];
    if (e == 0) {
      if (r) {
        nxt[u][c] = incrR[0];
      } else {
        nxt[u][c] = agg0; mov[u][c] = -1;
      }
    } else { nxt[u][c] = pocLL[r][e - 1]; mov[u][c] = -1; }
  }
  for (int e = 0; e < E; ++e) {
    const int u = incrR[e];
    if (e == 0) { nxt[u][0] = agg0; wrt[u][0] = 1; mov[u][0] = -1; } else { nxt[u][0] = incrL[e - 1]; wrt[u][0] = 1; mov[u][0] = -1; }
    if (e == E - 1) {} else { nxt[u][1] = incrR[e + 1]; mov[u][1] = +1; }
  }
  for (int e = 0; e < E; ++e) {
    const int u = incrL[e];
    if (e == 0) { nxt[u][1] = agg0; wrt[u][1] = 0; mov[u][1] = -1; } else { nxt[u][1] = incrL[e - 1]; wrt[u][1] = 0; mov[u][1] = -1; }
  }
  
#ifdef LOCAL
  judge();
#endif
  
  printf("%d\n", U);
  for (int u = 0; u < U; ++u) {
    for (int c = 0; c < 2; ++c) {
      if (c) printf(" ");
      printf("%d %d %d", nxt[u][c], wrt[u][c], mov[u][c]);
    }
    puts("");
  }
  printf("%d %d %d\n", Q0, QH, P0);
  return 0;
}
