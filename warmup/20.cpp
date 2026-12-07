/*
第 20 题 · 工具借还与检修
来源：自编模拟题。

【题目描述】
活动室有 n 名成员和 m 件工具。成员编号为 1 到 n，工具编号为 1 到 m。
每名成员同一时间最多借一件工具。每件工具处于可借、借出、待检修三种状态之一。
开始时，所有成员都没有借工具，所有工具都可借，每件工具自上次检修以来的
成功归还次数都记为 0。首次检修前也从 0 开始累计。

按输入顺序执行 q 条操作。所有工具共用同一个检修阈值 k。

1. BORROW u x
   成员 u 借工具 x。只有 u 当前没有借任何工具且 x 可借，才成功。
   成功后，x 由 u 持有，成功归还次数不变。

2. RETURN u x
   成员 u 归还工具 x。只有 x 当前确实由 u 持有，才成功。
   成功后，u 不再持有工具，x 的成功归还次数加 1。
   如果次数达到 k，x 进入待检修状态，否则 x 恢复可借。

3. REPAIR x
   检修工具 x。只有 x 当前待检修，才成功。
   成功后，x 恢复可借，成功归还次数清零。

失败操作计入失败总数，成员、工具状态和成功归还次数保持原样，
然后继续执行下一条操作。

【输入格式】
第一行输入四个整数 n、m、q、k，依次表示成员数、工具数、操作数和检修阈值。
接下来 q 行，每行为上述三种操作之一。成员和工具编号保证在各自的范围内。

【输出格式】
第一行输出失败操作的总数。
接下来按工具编号从小到大输出 m 行。每行按工具最终状态使用以下格式之一。
  AVAILABLE c       工具可借，成功归还次数为 c
  BORROWED u c      工具由成员 u 持有，成功归还次数为 c
  MAINTENANCE c     工具待检修，成功归还次数为 c

【数据范围】
1 <= n, m, q, k <= 100000。

【样例输入 1】
3 2 12 2
BORROW 1 1
BORROW 1 2
BORROW 2 1
RETURN 2 1
RETURN 1 1
BORROW 2 1
RETURN 2 1
BORROW 3 1
REPAIR 1
REPAIR 1
BORROW 3 1
BORROW 2 2

【样例输出 1】
5
BORROWED 3 0
BORROWED 2 0

【样例输入 2】
2 3 8 1
BORROW 1 2
RETURN 1 2
REPAIR 2
BORROW 2 2
RETURN 2 2
BORROW 1 1
REPAIR 1
RETURN 2 3

【样例输出 2】
2
BORROWED 1 0
MAINTENANCE 1
AVAILABLE 0

【练习安排】
独立实现参考时长为 30 至 45 分钟，从确认思路后开始写代码计起。
中途检查点约在开始写代码后 15 分钟。此时应能编译并跑通借用和归还的基本流程。
可先用样例 1 的前五条操作自测，把首行的 q 改为 5。再继续写检修规则。
*/

#include <iostream>
#include <string>
#include <vector>
#include <unordered_map>
using namespace std;

unordered_map<int,int> member,tool;
vector<int> broke,cnt;
int fal = 0;
void borrow(int mem,int tol,int k){ // 当mem tol 都没有指向，且tol没有坏的时候
   if(member[mem] == 0 && tool[tol] == 0 && broke[tol] != k){
      member[mem] = tol; //互相指向
      tool[tol] = mem;
   }
   else fal++; //否则失败
}

void returntool(int mem,int tol,int k){ 
   if(member[mem] == tol){
      broke[tol]++;
      cnt[tol]++;
      member[mem] = 0;
      tool[tol] = 0;
   }
   else fal++;
}

void repair(int tol,int k){//仅仅当工具完全坏掉时并且没有主任时，允许修改
   if(broke[tol] == k && tool[tol] == 0){
      broke[tol] = 0;
      cnt[tol] = 0;
   }
   else fal++;
}

int main() {
   //n人，m工具，op操作总数，k是broke上限
   int n,m,op,k;
   cin >> n >> m >> op >> k;
   broke.resize(m+1);
   cnt.resize(m+1);
   int mem,tol;//临时值
   string action;
   for(int i = 0 ; i < op ; i++){
      cin >> action;
      if(action == "BORROW"){
         cin >>  mem >> tol;
         borrow(mem,tol,k);

      }
      else if(action == "RETURN"){
         cin >> mem >> tol;
         returntool(mem,tol,k);
      }
      else if(action == "REPAIR"){
         cin >> tol;
         repair(tol,k);
      }
   }
   cout<< fal << endl; //输出错误数
   for(int i = 1 ; i <= m ; i++){ //工具从1开始数
      if(tool[i] == 0 && broke[i] != k ){ //工具无主，且没有坏的时候
         cout << "AVAILABLE" << ' ' <<cnt[i] << endl;
      }
      else if (broke[i] != k ){ // 工具没有坏的时候，并且有主
         cout << "BORROWED" << ' ' << tool[i] << ' ' << cnt[i] << endl;
      }
      else{//工具坏的时候
         cout << "MAINTENANCE" << ' ' << cnt[i] << endl;
      }
   }

    return 0;
}
