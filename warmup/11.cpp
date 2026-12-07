/*
第 11 题：奖学金
来源：洛谷 P1093 [NOIP 2007 普及组] 奖学金。
https://www.luogu.com.cn/problem/P1093
题意据来源改写；下面的样例自行编写并核算。

【题目描述】
有 n 名学生参加奖学金评选，每人有语文、数学、英语三科成绩。
学生的学号按输入顺序依次为 1、2、……、n。
按以下规则确定排名：
1. 三科总分高的学生在前。
2. 总分相同，语文成绩高的学生在前。
3. 总分和语文成绩都相同，学号小的学生在前。
请按排名顺序输出前五名学生的学号和总分。

【输入格式】
第一行输入一个整数 n，表示学生人数。
接下来 n 行，每行输入三个整数，依次为该学生的语文、数学、英语成绩。
第 i 名输入的学生，学号为 i。

【输出格式】
输出五行，每行两个整数，依次为该名学生的学号和总分。
各行按排名从第一名到第五名排列，同行两个整数用空格隔开。

【数据范围】
5 <= n <= 300。
每门成绩均为整数，范围为 0 到 100，包含两端。

【样例输入】
6
0 100 0
0 100 0
0 100 0
0 100 0
0 100 0
100 0 0

【样例输出】
4 250
6 240
1 240
3 240
2 240

【作答方式】
形成基本思路和高效思路时分别告诉我；同时形成可以一起记录。
开始实现时也告诉我，保存后通知我检查。
有错只给失败输入；主动求助时先给一个小提示，不提前提供解法。
*/

#include <iostream>
#include <vector>
using namespace std;

void allpush_back(vector<int>& res_sum,vector<int>& res_ch,vector<int>& res,int sum ,int ch , int n){
            res_sum.push_back(sum);
            res_ch.push_back(ch);
            res.push_back(n);
}
void allinsert(vector<int>& res_sum,vector<int>& res_ch,vector<int>& res,int sum ,int ch , int n,int cnt){
    res.insert(res.begin() + cnt,n);
    res_ch.insert(res_ch.begin() + cnt,ch);
    res_sum.insert(res_sum.begin() + cnt,sum);
}

int main() {
    int n = 0;
    cin >> n;
    vector<int> res_sum;
    vector<int> res_ch;
    vector<int> res;
    int sum_min = 0;
    int ch_min = 0;
    int sum,ch,b,c;
    for(int i = 0 ; i < n ; i++){
        cin >> ch >> b >> c;
        sum = ch + b + c;
        if(i == 0){
            allpush_back(res_sum,res_ch,res,sum,ch,i+1);
            sum_min = sum;
            ch_min = ch;
        }
        else if(i < 5){
            if(sum < sum_min || (sum == sum_min && ch < ch_min) ){
               allpush_back(res_sum,res_ch,res,sum,ch,i+1);
                sum_min = sum;
                ch_min = ch;
            } 
            else {
                for(int j = i-1 ; j >= 0; j--){
                if(res_sum.at(j) > sum || (res_sum.at(j) == sum && res_ch.at(j) >= ch) ) {
                    allinsert(res_sum,res_ch,res,sum,ch,i+1,j+1);
                    break;
                    }
                else if( j == 0){
                     allinsert(res_sum,res_ch,res,sum,ch,i+1,j);
                }
                }
            }
        }
        else if(i >= 5){
            if(sum > sum_min || (sum == sum_min && ch > ch_min) ){
             for(int j = 3 ; j >= 0; j--){
                if(res_sum.at(j) > sum || (res_sum.at(j) == sum && res_ch.at(j) >= ch) ) {
                        allinsert(res_sum,res_ch,res,sum,ch,i+1,j+1);
                        break;
                    }
                else if(j == 0){
                    allinsert(res_sum,res_ch,res,sum,ch,i+1,j);
                }
                }
                res.pop_back();
                res_ch.pop_back();
                res_sum.pop_back();
                sum_min = res_sum.at(4);
                ch_min = res_ch.at(4);
            }
        }
    }
    if( n >= 5){
        for(int i = 0; i < 5 ; i++){
            cout << res.at(i) << " " << res_sum.at(i) << endl;
    }
    }
    else{
        for(int i = 0; i < n ; i++){
            cout << res.at(i) << " " << res_sum.at(i) << endl;
    }
    }

    return 0;
}



