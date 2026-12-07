/*
第 23 题 · 和为 7 的倍数的最长连续区间
来源：USACO 2016 年 1 月 Silver 第 2 题，洛谷 P3131。
https://usaco.org/index.php?page=viewproblem2&cpid=595
https://www.luogu.com.cn/problem/P3131
题面改述，沿用原题样例。按洛谷练习使用标准输入和标准输出。

【题目描述】
有 N 个整数排成一列，依次编号为 1 到 N，数值互不相同。
从中选出一个非空的连续区间，要求该区间内所有数的和能被 7 整除。
求符合条件的区间最多包含多少个数。若不存在这样的区间，输出 0。

【输入格式】
第一行一个整数 N。接下来 N 行，每行一个整数，按顺序给出数列。

【输出格式】
输出一行一个整数，表示所求的最大长度。

【数据范围】
1 <= N <= 50000，每个数在 0 到 1000000 之间。

【原题样例输入】
7
3
5
1
6
2
14
10

【原题样例输出】
5

【练习安排】
参考实现时长为 15 至 25 分钟，从确认思路后开始写代码计起。
约 8 分钟时先编译运行一个小输入。把原样例改成 N = 4，只保留
3、5、1、6 四个数，结果应为 2。再用完整原样例检查。
*/

#include <iostream>
#include <vector>
using namespace std;

int main() {
    vector<long long> prefix(1,0);
    vector<int> rem(7,-1);
    int temp , N;
    int len;
    long long res;
    int rem_res;
    int max = 0;
    int cnt;
    cin >> N;
    rem[0] = 0;
    for(int i = 1; i <= N ; i++){
        cin >> temp;
        res = prefix[i-1] + temp;
        rem_res = res % 7;
        prefix.push_back(res);
        if(rem[rem_res] == -1) rem[rem_res] = i;
        else {
            len = i - rem[rem_res];
            if(len > max) max = len;}
    }
    cout << max;

    return 0;
}
