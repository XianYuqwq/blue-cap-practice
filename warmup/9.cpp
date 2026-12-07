/*
第 9 题：修改数组
来源：洛谷 P8686 [蓝桥杯 2019 省 A]，原比赛 C/C++ 大学 A 组 H 题。
https://www.luogu.com.cn/problem/P8686
题意与范围据来源改写；以下样例自行核算。

【题目描述】
给定一个长度为 N 的整数数组 A，其中可能有重复的数。
现在按原顺序，从左到右依次修改数组，使最终所有元素互不相同。

第一个数 A_1 保持不变。
处理 A_i 时，如果它与前面已经处理完的某个数相等，就把 A_i 加 1。
如果加 1 后仍与前面的某个数相等，就继续加 1，直到不再重复。
然后处理下一个数。

比较时使用前面各个数修改后的值。
请输出按照上述规则得到的最终数组，不能改变元素的原始顺序。

【输入格式】
第一行输入一个整数 N，表示数组长度。
第二行输入 N 个整数 A_1、A_2、……、A_N。

【输出格式】
输出一行 N 个整数，依次表示最终数组的各个元素。
相邻两个整数之间用空格分隔。

【数据范围】
对于 80% 的评测用例，1 <= N <= 10000。
对于全部评测用例，1 <= N <= 100000，1 <= 初始 A_i <= 1000000。

【样例 1 输入】
5
2 1 1 3 4

【样例 1 输出】
2 1 3 4 5

【样例 2 输入】
6
3 1 3 2 2 3

【样例 2 输出】
3 1 4 2 5 6

【作答方式】
先独立设计算法，再实现。保存后告诉我。
有错时只给失败输入；只回答你具体问的内容，不主动提供解法。
*/

#include <iostream>
#include <vector>
using namespace std;


int main() {
    int n = 0;
    cin >> n;
    int x = 0;
    vector<int> digit(n);
    vector<int> allnext(n);
    int max_dit = 0;
    for(int i = 0; i<n ; i++){
        cin >> x;
        digit[i] = x;
        if(x > max_dit) max_dit = x;
        allnext.at(i) = 0;
    }
    max_dit += n;
    vector<int> next(max_dit+1);
    vector<int> output(n);
    for(int i = 0; i < max_dit+1 ; i++){
        next[i] = i;
    }
    for(int i = 0; i < n ; i++){
        int a = 0;
        int count = 0;
        x = digit[i];
        while(next[x] != x){
                allnext.at(a) = next[x];
                a++;
                count++;
                x = next[x];
            }

        for(int j = 0 ; j < count ; j++) next[allnext.at(j)] = x;
        for(int j = 0 ; j < count ; j++) allnext.at(j) = 0;
        output[i] = next[x];
        next[x]++;
        cout << output[i] << " ";
    }

    return 0;
}
