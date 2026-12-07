/*小明对数位中含有 2、0、1、9 的数字很感兴趣(不包括前导 0)，在 1 到 40 中这样的数包括 1、2、9、10 至 32、39 和 40，共 28 个，他们的和是 574。
请问，在 1 到 n 中，所有这样的数的和是多少?
输入一行包含两个整数 n。
(对于 20% 的评测用例，1 ≤ n ≤ 10。
对于 50% 的评测用例，1 ≤ n ≤ 100。
对于 80% 的评测用例，1 ≤ n ≤ 1000。
对于所有评测用例，1 ≤ n ≤ 10000。)
输出一行，包含一个整数，表示满足条件的数的和*/

#include <stdio.h>
#include <math.h>
#include <iostream> //这里查了，我忘记cincout的头文件
using namespace std;

int main(){
    int n = 0;
    cin >> n;
    int ct = 0; 
    int sum = 0;
    int i = 0;
    for(; i < n + 1  ; i++){
        int digit = 5;
        if (i / 10000 == 0) digit--;
        if( digit == 4 && i / 1000 == 0) digit--;
        if( digit == 3 && i / 100 == 0) digit--;
        if( digit == 2 && i /10 == 0) digit--;
        cout << "digit = " << digit << endl;
        int  tempi = i;
        for(int t = 0 ; t < digit ; t++){
            ct = tempi % 10;
            cout << "ct = " << ct << endl;
            if(t == digit - 1){
                if(ct == 1 || ct == 2 || ct == 9){
                    sum += i;
                    break;
                }
            }
            else{
                if(ct == 1 || ct == 2 || ct == 9 || ct == 0){
                    sum += i;
                    break;
                }
            }
            tempi = tempi/10; 
        }
        
    }
    cout << sum  << endl;
}