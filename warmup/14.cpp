/*
第14题：学籍管理
来源：洛谷 P5266【深基17.例6】学籍管理
https://www.luogu.com.cn/problem/P5266
题面据来源改写，沿用原题样例。

【题目描述】
起初系统中没有学生，按顺序执行Q次操作。
每个学生用姓名唯一标识，姓名区分大小写。

操作1：1 NAME SCORE
加入姓名NAME、成绩SCORE；已有该姓名则更新成绩。
无论新增还是更新，输出 OK。

操作2：2 NAME
查询成绩，存在则输出成绩，不存在则输出 Not found。

操作3：3 NAME
删除该学生，存在则删除并输出 Deleted successfully，
不存在则输出 Not found。

操作4：4
输出当前学生人数。

【输入格式】
第一行一个正整数Q，表示操作数量。
接下来Q行，每行按上述格式给出一项操作。
NAME是由字母和数字组成的非空字符串，长度不超过20，无空格。
操作4后没有姓名或成绩。

【输出格式】
每项操作输出一行结果，共Q行。
英文输出的大小写与空格须与题面一致。

【数据范围】
1 <= Q <= 100000。
0 < SCORE < 2的31次方，可用int保存。

【样例输入】
5
1 lxl 10
2 lxl
3 lxl
2 lxl
4

【样例输出】
OK
10
Deleted successfully
Not found
0

【作答方式】
先读本题必需用法学习页，再独立组织操作流程。
开始实现时告诉我，保存后通知检查；有错只给失败输入。
*/

#include <iostream>
#include <string>
#include <unordered_map>


using namespace std;

void Function_1 (unordered_map<string,int>& student,string name,int a){
    student[name] = a;
    cout << "OK" <<endl;
}

void Function_2 (unordered_map<string,int>& student,string name){
    if(student.count(name) == 1) cout << student[name] <<endl;
    else cout << "Not found" << endl;
}
void Function_3 (unordered_map<string,int>& student,string name){
    if(student.count(name) == 1){
        student.erase(name);
        cout << "Deleted successfully" <<endl;
    }
    else cout << "Not found" << endl;
}
void Function_4 (unordered_map<string,int>& student){
    cout << student.size() <<endl;
}
int main() {
    int temp = 0;
    int n = 0;
    string name ; 
    int score;
    unordered_map<string,int> student;
    cin >> n;
    for(int i = 0; i < n ; i++){
        cin >> temp;
        if(temp == 1){
            cin >> name >> score;
            Function_1(student,name,score);
        }
        else if(temp == 2){
            cin >> name;
            Function_2(student,name);
        }
        else if(temp == 3){
            cin >> name;
            Function_3(student,name);
        }
        else if(temp == 4){
            Function_4(student);
        }
    }
    return 0;
}
