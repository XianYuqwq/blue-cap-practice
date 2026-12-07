/*
第15题：A-B 数对
来源：洛谷 P1102 A-B 数对
https://www.luogu.com.cn/problem/P1102
题意、数据范围据来源改写，样例自编并核验。

【题目描述】
给出N个非负整数和一个正整数C。
从中选取两个位置，分别把该位置的数记为A、B。
求满足 A - B = C 的数对个数。
不同位置即使数值相同，也分别计数。
不要求A的位置在B之前，也不要求两个位置相邻。

【输入格式】
第一行两个正整数N、C。
第二行N个非负整数。

【输出格式】
输出一行一个整数，表示满足条件的数对个数。

【数据范围】
75%的数据：1 <= N <= 2000。
全部数据：1 <= N <= 200000。
0 <= 每个输入数 < 2的30次方。
1 <= C < 2的30次方。

【样例输入1】
5 2
1 1 3 3 5

【样例输出1】
6

【样例说明】
两个3分别可与两个1配对，共4对；一个5可与两个3配对，共2对。

【样例输入2】
3 4
0 1 2

【样例输出2】
0

【先补一项类型用法】
long long与int一样可用来保存整数，但能表示更大的整数。
本题累计答案使用long long，例如：
    long long answer = 0;
输入输出仍使用cin、cout，累加仍使用+=，不必换函数。
详细说明见Study Zone蓝桥杯：15_整数类型补充.md。

【作答方式】
独立思考，提出思路后告诉我；开始实现时另记时间。
语法可以问，有错只给失败输入；不提前附解法。
*/

#include <iostream>
#include <vector>
#include <unordered_map>
using namespace std;


int main() {
    unordered_map<long long,int> cnt;   
    int n = 0;
    cin >> n;
    long long temp = 0;
    long long res = 0;
    int C = 0;
    cin >> C;
    for(int i = 0 ; i < n ; i++ ){
        cin >> temp;
        if(cnt[temp+C] > 0) res += cnt[temp+C];
        if(cnt[temp-C] > 0 && C != 0 ) res += cnt[temp-C];
        cnt[temp]++;
        
    }
    cout << res;

    return 0;
}
