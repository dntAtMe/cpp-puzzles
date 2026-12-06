# C++ for algorithm puzzles — cheatsheet

C++20, assumes `#include "common.hpp"` (all std headers + `using namespace std; using ll = long long;`).
Full reference: `Space k` on a word in Neovim opens it in Zeal (offline cppreference).

---

## Containers

### vector — dynamic array (default choice)
```cpp
vector<int> v;                 // empty
vector<int> v(n);              // n zeros
vector<int> v(n, -1);          // n copies of -1
vector<vector<int>> g(r, vector<int>(c, 0));   // 2D grid r x c
v.push_back(x); v.emplace_back(x);   // O(1) amortized
v.pop_back();  v.back();  v.front();
v.size();  v.empty();  v.clear();
v.resize(n);  v.reserve(n);          // reserve avoids reallocations
v.insert(v.begin() + i, x);          // O(n)
v.erase(v.begin() + i);              // O(n)
v.assign(n, 0);                      // reset to n zeros
```

### string
```cpp
string s = "abc";  s += 'd';  s += "ef";  s.push_back('g');
s.substr(pos, len);            // copy! O(len)
s.find("ab");                  // index or string::npos
s.find('x', start);  s.rfind('x');
s.starts_with("ab"); s.ends_with("yz");   // C++20
to_string(42);  stoi("42");  stoll("123456789012");
s[i] - 'a'                     // char -> 0..25
char('a' + k)                  // 0..25 -> char
isdigit(c) isalpha(c) isalnum(c) islower(c) toupper(c) tolower(c)
reverse(s.begin(), s.end());
string(n, '.')                 // n dots
string_view sv = s;            // non-owning slice, cheap substr: sv.substr(i, k)
```
Split by spaces: `stringstream ss(s); string w; while (ss >> w) {...}`

### unordered_map / unordered_set — hash, O(1) average
```cpp
unordered_map<string, int> cnt;
cnt[key]++;                    // creates key with 0 if missing
cnt.count(key)                 // 0 or 1 (C++20: cnt.contains(key))
if (auto it = m.find(k); it != m.end()) use(it->second);
m.erase(k);
for (auto& [k, v] : m) ...     // structured binding
unordered_set<int> seen; seen.insert(x); seen.contains(x);
```
`operator[]` inserts — use `find`/`contains` when you only want to check.
Key `pair<int,int>` needs a hash: easier to encode `(ll)r * COLS + c` or use `map`/`set`.

### map / set — sorted (red-black tree), O(log n)
```cpp
map<int, int> m;   set<int> s;   multiset<int> ms;   // multiset allows duplicates
s.insert(x); s.erase(x);       // multiset: erase(x) removes ALL copies
ms.erase(ms.find(x));          // remove ONE copy
*s.begin()  *s.rbegin()        // min, max
s.lower_bound(x)               // first >= x
s.upper_bound(x)               // first >  x
prev(s.lower_bound(x))         // last < x (check != begin first)
```
Use the member `s.lower_bound(x)`, not `std::lower_bound(s.begin(), ...)` (that one is O(n) on sets).

### deque, stack, queue
```cpp
deque<int> d; d.push_front(x); d.push_back(x); d.pop_front(); d.pop_back(); d[i];
stack<int> st; st.push(x); st.top(); st.pop();
queue<int> q;  q.push(x);  q.front(); q.pop();
```
`pop()` returns void — read `top()`/`front()` first.

### priority_queue — heap
```cpp
priority_queue<int> maxh;                                  // largest on top
priority_queue<int, vector<int>, greater<int>> minh;       // smallest on top
priority_queue<pair<int,int>, vector<pair<int,int>>, greater<>> pq;  // min by .first, then .second
pq.push({d, node}); auto [d, u] = pq.top(); pq.pop();

// custom order: lambda comparator returns true if a should be BELOW b
auto cmp = [](const auto& a, const auto& b) { return a.cost > b.cost; };  // min-heap by cost
priority_queue<Item, vector<Item>, decltype(cmp)> h(cmp);
```

### pair / tuple / array
```cpp
pair<int,int> p{1, 2};  p.first; p.second;  auto [a, b] = p;
tuple<int,int,int> t{1,2,3};  auto [x, y, z] = t;  get<0>(t);
array<int, 26> freq{};   // fixed size, zeroed with {}
```
pairs/tuples compare lexicographically — sorting a `vector<pair>` sorts by first, then second.

### Complexity summary
| | access | search | insert/erase | ordered |
|---|---|---|---|---|
| vector | O(1) | O(n) | O(1) back, O(n) middle | no |
| deque | O(1) | O(n) | O(1) both ends | no |
| unordered_map/set | — | O(1) avg | O(1) avg | no |
| map/set | — | O(log n) | O(log n) | yes |
| priority_queue | O(1) top | — | O(log n) | top only |

---

## Algorithms (`<algorithm>`, `<numeric>`)

