/*
第 30 题 · 森林查询（Forest Queries）
来源：CSES 1652
https://cses.fi/problemset/task/1652/
题面改述，沿用原题样例。

【题目描述】
森林地图是一个 n 行 n 列的网格。每个格子或者有一棵树，或者是空地。
行号从上到下、列号从左到右，都从 1 开始。

给出 q 次查询。每次给出一个矩形的左上角和右下角，
求矩形内有多少棵树，边界上的树也要计入。查询期间地图不会改变。

【输入格式】
第一行是两个整数 n、q，分别表示网格的边长和查询次数。
接下来 n 行，每行有 n 个字符。'.' 表示空地，'*' 表示有树。
接下来 q 行，每行四个整数 y1、x1、y2、x2。
(y1, x1) 是左上角，(y2, x2) 是右下角。y 表示行，x 表示列。

【输出格式】
按查询顺序输出 q 行。每行一个整数，表示对应矩形内的树木数量。

【数据范围】
1 <= n <= 1000，1 <= q <= 200000。
1 <= y1 <= y2 <= n，1 <= x1 <= x2 <= n。
原题时限 1 秒，内存限制 512 MB。

【原题样例输入】
4 3
.*..
*.**
**..
****
2 2 3 4
3 1 3 1
1 1 2 2

【原题样例输出】
3
1
2

【练习安排】
看完二维前缀和的例子后独立实现。参考实现时间 15 至 25 分钟。
写到约 8 分钟时，编译并用下面的小输入检查能否回答两个查询。

2 2
*.
**
2 1 2 2
1 2 1 2

预期输出：
2
0
*/

#include <iostream>
#include <vector>
#include <string>
using namespace std;

int main() {
    int n , q;
    cin >> n >> q;
    vector<vector<char>> initial(n,vector<char>(n,0));
    vector<vector<int>> sum(n,vector<int>(n,0));
    char temp;
    for(int i = 0 ; i < n ; i++){
        for(int j = 0 ; j < n ; j++){
            cin >> temp;
            if(temp == '*') {
                initial[i][j] = 1;
                };
            if(i != 0 && j != 0) sum[i][j] = sum[i-1][j] + sum[i][j-1] - sum[i-1][j-1] + initial[i][j]; //正常情况
            else if(j != 0) sum[i][j] = sum[i][j-1] + initial[i][j]; // 针对第一行，从第二列开始
            else if(i != 0 ) sum[i][j] = sum[i-1][j] + initial[i][j]; // 针对第一列,从第二行开始
            else if(i == 0 && j == 0) sum[i][j] = initial[i][j]; // 只针对第一行第一列
                }
          }
        int i1 , j1 , i2 , j2 ;
        int res = 0;
    for(int i = 0 ; i < q ; i++){
        cin >> i1 >> j1 >> i2 >> j2;
        i1--;
        j1--;
        i2--;
        j2--;
        if(i1 != 0 && j1 != 0 ) res = sum[i2][j2] - sum[i1-1][j2] - sum[i2][j1-1] + sum[i1-1][j1-1]; //针对起点不在第一行或者第一列
        else if (j1 != 0) res = sum[i2][j2] - sum[i2][j1-1]; // 针对起点在第一行终点正常
        else if (i1 != 0) res = sum[i2][j2] - sum[i1-1][j2]; // 针对起点在第一列终点正常
        else if (i1 == 0 && j1 == 0) res = sum[i2][j2]; 
        cout << res << endl;
    }
    return 0;
}