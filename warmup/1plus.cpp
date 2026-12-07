#include <stdio.h>
#include <iostream>

using namespace std;

int main(){
    int n = 0;
    cin >> n ;
    int digit = 0;
    int sum = 0;
    for(int i = 0; i < n + 1 ; i++){
        int ct = i;
        while( ct > 0){
            digit = ct % 10;
            if (digit == 0 ||digit == 1 || digit == 2 || digit == 9){
                sum += i;
                break;
            }
            ct = ct/10;
        }
    }
    cout << sum;
    return 0;
}