/*
第 25 题 · 更新后的数列
来源：自编练习。

【题目描述】
给定一个长度为 N 的整数数列，下标从 1 开始。
依次给出 Q 次操作。每次操作给出 L、R、X，
将第 L 到第 R 项各加 X，包含两个端点。X 可以为负数。
输出全部操作完成后的数列。

【输入格式】
第一行两个整数 N 和 Q。
第二行 N 个整数，给出原数列。
接下来 Q 行，每行三个整数 L、R、X，表示一次操作。

【输出格式】
输出一行 N 个整数，用空格分隔。

【数据范围】
1 <= N, Q <= 200000
1 <= L <= R <= N
原数列中的数和 X 均在 [-1000000000, 1000000000] 内。

【样例输入】
5 3
1 2 3 4 5
2 4 3
1 3 -2
4 5 1

【样例输出】
-1 3 4 8 6

【练习安排】
参考实现时长 12 至 20 分钟，从开始写代码计起。
约 6 分钟时先编译运行一个小版本。令 Q = 1，只保留第一条操作，
预期输出 1 5 6 7 5。再运行完整样例。
*/

#include <iostream>
#include <vector>
using namespace std;

int main() {
    int n , q;
    cin >> n >> q;
    vector<long long> sub;
    vector<long long> arr;
    long long temp;
    for(int i = 0 ; i < n ; i++){
        cin >> temp;
        arr.push_back(temp);
        if(i == 0) sub.push_back(temp);
        else{
            temp = temp - arr.at(i-1);
            sub.push_back(temp);
        }
    }
    int start,end,delta;
    for(int i = 0; i < q ; i++){
        cin >> start >> end >> delta;
        sub[start-1] += delta;
        if(end == n) continue;
        else sub[end] -= delta;
    }
    for(int i = 0; i < n ; i++){
        if(i == 0) {
            arr[i] = sub[i];
            cout << arr[i] << ' ';}
        else if(i < n-1){
            arr[i] = arr[i-1] + sub[i];
            cout << arr[i] << ' ';
            }
        else if(i < n){
            arr[i] = arr[i-1] + sub[i];
            cout << arr[i];
        }
    }
    return 0;
}
