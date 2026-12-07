/*
第 28 题 · 海底高铁
来源：洛谷 P3406。
https://www.luogu.com.cn/problem/P3406
题面改述，沿用原题样例。

【题目描述】
N 个城市按 1 到 N 的顺序排成一列。
第 i 段铁路连接城市 i 和 i+1，共有 N-1 段铁路，可以双向乘坐。
每经过一段铁路，都需要为这一段单独付费。

第 i 段铁路有两种付费方式：
1. 买纸质单程票，每乘坐一次花 Ai 元。
2. 花 Ci 元购买该段铁路的 IC 卡，此后每乘坐一次花 Bi 元。
   Bi < Ai，工本费 Ci 不退还，也不能抵扣乘车费用。
   每张卡只能用于对应的一段铁路，可以在出发前购买。

你将按照 P1、P2、……、PM 的顺序访问城市，从 P1 出发，
依次前往 P2、P3，直到 PM。一个城市可能被多次访问，
相邻两次访问的城市不同，两座城市之间沿铁路直接行驶。
求完成全部行程的最低总费用，包含买卡和乘车费用。

【输入格式】
第一行两个整数 N、M。
第二行 M 个整数，表示依次访问的城市编号。
接下来 N-1 行，第 i 行三个整数 Ai、Bi、Ci，
表示第 i 段铁路的纸质票价、持卡单次票价和购卡费用。

【输出格式】
输出一个整数，表示最低总费用。

【数据范围】
M, N <= 100000，Ai, Bi, Ci <= 100000，Bi < Ai。
1 <= Pi <= N，相邻两个 Pi 不同。

【原题样例输入】
9 10
3 1 4 1 5 9 2 6 5 3
200 100 50
300 299 100
500 200 500
345 234 123
100 50 100
600 100 1
450 400 80
2 1 10

【原题样例输出】
6394

【练习安排】
先独立想题。参考实现时间 20 至 30 分钟，从开始写代码计起。
约 8 分钟时先编译运行一个小输入，检查基础功能。
小输入为：
2 2
1 2
10 3 5
预期输出为 8。
*/

#include <iostream>
#include <vector>
using namespace std;

long long max(int a , int b){
    long long res = 0;
    if(a > b){
        res = a;
    }
    else res = b;
    return res;
}

long long min(int a , int b){
    long long res = 0;
    if(a < b){
        res = a;
    }
    else res = b;
    return res;
}

int main() {
    int n , m;
    cin >> n >> m;
    vector<int> arr(n,0);
    vector<int> cnt(n,0);
    int start , end;
    long long temp1,temp2;
    for (int i = 0; i < m ; i++)
    {
        cin >> temp2;
        if(i == 0){
            temp1 = temp2;
            continue;
        }
        end = max(temp1,temp2);
        start = min(temp1,temp2);
        arr[start]++;
        if(end != n )arr[end]--;
        temp1 = temp2;
    }
    long long ai,bi,ci;
    long long res = 0;
    for (int i = 1 ; i <= n - 1; i++){ //只遍历到最后的车站
        cin >> ai >> bi >> ci;
        cnt[i] = cnt[i-1] + arr[i];
        temp1 = ai * cnt[i];
        temp2 = ci + bi * cnt[i];
        res += min(temp1,temp2);
    }
    cout << res;
    
    return 0;
}
