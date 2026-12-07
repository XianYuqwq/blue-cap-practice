/*
第 21 题 · 比较两段区间
来源：自编练习。一维前缀和专题第 1 题。

【题目描述】
给定 n 个整数，编号从 1 到 n。每次询问给出两段区间，
比较第一段内所有数的和与第二段内所有数的和。两段都包含各自的左右端点。
两段可以重叠或完全相同。每次询问都针对原数列，数列在询问过程中不会改变。

【输入格式】
第一行输入两个整数 n 和 q，分别表示数列长度和询问次数。
第二行输入 n 个整数 a_1, a_2, ..., a_n。
接下来 q 行，每行四个整数 l1、r1、l2、r2，分别表示两段区间的左右端点。

【输出格式】
对每次询问输出一行。
第一段的和更大，输出 FIRST。
第二段的和更大，输出 SECOND。
两段的和相等，输出 EQUAL。

【数据范围】
1 <= n, q <= 100000。
-1000000000 <= a_i <= 1000000000。
1 <= l1 <= r1 <= n，1 <= l2 <= r2 <= n。

【样例输入 1】
6 5
3 -1 4 -1 5 -9
1 3 4 6
1 2 2 5
2 2 4 4
1 6 1 1
1 5 3 5

【样例输出 1】
FIRST
SECOND
EQUAL
SECOND
FIRST

【样例输入 2】
4 3
1000000000 1000000000 1000000000 -1000000000
1 3 1 2
4 4 2 2
1 4 2 3

【样例输出 2】
FIRST
SECOND
EQUAL

【练习安排】
独立实现参考时长为 10 至 15 分钟。开始写代码时告诉我。
约 5 分钟时检查一个可运行的小版本：只跑样例 1 的第一条询问，
把首行 q 改为 1，应输出 FIRST。再用两组完整样例自测。
*/

#include <iostream>
#include <vector>
using namespace std;


void compare(long long  a , long long  b){
    if(a > b) cout << "FIRST" << endl;
    else if (a == b) cout << "EQUAL" << endl;
    else if (a < b) cout << "SECOND" << endl;
}
int main() {
    vector<long long> prefix(1,0);
    long long temp = 0;
    int n , time;
    long long res = 0;
    cin >> n >> time;
    for(int i = 1 ; i <= n ; i++){
        cin >> temp;
        res = temp + prefix[i-1];
        prefix.push_back(res);
    }
    int start1,start2,end1,end2;
    long long res1,res2;
    for(int i = 0 ; i < time ; i++){
        cin >> start1 >> end1 >> start2 >> end2;
        res1 = prefix[end1] - prefix[start1-1];
        res2 = prefix[end2] - prefix[start2-1];
        compare(res1,res2);
    }
    return 0;
}
