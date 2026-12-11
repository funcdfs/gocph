// prefix: sparseTable
// description: ST 表：数组建好以后不再改动，O(1) 查任意一段的最大值、最小值或 gcd（op 要满足「重复算不影响结果」）。用法：SparseTable st(a, [](int64 x, int64 y) { return max(x, y); }); st.query(l, r) 是 [l, r) 的结果（要求 l < r）
// scope: global
// ==== snippet ====
template <class T, class F>
struct SparseTable {
   int n = 0;
   vector<vector<T>> mat;   // mat[j][i]：从 i 开始 2^j 个数的结果
   F op;

   SparseTable(const vector<T> &a, const F &f) : op(f) {
      n = int(a.size());
      int lg = int(bit_width(unsigned(max(n, 1))));
      mat.resize(lg);
      mat[0] = a;
      for (int j = 1; j < lg; j++) {
         mat[j].resize(n - (1 << j) + 1);
         for (int i = 0; i + (1 << j) <= n; i++) {
            mat[j][i] = op(mat[j - 1][i], mat[j - 1][i + (1 << (j - 1))]);
         }
      }
   }
   T query(int l, int r) const {   // [l, r)，要求 l < r
      int k = int(bit_width(unsigned(r - l))) - 1;
      return op(mat[k][l], mat[k][r - (1 << k)]);
   }
};
$0
// ==== test ====
void solve() {
   vector<int64> a = {5, 2, 8, 1, 9, 3, 7, 4, 6, 12, 18};
   int n = int(a.size());
   SparseTable mx(a, [](int64 x, int64 y) { return max(x, y); });
   SparseTable g(a, [](int64 x, int64 y) { return gcd(x, y); });
   for (int l = 0; l < n; l++) {
      for (int r = l + 1; r <= n; r++) {
         assert(mx.query(l, r) == *max_element(a.begin() + l, a.begin() + r));
         int64 want = 0;
         for (int i = l; i < r; i++) {
            want = gcd(want, a[i]);
         }
         assert(g.query(l, r) == want);
      }
   }

   return;
}
