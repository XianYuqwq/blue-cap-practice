/*
第 24 题 · k 倍区间
来源：2017 年第八届蓝桥杯省赛 B 组，洛谷 P8649。
https://www.luogu.com.cn/problem/P8649
题面改述，沿用原题样例。

【题目描述】
给定 N 个整数。若一个非空连续区间内的数之和能被 K 整除，
就称它为 K 倍区间。求整个数列里有多少个 K 倍区间。
区间按起点和终点区分，单个数也可以构成一个区间。

【输入格式】
第一行给出两个整数 N 和 K。
接下来 N 行，每行一个整数 Ai，按顺序给出数列。

【输出格式】
输出一个整数，表示 K 倍区间的总数。

【数据范围】
1 <= N, K <= 100000，1 <= Ai <= 100000。
时间限制 2 秒，内存限制 256 MB。

【原题样例输入】
5 2
1
2
3
4
5

【原题样例输出】
6

【练习安排】
先独立想题，参考实现时长为 15 至 25 分钟，从开始写代码计起。
约 8 分钟时编译运行一个小输入。保留原样例的 K = 2，
把 N 改成 3，只输入前三个数 1、2、3，预期输出 2。
*/

#include <iostream>
#include <vector>

using namespace std;

int main() {
    int n , k;
    cin >> n >> k;
    vector<long long> prefix(1,0);
    vector<int>  rem(k,0);
    rem[0] = 1;
    long long temp;
    long long res = 0; //res用来暂时存储这次计算的结果
    int rem_res;
    for(int i  = 1 ; i <= n ; i++){
        cin >> temp;
        res = prefix.at(i-1) + temp;
        prefix.push_back(res);
        rem_res = res % k;
        rem[rem_res]++;
    }
    temp = 0;
    res = 0;//此处res改为最后结果的输出值,temp存储临时值
    for(int i = 0 ; i < k ; i++){
        temp = rem.at(i);
        res += (temp * (temp - 1)) / 2;
    }
    cout << res;
    return 0;
}