```cpp
sort(v.begin(), v.end());                      // ascending, O(n log n)
sort(v.rbegin(), v.rend());                    // descending
sort(v.begin(), v.end(), greater<>());         // descending
sort(v.begin(), v.end(), [](auto& a, auto& b) { return a[1] < b[1]; });  // by 2nd field
stable_sort(...)                               // keeps order of equal elements
ranges::sort(v);                               // C++20, same thing, shorter

reverse(b, e);  max_element(b, e);  min_element(b, e);   // return iterators: *max_element(...)
auto [mn, mx] = ranges::minmax(v);
count(b, e, x);  count_if(b, e, pred);  find(b, e, x);
accumulate(b, e, 0LL);                         // sum — 0LL, not 0, to avoid int overflow
iota(b, e, 0);                                 // fill 0,1,2,...
fill(b, e, x);
unique(b, e)                                   // dedupe SORTED range:
v.erase(unique(v.begin(), v.end()), v.end());
next_permutation(b, e)                         // loop: do {...} while (next_permutation(...)); start sorted
partial_sum(b, e, out);                        // prefix sums
nth_element(b, b + k, e);                      // k-th smallest in O(n) avg, partially orders
gcd(a, b);  lcm(a, b);
swap(a, b);  max({a, b, c});  min({a, b, c});
any_of / all_of / none_of(b, e, pred)
```

### Binary search (on a sorted range)
```cpp
auto it = lower_bound(v.begin(), v.end(), x);   // first >= x
auto it = upper_bound(v.begin(), v.end(), x);   // first >  x
int idx = it - v.begin();
binary_search(v.begin(), v.end(), x);           // bool
int cnt = upper_bound(..., x) - lower_bound(..., x);   // occurrences of x
```

---

## Patterns

### Two pointers / sliding window
```cpp
int l = 0, best = 0;
unordered_map<char, int> win;
for (int r = 0; r < (int)s.size(); ++r) {
    win[s[r]]++;
    while (/* window invalid */ win[s[r]] > 1) { win[s[l]]--; ++l; }
    best = max(best, r - l + 1);
}
```

### Binary search on the answer
```cpp
ll lo = 0, hi = 1e18;                 // find smallest x with ok(x) true (ok is monotonic)
while (lo < hi) {
    ll mid = lo + (hi - lo) / 2;
    if (ok(mid)) hi = mid; else lo = mid + 1;
}
```

### Prefix sums
```cpp
vector<ll> pre(n + 1, 0);
for (int i = 0; i < n; ++i) pre[i + 1] = pre[i] + a[i];
// sum of a[l..r] inclusive = pre[r + 1] - pre[l]
```

### BFS on a grid (shortest path, unweighted)
```cpp
int R = g.size(), C = g[0].size();
vector<vector<int>> dist(R, vector<int>(C, -1));
queue<pair<int,int>> q; q.push({sr, sc}); dist[sr][sc] = 0;
int dr[] = {-1, 0, 1, 0}, dc[] = {0, 1, 0, -1};
while (!q.empty()) {
    auto [r, c] = q.front(); q.pop();
    for (int k = 0; k < 4; ++k) {
        int nr = r + dr[k], nc = c + dc[k];
        if (nr < 0 || nr >= R || nc < 0 || nc >= C) continue;
        if (g[nr][nc] == '#' || dist[nr][nc] != -1) continue;
        dist[nr][nc] = dist[r][c] + 1;
        q.push({nr, nc});
    }
}
```
(`aoc.hpp` has `aoc::DIRS4` / `aoc::DIRS8`.)

### Graph: adjacency list + DFS
```cpp
vector<vector<int>> adj(n);
for (auto& e : edges) { adj[e[0]].push_back(e[1]); adj[e[1]].push_back(e[0]); }
vector<bool> vis(n);
function<void(int)> dfs = [&](int u) {   // recursive lambda: needs function<>, not auto
    vis[u] = true;
    for (int v : adj[u]) if (!vis[v]) dfs(v);
};
dfs(0);
```

### Dijkstra (non-negative weights)
```cpp
vector<vector<pair<int,int>>> adj(n);   // adj[u] = {(v, w)}
vector<ll> dist(n, LLONG_MAX); dist[src] = 0;
priority_queue<pair<ll,int>, vector<pair<ll,int>>, greater<>> pq; pq.push({0, src});
while (!pq.empty()) {
    auto [d, u] = pq.top(); pq.pop();
    if (d > dist[u]) continue;           // stale entry
    for (auto [v, w] : adj[u])
        if (d + w < dist[v]) { dist[v] = d + w; pq.push({dist[v], v}); }
}
```

### Topological sort (Kahn)
```cpp
vector<int> indeg(n), order; queue<int> q;
for (int u = 0; u < n; ++u) for (int v : adj[u]) indeg[v]++;
for (int u = 0; u < n; ++u) if (!indeg[u]) q.push(u);
while (!q.empty()) { int u = q.front(); q.pop(); order.push_back(u);
    for (int v : adj[u]) if (--indeg[v] == 0) q.push(v); }
// order.size() < n  =>  cycle
```

