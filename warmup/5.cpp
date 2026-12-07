/*
第 5 题：校门外的树
专题：数组基础
来源：洛谷 P1047 [NOIP 2005 普及组]
https://www.luogu.com.cn/problem/P1047
题单外基础补练。题意与范围据来源改写。

【题目描述】
学校门外有一条长为 l 米的马路。把马路看作一条数轴，
两端的位置分别为 0 和 l，每个整数位置 0、1、2、……、l 上各有一棵树。

现在要在马路上的 m 个区域修建地铁。
每个区域由起点 u 和终点 v 表示，u、v 都是整数。
区域之间可能重合。需要移走每个区域内的所有树，包括两个端点处的树。

请计算：所有区域内的树都移走后，马路上还剩多少棵树？

【输入格式】
第一行输入两个整数 l、m，分别表示马路长度和区域数量。
接下来 m 行，每行输入两个整数 u、v，表示一个区域的起点和终点。

【输出格式】
输出一个整数，表示剩余的树的数量。

【数据范围】
1 <= l <= 10000
1 <= m <= 100
0 <= u <= v <= l
对于 20% 的数据，区域之间没有重合部分。
对于全部数据，区域之间可能重合。

【样例输入】
500 3
150 300
100 200
470 471

【样例输出】
298

【作答方式】
保存代码后告诉我。有错时只给失败输入；主动求助先给小提示。
*/

#include <iostream>
#include <vector>

using namespace std;

void bubble_vector_st(vector<int>& arrst,vector<int>& arren){
    int n = arrst.size();
    for(int i = 0; i < n - 1 ; i++){
        for(int j = 0 ; j < n - i - 1 ; j++){
            if(arrst[j] > arrst[j+1]){
                int temp = 0;
                temp = arrst[j+1];
                arrst[j+1] = arrst[j];
                arrst[j] = temp;
                temp = arren[j+1];
                arren[j+1] = arren[j];
                arren[j] = temp;
            }
        }
    }
}

int main() {
    int l = 0;
    int n = 0;
    cin >> l;
    cin >> n;
    l = l+1;
    vector<int> arrst(n);
    vector<int> arren(n);
    vector<int> arrst_res(100);
    vector<int> arren_res(100);
    for(int i = 0; i < n ; i++){
        cin >> arrst[i] >> arren[i];
    }

    bubble_vector_st(arrst , arren);

    int digit = 0;
    int cnt = 0 ;
    for(int i = 1; i < n ; i++){
        if(arrst[i] <= arren[i-1] ){
            digit++;
            if( arren[i] > arren[i-1]){
                arrst[i] = arrst[i-1];
            }
            else{
                arrst[i] = arrst[i-1];
                arren[i] = arren[i-1];
            }
        }
        else{
            arrst_res[cnt] = arrst[i-1];
            arren_res[cnt] = arren[i-1];
            cnt++;
        }
    }
    arrst_res[cnt] = arrst[n-1];
    arren_res[cnt] = arren[n-1];
    cnt++;
    arrst_res.resize(cnt);
    arren_res.resize(cnt);
    int subres = 0;
    for(int i = 0 ; i < n - digit; i++){
        subres += arren_res[i] - arrst_res[i] + 1;
    }
    int res = l - subres;
    cout<<res;

    return 0;
}
