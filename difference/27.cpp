/*
第 27 题 · Karen and Coffee
来源：Codeforces Round 419 (Div. 2) B，洛谷 CF816B。
https://codeforces.com/problemset/problem/816/B
https://www.luogu.com.cn/problem/CF816B
中文题面改述，沿用两组原题样例。

【题目描述】
Karen 有 n 份咖啡配方。每份配方推荐一个温度区间 [l, r]，
两个端点都算在区间内。一个整数温度被至少 k 份配方推荐时，
就符合她的要求。
她会询问 q 次。每次给出一个闭区间 [a, b]，
请回答其中有多少个整数温度符合要求。

【输入格式】
第一行是三个整数 n、k、q。
接下来 n 行，每行两个整数 l、r，表示一份配方的推荐区间。
再接下来 q 行，每行两个整数 a、b，表示一次询问的区间。

【输出格式】
按询问顺序输出 q 行，每行一个整数，表示该次询问的答案。

【数据范围】
1 <= k <= n <= 200000，1 <= q <= 200000。
1 <= l <= r <= 200000，1 <= a <= b <= 200000。
原题时限 2.5 秒，内存限制 512 MB。

【原题样例 1 输入】
3 2 4
91 94
92 97
97 99
92 94
93 97
95 96
90 100

【原题样例 1 输出】
3
3
0
4

【原题样例 2 输入】
2 1 1
1 1
200000 200000
90 100

【原题样例 2 输出】
0

【练习安排】
先独立想题。参考实现时间 15 至 25 分钟，从开始写代码计起。
约 8 分钟时先编译运行一个小输入。保留样例 1 的三份配方，
令 q = 1，只保留第一个询问 92 94，预期输出 3。
*/

#include <iostream>
#include <vector>
using namespace std;

int main() {
//实现满足数数组
    vector<int> enough(200001,0);
    vector<int> arr(200001,0);
    int n,k,q;
    cin >> n >> k >> q;
    int start,end;
    for(int i = 1 ; i <= n ; i++){
        cin >> start >> end;
        arr[start] ++;
        if(end < 200000)arr[end+1] --;
    }
    int cnt = 0;
    for(int i = 1; i <= 200000 ; i++){
        cnt += arr[i];
        if(cnt >= k) enough[i] = enough[i-1] + 1;
        else enough[i] = enough[i-1];
    }
    int res;
    for(int i = 0 ; i < q ; i++){
        cin >> start >> end;
        res = enough[end] - enough[start - 1];
        cout << res << endl;
    }
    return 0;
}
