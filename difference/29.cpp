/*
第 29 题 · Greg and Array
来源：Codeforces 295A
https://codeforces.com/problemset/problem/295/A
题面改述，沿用原题样例。

【题目描述】
有一个长度为 n 的数组 a，以及按输入顺序编号为 1 到 m 的操作。
第 i 个操作由 l_i、r_i、d_i 描述。执行一次该操作，会给数组中
从第 l_i 项到第 r_i 项的每一项都加上 d_i。

接下来有 k 条指令。每条指令给出 x、y，要求把编号从 x 到 y 的
操作各执行一次。操作在被指令指定时才执行。同一个操作如果被
多条指令指定，就要执行多次。

求所有指令执行完之后的数组。

【输入格式】
第一行三个整数 n、m、k。
第二行 n 个整数 a_1 到 a_n，表示初始数组。
接下来 m 行，第 i 行三个整数 l_i、r_i、d_i，描述第 i 个操作。
最后 k 行，每行两个整数 x、y，描述一条指令。

【输出格式】
输出一行 n 个整数，按原下标顺序给出最终数组，相邻整数用空格隔开。

【数据范围】
1 <= n, m, k <= 100000。
0 <= a_i, d_i <= 100000。
1 <= l_i <= r_i <= n。
1 <= x <= y <= m。
原题时限 1.5 秒，内存限制 256 MB。

【原题样例 1 输入】
3 3 3
1 2 3
1 2 1
1 3 2
2 3 4
1 2
1 3
2 3

【原题样例 1 输出】
9 18 17

【原题样例 2 输入】
1 1 1
1
1 1 1
1 1

【原题样例 2 输出】
2

【原题样例 3 输入】
4 3 6
1 2 3 4
1 2 1
2 3 2
3 4 4
1 2
1 3
2 3
1 2
1 3
2 3

【原题样例 3 输出】
5 18 31 20

【练习安排】
先独立想题。参考实现时间 25 至 40 分钟，从开始写代码计起。
约 10 分钟时，先编译运行下面的小输入，确认只执行被指定的操作。

3 2 1
1 2 3
1 2 4
2 3 5
2 2

预期输出：
1 7 8
*/

#include <iostream>
#include <vector>
using namespace std;

class order{
    public:
    int start;
    int end;
    int numble;

    order(int a = 0 , int b = 0 , int c = 0)
        : start(a),end(b),numble(c) {}
};

int main() {
    int n , m , k;
    cin >> n >> m >> k; //一共有n个数，m个指令，以及k次调用
    vector<long long> arr1 (n+1,0);
    vector<long long> arr2 (m+1,0);
    vector<long long> res1 (n+1,0);
    vector<long long> res2 (m+1,0); //res2表示该位置指令的调用次数
    vector<order> order_list(m+1);
    int temp = 0;
    int input = 0;
    for(int i = 1 ; i <= n ; i++){ // 决定初始数组的开始差分
        cin >> input;
        arr1[i] = input - temp;
        temp = input;
    }
    for(int i = 1 ; i <= m ; i++){ // 初始化命令列表，同时命令下标从1开始。
        cin >> order_list[i].start >> order_list[i].end >> order_list[i].numble;
    }
    int order_start = 0;
    int order_end = 0;
    for(int i = 1 ; i <= k ; i++){ // 指令使用数的差分
        cin >> order_start >> order_end;
        arr2[order_start]++;
        if(order_end != m) arr2[order_end+1]--; // 当且仅当不是到最后一个指令的时候允许--。
    }
    for(int i = 1 ; i <= m ; i++){ // 还原原本的指令使用次数，同时每次还原同步该指令对于原数组差分的影响
        res2[i] = res2[i-1] + arr2[i];
        arr1[order_list[i].start] += order_list[i].numble * res2[i];
        if(order_list[i].end != n)arr1[order_list[i].end+1] -= order_list[i].numble * res2[i]; // 当该指令的end不选择原数组最后一个数的时候
    }
    for(int i = 1 ; i <= n ; i++){//还原原数组。
        res1[i] = res1[i-1] +arr1[i];
        cout << res1[i] << ' ';
    }



    return 0;
}