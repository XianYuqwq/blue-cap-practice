/*
第 35 题 · 给谷仓刷漆（Painting the Barn）
来源：USACO 2019 February Contest, Silver, Problem 2
https://usaco.org/index.php?page=viewproblem2&cpid=919
题面改述，沿用原样例。本练习用标准输入输出。

【题目描述】
把谷仓的一面墙看作二维坐标平面。约翰刷了 N 次漆。
每次刷一个边与坐标轴平行的矩形，矩形内原有的漆层保留，并新加一层。
所有操作结束后，求恰好有 K 层漆的区域总面积。

【输入格式】
第一行两个整数 N、K。
接下来 N 行，每行四个整数 x1、y1、x2、y2。
(x1, y1) 是这次刷漆的矩形左下角，(x2, y2) 是右上角。
这些数是矩形顶点的坐标。比如从 (1, 1) 到 (5, 5) 的正方形边长是 4，
面积是 16。

【输出格式】
输出一个整数，表示恰好刷了 K 层漆的总面积。

【数据范围】
1 <= K <= N <= 100000。
0 <= x1 < x2 <= 1000，0 <= y1 < y2 <= 1000。

【原题样例输入】
3 2
1 1 5 5
4 4 7 6
3 3 8 7

【原题样例输出】
8

【练习安排】
先独立想题。参考实现时间 20 至 30 分钟，从开始写代码计起。
写到约 8 分钟时，可以先编译并用下面的小输入检查输出。

2 1
0 0 2 2
1 1 3 2

预期输出：
4
*/

#include <iostream>
#include <vector>
using namespace std;

int main() {
    //数组表示以面积块为对象
    int n , k;
    cin >> n >> k;
    vector<vector<int>> cnt(1001,vector<int>(1001,0)); 
    int x1 , y1 , x2 , y2;
    int colmax = 0;
    int rowmax = 0;
    int rowstart,colstart,rowend,colend;
    for(int i = 0 ; i < n ; i++){
        cin >> x1 >> y1 >> x2 >> y2;
        rowstart = x1 + 1;
        rowend = x2;
        colstart = y1 + 1;
        colend = y2; 
        if(colend > colmax) colmax = colend;
        if(rowend > rowmax) rowmax = rowend;
        cnt[rowend][colstart]++;
        if(rowstart != 0)cnt[rowstart-1][colstart]--;
        if(colend != 1000)cnt[rowend][colend+1]--;
        if(rowstart != 0 && colend != 1000)cnt[rowstart-1][colend+1]++;
    }
    int res = 0;
    vector<vector<int>> arr(rowmax+1,vector<int>(colmax+1,0));
    for(int i = rowmax ; i >= 0 ; i--){ //i的长度是从0开始一直到ymax
        for(int j = 0 ; j <= colmax ; j++){ //j的长度是从0开始一直到xmax
            if(i != rowmax && j !=0)arr[i][j] = cnt[i][j] + arr[i+1][j] + arr[i][j-1] - arr[i+1][j-1]; //正常情况
            else if(i == rowmax && j == 0)arr[i][j] = cnt[i][j];
            else if(i == rowmax)arr[i][j] = cnt[i][j] + arr[i][j-1];
            else if(j == 0)arr[i][j] = cnt[i][j] + arr[i+1][j];
            if(arr[i][j] == k) res++;
        }
    }
    cout << res;
    return 0;
}