// prefix: maxPQ
// description: 大根堆：每次弹出最大的那个（priority_queue 默认就是大根堆）。用法：pq.push(x); pq.top() 是最大值; pq.pop()
// scope: local
// ==== snippet ====
priority_queue<${1:int}> ${2:pq};$0
// ==== test ====
void solve() {
   SNIPPET
   for (int x : {3, 1, 2}) {
      pq.push(x);
   }
   assert(pq.top() == 3);
   pq.pop();
   assert(pq.top() == 2);

   return;
}
