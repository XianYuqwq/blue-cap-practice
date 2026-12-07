/*
第 10 题：求区间和
来源：洛谷 P8218【深进1.例1】求区间和。
https://www.luogu.com.cn/problem/P8218
题意与范围据来源改写；样例自行编写并核算。

【题目描述】
给你一个包含 n 个正整数的数组，数组下标从 1 开始。
接下来有 m 次询问，每次给出下标 l 和 r。
请分别输出数组中从第 l 个到第 r 个数的总和，包含两端。
所有询问针对原数组，询问过程中数组不会改变。

【输入格式】
第一行输入一个正整数 n。
第二行输入 n 个正整数 a_1、a_2、……、a_n。
第三行输入一个正整数 m。
接下来 m 行，每行输入两个正整数 l 和 r。

【输出格式】
输出 m 行，每行一个整数，依次为对应询问的总和。

【数据范围】
对于 50% 的数据，n、m 均不超过 1000。
对于全部数据，1 <= n,m <= 100000，1 <= a_i <= 10000，
1 <= l <= r <= n。

【样例输入】
6
3 1 4 1 5 9
4
1 6
2 4
3 3
4 6

【样例输出】
23
6
4
15

【作答方式】
形成基本思路和高效思路时分别告诉我；同时形成可以一起记录。
开始实现时也告诉我，保存后通知我检查。
有错只给失败输入；主动求助后再讲，不提前提供方法或提示。
*/

#include <iostream>
#include <vector>
using namespace std;

int main() {
    int n = 0;
    cin >> n;
    int sum = 0;
    vector<int> sum1(1,0);
    int x = 0;
    for(int i = 1 ; i < n+1 ; i++){
        cin>> x;
        sum += x;
        sum1.push_back(sum);
    }
    int a1 =0;
    int a2 =0;
    int m = 0;
    int res = 0;
    cin >>m;
    for(int i = 0; i < m; i++){
        cin >> a1;
        cin >> a2;
        res = sum1.at(a2) - sum1.at(a1-1);
        cout << res << endl;
    }
    return 0;
}
