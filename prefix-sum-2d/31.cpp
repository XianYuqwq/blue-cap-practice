/*
第 31 题 · 领地选择
来源：洛谷 P2004
https://www.luogu.com.cn/problem/P2004
题面改述，沿用发布样例。

【题目描述】
一张地图有 N 行 M 列，每块地有一个整数价值，可能为负数。
要从地图中选出一个边长为 C 的正方形作为首都，正方形必须完全在地图内。
首都的价值是正方形中所有地块的价值之和，请找出总价值最高的位置。
最优位置唯一。

【输入格式】
第一行三个整数 N、M、C。
接下来 N 行，每行 M 个整数，表示各格的价值。

【输出格式】
输出一行两个整数 X、Y，分别表示所选正方形左上角的行号和列号。
行号从上到下、列号从左到右，都从 1 开始。

【数据范围】
60% 的数据满足 N, M <= 50。
90% 的数据满足 N, M <= 300。
全部数据满足 1 <= N, M <= 1000，1 <= C <= min(N, M)。
每格价值的绝对值不超过 32767。

【样例输入】
3 4 2
1 2 3 1
-1 9 0 2
2 0 1 1

【样例输出】
1 2

【练习安排】
先独立想题。参考实现时间 20 至 30 分钟，从开始写代码计起。
写到约 8 分钟时，可以先编译并跑下面的小输入，检查能否选出正确位置。

2 3 2
-5 -2 -1
-6 -3 -4

预期输出：
1 2
*/

#include <iostream>
#include <vector>
#include <limits>

using namespace std;

int main() {  
    //第一个循环：读取数组同时构建前缀和数组。
    int n , m , c;
    cin >> n >> m >> c;
    vector<vector<long long>> arr(n+1,vector<long long>(m+1,0));
    int temp;
    for(int i = 1 ; i <= n ; i++){
        for(int j = 1 ; j <= m ; j++){
            cin >> temp;
            arr[i][j] = arr[i-1][j] + arr[i][j-1] - arr[i-1][j-1] + temp; 
        }
    }
    //第二个循环：计算并得到最大值。
    long long max  = numeric_limits<long long>::lowest();
    vector<vector<long long>> res(n + 2 - c,vector<long long>(m + 2 - c ,0));
    int row_start , row_end , col_start , col_end ;
    int row_res = 0 ;
    int col_res = 0 ;
    for(int i = 1 ; i <= n + 1 - c ; i++){
        for(int j = 1 ; j <= m + 1 - c ; j++){
            row_start = i ;
            row_end = i + c - 1;
            col_start = j ;
            col_end = j + c - 1;
            res[i][j] = arr[row_end][col_end] - arr[row_end][col_start - 1] - arr[row_start - 1][col_end] + arr[row_start - 1][col_start - 1];
            if(res[i][j] > max ){
                max = res[i][j];
                row_res = i ;
                col_res = j ;
            }
        }
    }
    cout << row_res << ' ' << col_res ;
    return 0;
}