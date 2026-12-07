/*
第 33 题 · 地毯
来源：洛谷 P3397
https://www.luogu.com.cn/problem/P3397
题面改述，沿用发布样例。

【题目描述】
有一张 n 行 n 列的网格，在上面依次铺 m 块矩形地毯。
每块地毯给出左上角和右下角，覆盖矩形内的所有格子，包括边界。
地毯可以重叠。铺完后，求每个格子被多少块地毯覆盖。

【输入格式】
第一行两个正整数 n、m。
接下来 m 行，每行四个整数 x1、y1、x2、y2。
(x1, y1) 是左上角，(x2, y2) 是右下角。
x 表示行，y 表示列。行列编号都从 1 开始。

【输出格式】
输出 n 行，每行 n 个用空格分隔的整数。
第 i 行第 j 个数表示格子 (i, j) 的被覆盖次数，没被覆盖就输出 0。

【数据范围】
20% 的数据满足 n <= 50、m <= 100。
全部数据满足 1 <= n, m <= 1000。
地毯都在网格内，1 <= x1 <= x2 <= n，1 <= y1 <= y2 <= n。

【样例输入】
5 3
2 2 3 3
3 3 5 5
1 2 1 4

【样例输出】
0 1 1 1 0
0 1 1 0 0
0 1 2 1 1
0 0 1 1 1
0 0 1 1 1

【练习安排】
参考实现时间 15 至 25 分钟，从开始写代码计起。
写到约 8 分钟时，编译并跑下面的小输入，检查重叠格和边界格的覆盖次数。

3 2
1 2 2 3
2 1 3 2

预期输出：
0 1 1
1 2 1
1 1 0
*/

#include <iostream>
#include <vector>
using namespace std;

int main() {
    int n , m;
    cin >> n >> m;
    vector<vector<int>> cnt(n+1,vector<int>(n+1,0));
    int x1 , y1 , x2 , y2;
        for(int j = 1 ; j <= m ; j++){ // m次询问
            cin >> x1 >> y1 >> x2 >> y2;
            cnt[x1][y1]++;
            if(y2 != n)cnt[x1][y2+1]--;
            if(x2 != n)cnt[x2+1][y1]--;
            if(y2 != n && x2 != n)cnt[x2+1][y2+1]++;
        }
    vector<vector<int>> arr(n+1,vector<int>(n+1,0));
    for(int i = 1; i <= n ; i++){
        for(int j = 1; j <= n ; j++){
            arr[i][j] = cnt[i][j] + arr[i-1][j] + arr[i][j-1] - arr[i-1][j-1];
            cout << arr[i][j] << ' ';
        }
        cout << endl;
    }
    return 0;
}