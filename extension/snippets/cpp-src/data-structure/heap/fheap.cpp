// prefix: fheap
// description: 什么都能装、还能删任意元素的堆：元素类型和「谁排前面」由你定，erase 是懒删除。用法：FHeap<int, greater<int>> h; h.push(x); h.erase(x) 删一个 x（必须在堆里）; h.top(); h.pop(); h.size()
// scope: global
// ==== snippet ====
// Cmp 同 priority_queue：默认 less<T> 堆顶最大，greater<T> 堆顶最小；lambda 用 FHeap<T, decltype(cmp)> h(cmp);
template <class T, class Cmp = less<T>>
struct FHeap {
   priority_queue<T, vector<T>, Cmp> q, del;   // del：等着被删的元素

   FHeap() {}
   FHeap(const Cmp &cmp) : q(cmp), del(cmp) {}
   void push(const T &x) { q.push(x); }
   void erase(const T &x) { del.push(x); }   // x 必须在堆里
   void clean() {
      while (!del.empty() && q.top() == del.top()) {
         q.pop();
         del.pop();
      }

      return;
   }
   T top() {
      clean();
      return q.top();
   }
   void pop() {
      clean();
      q.pop();

      return;
   }
   int size() { return int(q.size() - del.size()); }
   bool empty() { return size() == 0; }
};
$0
// ==== test ====
void solve() {
   FHeap<int, greater<int>> h;
   for (int x : {5, 1, 4, 2, 3, 2}) {
      h.push(x);
   }
   h.erase(1);
   h.erase(2);
   assert(h.size() == 4 && h.top() == 2);
   h.pop();
   h.erase(4);
   assert(h.top() == 3);
   h.pop();
   assert(h.top() == 5 && h.size() == 1);
   h.pop();
   assert(h.empty());

   auto cmp = [](const pair<int, int> &a, const pair<int, int> &b) { return a.second < b.second; };
   FHeap<pair<int, int>, decltype(cmp)> g(cmp);
   g.push({1, 10});
   g.push({2, 30});
   g.push({3, 20});
   g.erase({2, 30});
   assert(g.top().first == 3);

   return;
}
