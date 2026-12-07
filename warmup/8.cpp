/*
第 8 题：爱与愁的心痛
来源：洛谷 P1614
https://www.luogu.com.cn/problem/P1614
题意与范围据来源改写；以下样例自拟。

【题目描述】
有 n 件事情，按发生顺序给出了它们各自的正整数刺痛值。
请从中选择连续的 m 件事情，使它们的刺痛值之和最小。
输出这个最小的和。

连续是指它们在原序列中相邻，不能跳过中间的事情，不能改变原来的顺序。
当 m = 0 时，选择零件事情，它们的和为 0。

【输入格式】
第一行输入两个整数 n、m。
接下来 n 行，每行输入一个整数 a_i，表示第 i 件事情的刺痛值。

【输出格式】
输出一个整数，表示连续 m 件事情的刺痛值之和的最小值。

【数据范围】
0 <= m <= n <= 3000
1 <= a_i <= 100
对于 30% 的数据，n <= 20。
对于 60% 的数据，n <= 100。
对于 90% 的数据，n <= 1000。

【样例 1 输入】
6 3
5
2
1
4
3
6

【样例 1 输出】
7

【样例 2 输入】
3 0
1
2
3

【样例 2 输出】
0

【作答方式】
先独立设计算法，再实现。保存后告诉我。
有错时只给失败输入；主动求助先给小提示。
*/

#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

int main() {
    int n = 0;
    int m = 0;
    cin >> n;
    cin >> m;
    int sum = 0;
    int res = 0;
    vector<int> arr(n);
    for(int i = 0; i < n; i++){
        cin >> arr[i];
        if(i < m){
            sum += arr[i];
            res = sum;
        }
        else{
            sum = sum + arr[i] - arr[i-m];
            res = min(res,sum);
        }
    }
    cout << res;
    return 0;
}