### Union-Find (DSU)
```cpp
struct DSU {
    vector<int> p, sz;
    DSU(int n) : p(n), sz(n, 1) { iota(p.begin(), p.end(), 0); }
    int find(int x) { return p[x] == x ? x : p[x] = find(p[x]); }
    bool unite(int a, int b) {
        a = find(a); b = find(b); if (a == b) return false;
        if (sz[a] < sz[b]) swap(a, b);
        p[b] = a; sz[a] += sz[b]; return true;
    }
};
```

### DP / memoization
```cpp
vector<ll> dp(n + 1, 0); dp[0] = 1;                 // bottom-up
for (int i = 1; i <= n; ++i) dp[i] = dp[i-1] + (i >= 2 ? dp[i-2] : 0);

vector<vector<int>> memo(n, vector<int>(m, -1));    // top-down
function<int(int, int)> go = [&](int i, int j) -> int {
    if (i == n || j == m) return 0;
    int& res = memo[i][j];
    if (res != -1) return res;
    return res = /* ... go(i + 1, j) ... */ 0;
};
```
Arbitrary state keys: `map<tuple<int,int,int>, ll> memo;`

### Backtracking
```cpp
vector<vector<int>> out; vector<int> cur;
function<void(int)> bt = [&](int start) {
    out.push_back(cur);
    for (int i = start; i < n; ++i) { cur.push_back(a[i]); bt(i + 1); cur.pop_back(); }
};
bt(0);
```

### Monotonic stack (next greater element)
```cpp
vector<int> nxt(n, -1); stack<int> st;   // indices, values decreasing
for (int i = 0; i < n; ++i) {
    while (!st.empty() && a[st.top()] < a[i]) { nxt[st.top()] = i; st.pop(); }
    st.push(i);
}
```

---

## Numbers & bits

```cpp
INT_MAX ≈ 2.1e9   LLONG_MAX ≈ 9.2e18   // int overflows past ~2e9 — use ll for sums/products
(ll)a * b                              // cast BEFORE multiplying
const int MOD = 1e9 + 7;  (a + b) % MOD;  ((a % MOD) + MOD) % MOD  // safe negative mod
a / b rounds toward zero; ceil div for positives: (a + b - 1) / b
abs(x) for int, llabs(x) for ll; double: fabs
x & 1          // odd?
x >> k & 1     // k-th bit
x | (1 << k)   // set bit; use 1LL << k beyond 31
x & (x - 1)    // drop lowest set bit; ==0  =>  power of two
popcount((unsigned)x)  countr_zero  countl_zero  bit_width   // <bit>, C++20
for (int mask = 0; mask < (1 << n); ++mask)   // all subsets
```

---

## Modern C++ worth using

```cpp
auto x = ...;                         // type inference
for (auto& x : v)                     // reference — no copy, can modify
for (const auto& [k, v] : m)          // structured bindings
if (auto it = m.find(k); it != m.end())   // init in if
auto cmp = [](int a, int b) { return a > b; };   // lambda; [&] captures by reference
ranges::sort(v); ranges::reverse(v); ranges::count(v, x); ranges::max(v);
for (int i : views::iota(0, n))        // 0..n-1
for (auto x : v | views::reverse)
optional<int> o; if (o) *o;  o.value_or(0);
```

## Gotchas

- `v.size()` is unsigned: `v.size() - 1` when empty is huge. Cast: `(int)v.size() - 1`.
- `vector<bool>` is weird (packed bits); fine for flags, but `auto& b = v[i]` doesn't work.
- `map[key]` inserts missing keys — changes `size()`, and breaks iteration if done inside a loop over the map.
- Erasing while iterating: `it = m.erase(it);` not `m.erase(it); ++it;`.
- Recursion depth: ~10⁴–10⁵ frames is fine, 10⁶ may stack-overflow (Windows default stack 1 MB) — use an explicit stack.
- `abs()` on `ll` with only `<cstdlib>` int overload — use `llabs` or `std::abs` with `<cmath>`.
- Integer division by negatives rounds toward zero: `-7 / 2 == -3`, `-7 % 2 == -1`.
- Comparators must be strict (`<`, never `<=`), or `sort` can crash.

## This repo's helpers

- `check_eq(actual, expected)` / `check(cond)` / `return report();`
- `lc.hpp`: `make_list({1,2,3})`, `to_vector(head)`, `make_tree({3,9,20,null,null,15,7})`, `to_level_order(root)`
- `aoc.hpp`: `aoc::lines(in)`, `aoc::blocks(in)`, `aoc::split(s, ",")`, `aoc::ints(s)`, `aoc::grid(in)`, `aoc::DIRS4/DIRS8`
