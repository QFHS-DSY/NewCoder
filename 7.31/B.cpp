#include <bits/stdc++.h>
#define endl '\n'
#define fi first
#define se second
#define PII pair<int, int>
#define INF 0x3f3f3f3f
#define LLINF 0x3f3f3f3f3f3f3f3fLL
// #define int long long
using namespace std;
using ll=long long;
using ld=long double;

const ll MOD=998244353,INV2=(MOD+1)/2,EPS=0;

template<class T, class S> bool equal(T x, S y) {
    return x == y;
}

template<class T> int sign(T x) {
    return (x > 0) - (x < 0);
}

template<class T> struct Point { // 在C++17下使用 emplace_back 绑定可能会导致CE！
    T x, y;
    Point(T x_ = 0, T y_ = 0) : x(x_), y(y_) {} // 初始化
    template<class U> operator Point<U>() { // 自动类型匹配
        return Point<U>(U(x), U(y));
    }
    Point &operator+=(Point p) & { return x += p.x, y += p.y, *this; }
    Point &operator+=(T t) & { return x += t, y += t, *this; }
    Point &operator-=(Point p) & { return x -= p.x, y -= p.y, *this; }
    Point &operator-=(T t) & { return x -= t, y -= t, *this; }
    Point &operator*=(T t) & { return x *= t, y *= t, *this; }
    Point &operator/=(T t) & { return x /= t, y /= t, *this; }
    Point operator-() const { return Point(-x, -y); }
    friend Point operator+(Point a, Point b) { return a += b; }
    friend Point operator+(Point a, T b) { return a += b; }
    friend Point operator-(Point a, Point b) { return a -= b; }
    friend Point operator-(Point a, T b) { return a -= b; }
    friend Point operator*(Point a, T b) { return a *= b; }
    friend Point operator*(T a, Point b) { return b *= a; }
    friend Point operator/(Point a, T b) { return a /= b; }
    friend bool operator<(Point a, Point b) {
        return equal(a.x, b.x) ? a.y < b.y - EPS : a.x < b.x - EPS;
    }
    friend bool operator>(Point a, Point b) { return b < a; }
    friend bool operator==(Point a, Point b) { return !(a < b) && !(b < a); }
    friend bool operator!=(Point a, Point b) { return a < b || b < a; }
    friend auto &operator>>(istream &is, Point &p) {
        return is >> p.x >> p.y;
    }
    friend auto &operator<<(ostream &os, Point p) {
        return os << "(" << p.x << ", " << p.y << ")";
    }
};

template<class T> T cross(Point<T> a, Point<T> b) { // 叉乘
    return a.x * b.y - a.y * b.x;
}
template<class T> T cross(Point<T> p1, Point<T> p2, Point<T> p0) { // 叉乘 (p1 - p0) x (p2 - p0)
    return cross(p1 - p0, p2 - p0);
}

template<class T> vector<Point<T>> staticConvexHull(vector<Point<T>> A, int flag = 1) {
    sort(A.begin(), A.end());
    A.erase(unique(A.begin(), A.end()), A.end());
    int n = A.size();
    if (n <= 2) return A;

    vector<Point<T>> ans(n * 2);
    int now = -1;
    for (int i = 0; i < n; i++) {
        while (now > 0 && (flag ? sign(cross(A[i], ans[now], ans[now - 1])) <= 0
                                : sign(cross(A[i], ans[now], ans[now - 1])) < 0)) now--;
        ans[++now] = A[i];
    }
    int pre = now;
    for (int i = n - 2; i >= 0; i--) {
        while (now > pre && (flag ? sign(cross(A[i], ans[now], ans[now - 1])) <= 0
                                  : sign(cross(A[i], ans[now], ans[now - 1])) < 0)) now--;
        ans[++now] = A[i];
    }
    ans.resize(now);
    return ans;
}

template<class T> ll area(vector<Point<T>> p) {
    ll ans=0;
    int n=p.size();
    for (int i=0;i<n;i++) (ans+=cross(p[i],p[(i + 1)%n])+MOD)%=MOD;
    return ans;
}

template<class T> ll onPolygonGrid(vector<Point<T>> p) { // 多边形上
    ll ans = 0;
    int n = p.size();
    for (int i = 0; i < n; i++) {
        auto a = p[i], b = p[(i + 1) % n];
        ans += gcd(llabs(a.x - b.x), llabs(a.y - b.y));
    }
    return ans;
}
template<class T> ll inPolygonGrid(vector<Point<T>> p) { // 多边形内
    int n = p.size(), ans = 0;
    for (int i = 0; i < n; i++) {
        auto a = p[i], b = p[(i + 1) % n], c = p[(i + 2) % n];
        ans += b.y * (a.x - c.x);
    }
    ans = abs(ans);
    return (ans - onPolygonGrid(p)) / 2 + 1;
}

template<class T> ll PolygonGrid(vector<Point<T>> p) { // 多边形内
    int n = p.size(), ans = 0;
    for (int i = 0; i < n; i++) {
        auto a = p[i], b = p[(i + 1) % n], c = p[(i + 2) % n];
        ans += b.y * (a.x - c.x);
    }
    return ans;
}

template<class T> void normConvex(vector<Point<T>> &p) {
    if (p.size() <= 1) return;
    ll s = 0;
    for (int i = 0, n = p.size(); i < n; i++) s += cross(p[i], p[(i + 1) % n]);
    if (s < 0) reverse(p.begin(), p.end());
    int pos = 0;
    for (int i = 1; i < (int)p.size(); i++) {
        if (p[i].y < p[pos].y || (p[i].y == p[pos].y && p[i].x < p[pos].x)) pos = i;
    }
    rotate(p.begin(), p.begin() + pos, p.end());
}

template<class T> vector<Point<T>> mincowski(vector<Point<T>> P1, vector<Point<T>> P2) {
    normConvex(P1), normConvex(P2);
    int n = P1.size(), m = P2.size();
    vector<Point<T>> V1(n), V2(m);
    for (int i = 0; i < n; i++) V1[i] = P1[(i + 1) % n] - P1[i];
    for (int i = 0; i < m; i++) V2[i] = P2[(i + 1) % m] - P2[i];

    vector<Point<T>> ans = {P1.front() + P2.front()};
    int i = 0, j = 0;
    while (i < n && j < m) {
        Point<T> val = sign(cross(V1[i], V2[j])) > 0 ? V1[i++] : V2[j++];
        ans.push_back(ans.back() + val);
    }
    while (i < n) ans.push_back(ans.back() + V1[i++]);
    while (j < m) ans.push_back(ans.back() + V2[j++]);
    ans.pop_back();
    return ans;
}

ll mod(ll x) {return x%MOD<0 ? x%MOD+MOD : x%MOD;}

signed main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n,m,q;cin>>n>>m>>q;
    using P=Point<ll>;
    vector<P> a(n),b(m);
    for (auto &p : a) cin>>p;
    for (auto &p : b) cin>>p;
    a=staticConvexHull(a),b=staticConvexHull(b);

    vector<P> c=a;
    for (auto &p : c) p=-p;
    vector<P> bc=mincowski(b,c);
    ll sbc=mod(area(bc));
    ll cbc=onPolygonGrid(bc);

    while (q--) {
        ll k,ans;cin>>k;
        k%=MOD;
        ans=mod((mod(sbc*k%MOD*k%MOD+2)+mod(k*cbc))*INV2);
        cout<<ans<<endl;
    }
    return 0;
}
