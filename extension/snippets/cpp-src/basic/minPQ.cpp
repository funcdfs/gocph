// prefix: minPQ
// description: 小根堆：每次弹出最小的那个。用法：pq.push(x); pq.top() 是最小值; pq.pop()
// scope: local
// ==== snippet ====
priority_queue<${1:int}, vector<${1:int}>, greater<${1:int}>> ${2:pq};$0
// ==== test ====
void solve() {
   SNIPPET
   for (int x : {3, 1, 2}) {
      pq.push(x);
   }
   assert(pq.top() == 1);
   pq.pop();
   assert(pq.top() == 2);

   return;
}
