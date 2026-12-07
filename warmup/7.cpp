/*
第 7 题：珠心算测验
来源：洛谷 P2141 [NOIP 2014 普及组]
https://www.luogu.com.cn/problem/P2141
题意与范围据来源改写；以下样例自拟。

【题目描述】
给定 n 个互不相同的正整数。
请问：其中有多少个数，能表示成给定数字中另外两个不同的数之和？

两个加数必须来自给定的数字，并且不能是同一个数。
一个数即使有多种符合条件的表示方式，也只计入答案一次。
要求统计的是满足条件的数的个数，不是加法算式的个数。

【输入格式】
第一行输入一个整数 n，表示给定数字的个数。
第二行输入 n 个互不相同的正整数。

【输出格式】
输出一个整数，表示满足条件的数的个数。

【数据范围】
3 <= n <= 100
1 <= 每个给定的数 <= 10000
给定的 n 个数互不相同。

【样例 1 输入】
4
1 2 3 4

【样例 1 输出】
2

【样例 2 输入】
3
2 5 9

【样例 2 输出】
0

【作答方式】
先独立设计算法，再实现。保存后告诉我。
有错时只给失败输入；主动求助先给小提示。
*/

#include <iostream>
#include <vector>
using namespace std;

int main() {
    int n = 0;
    cin >> n;
    vector<int> dig(n);
    vector<int> cnt(20001);
    int x = 0;
    for(int i = 0; i < n ; i++){
        cin >> x;
        dig[i] = x;
        cnt[x] = x;
    }
    int res = 0;
    vector<int> sum(20001);
    int digit = 0;
    for(int i = 0 ; i < n ; i++){
        for(int j = 0 ; j < i ; j++){
        res = dig[i] + dig[j];
        if(cnt[res] != 0 && sum[res] == 0){
            sum[res]++;
            digit++;
        }
        }
    }
    cout << digit;
    return 0;
}
