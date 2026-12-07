/*
第 26 题 · 恰好覆盖一次
来源：自编练习。

【题目描述】
有 N 个位置，从 1 到 N 编号。给出 M 个闭区间，每个区间覆盖
从 L 到 R 的所有整数位置，包含 L 和 R。两个区间即使端点相同，
也各算一次覆盖。
求恰好被一个区间覆盖的位置有多少个。

【输入格式】
第一行两个整数 N 和 M。
接下来 M 行，每行两个整数 L 和 R，表示一个区间。

【输出格式】
输出一个整数，表示恰好被一个区间覆盖的位置数。

【数据范围】
1 <= N, M <= 200000
1 <= L <= R <= N

【样例输入】
5 3
2 4
1 3
4 5

【样例输出】
2

【练习安排】
参考实现时间 10 至 15 分钟，从开始写代码计起。
约 5 分钟时先编译运行小样例。令 M = 1，只保留第一条区间，
预期输出 3。然后用完整样例检查。
*/

#include <iostream>
#include <vector>
using namespace std;

int main() {
    int n,m;
    cin >> n >> m;
    vector<int> arr(n+1,0);
    vector<int> sub(n+1,0);
    int start,end;
    for(int i = 1 ; i <= m ; i++){
        cin >> start >> end;
        sub[start] ++;
        if(end != n) sub[end+1]--;
    }
    int cnt = 0;
    for(int i = 1 ; i <= n; i++){
        arr[i] = arr[i-1] + sub[i];
        if(arr[i] == 1) cnt++;
    }
    cout << cnt;

    return 0;
}
