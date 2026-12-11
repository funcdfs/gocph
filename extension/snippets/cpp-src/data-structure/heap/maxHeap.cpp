// prefix: maxHeap
// description: 最大堆：每次都吐出当前最大的那个。用法：pq.push(x); pq.top() 看最大值; pq.pop() 删掉它
// scope: local
// ==== snippet ====
priority_queue<${2:int}> ${1:pq};$0
// ==== test ====
void solve() {
   SNIPPET
   for (int x : {5, 1, 4, 2, 3}) {
      pq.push(x);
   }
   vector<int> out;
   while (!pq.empty()) {
      out.push_back(pq.top());
      pq.pop();
   }
   assert((out == vector<int>{5, 4, 3, 2, 1}));

   return;
}
