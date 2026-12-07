/*
第 32 题 · 美味章鱼烧
来源：AtCoder Beginner Contest 005 D
https://atcoder.jp/contests/abc005/tasks/abc005_4
题面改述，沿用原题样例。

【题目描述】
一个烤盘有 N 行 N 列格子。每格能烤一个章鱼烧，第 i 行第 j 列的美味值是 D[i][j]。
每位店员一次最多能烤 P 个。每次必须选烤盘上一个非空的矩形，
并使用矩形里的所有格子。矩形格子数可以少于 P，只要不超过 P 即可。
每位店员开始时都可以使用整张空烤盘，互不影响。
对每位店员，求一次能烤出的章鱼烧美味值总和的最大值。

【输入格式】
第一行是整数 N。
接下来 N 行，每行 N 个整数，表示各格的美味值。
随后一行是整数 Q，表示店员人数。
接下来 Q 行，每行一个整数 P，表示对应店员一次能烤的数量上限。

【输出格式】
按输入顺序输出 Q 行，每行一个整数，表示对应店员能得到的最大美味值总和。
最后一行也换行。

【数据范围】
1 <= N <= 50。
1 <= D[i][j] <= 100。
1 <= Q <= N*N。
1 <= P <= N*N。
原题时限 5 秒，内存限制 256 MiB。原赛对 N <= 5 的子任务设 50 分。

【原题样例 1 输入】
3
3 2 1
2 2 1 
1 1 1
3
1
4
9

【原题样例 1 输出】
3
9
14

【原题样例 2 输入】
3
1 1 1
1 1 1
9 9 9
1
4

【原题样例 2 输出】
27

【练习安排】
先独立想题。参考实现时间 25 至 40 分钟，从开始写代码计起。
写到约 10 分钟时，可以先编译并用下面的小输入检查三个询问。

2
5 1
4 2
3
4
1
3

预期输出：
12
5
9
*/

#include <iostream>
#include <vector>
#include <cmath>
using namespace std;

//给定目标大小还有原矩阵最长长度，决定得到目标的最优矩阵阵列，每行为一个矩阵，第一个为行第二个为列
vector<vector<int>> martix_cal (int n , int sor){
    vector<vector<int>> res;
    int a = static_cast<int>(sqrt(sor));
    int b = sor / a ;
    int temp;
    //保证a是一开始根数情况下的更大者
    if(b > a){
        temp = a;
        a = b;
        b = temp;
    }
    if( a > n ) {
        a = n;
        b = sor / a;
        if(b > n) b = n;
    }
    res.push_back({a,b});
    while(b != n){
        a--;
        if(a == 0) break;
        b = sor / a;
        if(b >= n) b = n;
        res.push_back({a,b});
    }
    return res;
}

//对于目标矩阵，在源矩阵的前缀和数组中中找到它的最大max。
int martix_max (vector<vector<int>> arr , int row , int col){
    int max = 0;
    int row_arr = arr.size() - 1;//注意：arr是存在外围0的，要处理这个部分。
    int col_arr = arr[0].size() - 1;
    int row_res , col_res , res;
    for(int i = 1 ; i <= row_arr + 1 - row ; i++){ //双层循环找到目标最大值
        row_res = i + row - 1;
        for(int j = 1 ; j <= col_arr + 1 - col ; j++){
            col_res = j + col - 1;
            res = arr[row_res][col_res] - arr[i-1][col_res] - arr[row_res][j-1] + arr[i-1][j-1];
            if(res > max) max = res;
        }
    }
    return max;

}
int main() {
    int n;
    cin >> n;
    int temp;
    vector<vector<int>> arr(n+1,vector<int>(n+1,0));
    //构造前缀和数组
    for(int i = 1 ; i <= n ; i++){
        for(int j = 1 ; j <= n ; j++){
            cin >> temp;
            arr[i][j] = arr[i-1][j] + arr[i][j-1] - arr[i-1][j-1] + temp;
        }
    }
    int q;
    cin >> q;
    int row , col , res;
    int best  ;
    vector<vector<int>> list(n+1,vector<int>(n+1,0));
    //构造最优矩阵在前缀和下的目标结果。
    for(int i = 0 ; i < q ; i++){
        best = 0;
        cin >> temp;
        vector<vector<int>> temp_martix = martix_cal(n,temp);
        int temp_row = temp_martix.size();
        for(int j = 0 ; j < temp_row ; j++){
            row = temp_martix[j][0];
            col = temp_martix[j][1];
            //如果list中已经存过这种最优矩阵的计算情况了，那么跳过
            if(list[row][col] != 0) {
                res = list[row][col];
            }
            else res = martix_max(arr,row,col);
            list[row][col] = res;
            if(res > best) best = res;
            //行列互换的情况下再计算一遍
            row = temp_martix[j][1];
            col = temp_martix[j][0];
             if(list[row][col] != 0) {
                res = list[row][col];
            }
            else res = martix_max(arr,row,col);
            list[row][col] = res;
            if(res > best) best = res;
        }
        cout << best << endl;
    }
    return 0;
}