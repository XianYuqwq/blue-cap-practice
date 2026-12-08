/*
第 34 题 · 差分矩阵
来源：AcWing 798
https://www.acwing.com/problem/content/800/
题面改述，沿用发布样例。

【题目描述】
给定一张 n 行 m 列的整数网格。接下来有 q 次修改。
每次修改给出矩形的左上角和右下角，以及一个整数 c。
给矩形内的每个格子加上 c，边界格也要更新。
所有修改完成后，输出整张网格的最终数值。

【输入格式】
第一行三个整数 n、m、q。
接下来 n 行，每行 m 个整数，表示网格的初始值。
接下来 q 行，每行五个整数 x1、y1、x2、y2、c。
(x1, y1) 是左上角，(x2, y2) 是右下角。
x 表示行，y 表示列，编号都从 1 开始。

【输出格式】
输出 n 行，每行 m 个用空格分隔的整数，按原来的行列顺序给出最终网格。

【数据范围】
1 <= n, m <= 1000，1 <= q <= 100000。
1 <= x1 <= x2 <= n，1 <= y1 <= y2 <= m。
初始值和每次修改的 c 都在 [-1000, 1000] 内。

【样例输入】
3 4 3
1 2 2 1
3 2 2 1
1 1 1 1
1 1 2 2 1
1 3 2 3 2
3 1 3 4 1

【样例输出】
2 3 4 1
4 3 4 1
2 2 2 2

【练习安排】
先独立想题。参考实现时间 15 至 25 分钟，从开始写代码计起。
写到约 8 分钟时，可以编译并运行下面的小输入，检查两次修改后的整张网格。

2 3 2
3 -2 1
0 4 -1
1 2 2 3 -2
2 1 2 2 3

预期输出：
3 -4 -1
3 5 -3
*/

#include <iostream>
#include <vector>
using namespace std;

int main() {
    int m , n , q;
    cin >> n >> m >> q;
    vector<vector<long long>> cnt(n+1,vector<long long>(m+1,0));
    vector<vector<long long>> arr(n+1,vector<long long>(m+1,0));
    for(int i = 1 ; i <= n ; i++){
        for(int j = 1 ; j <= m ; j++){
            cin >> arr[i][j];
            cnt[i][j] = arr[i][j] - arr[i-1][j] - arr[i][j-1] + arr[i-1][j-1];
        }
    }
    int x1,y1,x2,y2;
    int c;
    for(int i = 1 ; i <= q ; i++){
            cin >> x1 >> y1 >> x2 >> y2 >> c;
            cnt[x1][y1] += c;
            if(y2 != m)cnt[x1][y2+1] -= c;
            if(x2 != n)cnt[x2+1][y1] -= c;
            if(x2 != n && y2 != m)cnt[x2+1][y2+1] +=c;
        }
    for(int i = 1 ; i <= n ; i++){
        for(int j = 1 ; j <= m ; j++){
            arr[i][j] = cnt[i][j] + arr[i-1][j] + arr[i][j-1] - arr[i-1][j-1];
            cout << arr[i][j] << ' ';
        }
        cout << endl;
    }
    return 0;
}