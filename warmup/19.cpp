/*
第19题：仓库推箱
来源：自编模拟题。

【题目描述】
仓库是一张 n 行 m 列的地图。机器人每次按指令移动一格，遇到箱子时可以尝试推动它。
地图中的字符含义如下：
  #  墙
  .  普通地面
  T  目标格
  B  一只箱子，箱子所在格原本是普通地面
  S  机器人起点，起点原本是普通地面
地图恰好有一个 S，可以有任意数量的 B 和 T。
目标格与普通地面一样可通行。目标格上的箱子可以继续被推动。

【移动规则】
U、D、L、R 分别表示上、下、左、右。每条指令都从机器人当前所在格出发。
1. 相邻格在地图外或是墙：本条指令无效。
2. 相邻格可通行且没有箱子：机器人进入相邻格。
3. 相邻格有箱子：看箱子沿同一方向再前进一格后的格子。
   如果那个格子在地图内、不是墙、也没有箱子，箱子前进一格，机器人进入箱子的原位置。
   否则本条指令无效。一次指令不能推动两只或更多箱子。
无效指令仍算执行过，机器人和箱子的位置都保持不变，然后继续处理下一条。
墙和目标格的位置始终不变。机器人经过目标格不计入完成数量。

【输入格式】
第一行输入三个整数 n、m、q，分别表示行数、列数、指令条数。
接下来 n 行，每行一个长度为 m 的字符串，表示初始地图。地图行内没有空格。
最后一行一个长度为 q 的字符串，每个字符都是 U、D、L、R 之一。

【输出格式】
第一行输出机器人最终所在的行和列，用空格隔开。行从上到下、列从左到右，均从 1 开始编号。
第二行输出最终有箱子占据的目标格数量。

【数据范围】
1 <= n, m <= 50，1 <= q <= 100000。

【样例输入 1】
1 5 5
SBT.T
RRRRL

【样例输出 1】
1 3
1

【样例输入 2】
4 6 6
######
#SBBT#
#..T.#
######
RRDRUR

【样例输出 2】
3 4
0
*/


#include <iostream>
#include <string>
#include <vector>
using namespace std;

bool location_valid(int n , int m , int row , int col , vector<string> grid){
    if(row < 0 || col < 0 || row == n || col == m ) return false;
    else if(grid[row][col] == '#') return false;
}

int main() {
  int cnt = 0;
  int n , m , time;
  cin >> n >> m >> time;
  int x, y;
  vector<string> grid(n);
  vector<int> target_row;
  vector<int> target_col;
  int row,col;
  for(int i = 0 ; i < n ; i++){
    cin >> grid[i];
    for(int j = 0 ; j < m ; m++){
    if(grid[i][m] == 'S' ) {
      row = i;
      col = m;
    }
    if(grid[i][m] == 'T'){
      target_row.push_back(i);
      target_col.push_back(m);
    }
    }
  }
  int row_gap = 0;
  int col_gap = 0;
  bool move = 1;
  char gapchar;
  int new_row,new_col;
  bool bot_plus,B_plus;
  for(int i = 0 ; i < time ; i++){
    cin >> gapchar;
    if( gapchar == 'U') row_gap == 1;
    else if( gapchar == 'D') row_gap == -1;
    else if ( gapchar == 'L') col_gap == -1;
    else if( gapchar == 'R') col_gap == 1;
    new_col = col + col_gap;
    new_row = row + row_gap;
    bool res = location_valid(n,m,new_row,new_col,grid);
    if(!res) { //bot not move
      row_gap = 0;
      col_gap = 0;
      continue;
    }
    if(res){
      if(grid[new_row][new_col] == 'B' || grid[new_row][new_col] == 'Bplus'){ // box time
      if(grid[new_row][new_col] == 'Bplus') B_plus = 1;
        int Brow = new_row + row_gap; // box new row
        int Bcol = new_col + col_gap; // box new col
        if(grid[new_row][new_col] == 'Bplus') bool get_target = 1;
        bool Bres = location_valid(n,m,Brow,Bcol,grid);
        if (!Bres) //box not move
        { 
          row_gap = 0;
          col_gap = 0;
          Brow = new_row - row_gap; 
          Bcol = new_col - col_gap;
          continue;
        }
        else{ 
          if(grid[Brow][Bcol] == 'B'){ // box and box
            row_gap = 0;
            col_gap = 0;
            Brow = new_row - row_gap;
            Bcol = new_col - col_gap;
            continue;
          }
          //box move and bot move
             else if(grid[Brow][Bcol] == 'T'){ // get target;
              cnt++;
              if(B_plus) cnt--; // Box lose target at first
              grid[Brow][Bcol] = 'Bplus'; //  box with target
              if(B_plus) { // Box lose target at first
                if(bot_plus == 1){ // bot with target
                  grid[row][col] = "T";
                  row = new_row;
                  col = new_col;
                  row_gap = 0;
                  col_gap = 0;
                }
                else{ //bot without target
                  grid[row][col] = ".";
                  row = new_row;
                  col = new_col;
                  row_gap = 0;
                  col_gap = 0;
                }
                bot_plus = 1; // bot with target again;
              }
              else{ //box not target at first
                if(bot_plus == 1){ // bot with target
                  grid[row][col] = "T";
                  row = new_row;
                  col = new_col;
                  row_gap = 0;
                  col_gap = 0;
                }
                else{ //box without target
                  grid[row][col] = ".";
                  row = new_row;
                  col = new_col;
                  row_gap = 0;
                  col_gap = 0;
                }
                }
             }
            }
            else if(grid[Brow][Bcol] == '.'){ // not get target;
            {
              if(B_plus) { // Box lose target at first
                if(bot_plus == 1){ // bot with target
                  grid[row][col] = "T";
                  row = new_row;
                  col = new_col;
                  row_gap = 0;
                  col_gap = 0;
                }
                else{ //box without target
                  grid[row][col] = ".";
                  row = new_row;
                  col = new_col;
                  row_gap = 0;
                  col_gap = 0;
                }
                bot_plus = 1; // bot with target again;
              else{ //box not target at first
                IFf(bot_plus == 1){ // bot with target
                  grid[row][col] = "T";
                  row = new_row;
                  col = new_col;
                  row_gap = 0;
                  col_gap = 0;
                }
                else{ //box without target
                  grid[row][col] = ".";
                  row = new_row;
                  col = new_col;
                  row_gap = 0;
                  col_gap = 0;
                }
            }

            }
        }
      }
      else{ // only robot move
      if(grid[new_row][new_col] == 'T'){ // bot get target
        if(bot_plus) { // bot with target 
          grid[row][col] = "T";
          row = new_row;
          col = new_col;
          row_gap = 0;
          col_gap = 0;
        }
        else{ // box without target
          grid[row][col] = ".";
                  row = new_row;
                  col = new_col;
                  row_gap = 0;
                  col_gap = 0;
        }
        bot_plus = 1;
      }
        else{ // bot not get target
      if(bot_plus) { // bot with target 
          grid[row][col] = "T";
          row = new_row;
          col = new_col;
          row_gap = 0;
          col_gap = 0;
        }
        else{ // box without target
          grid[row][col] = ".";
                  row = new_row;
                  col = new_col;
                  row_gap = 0;
                  col_gap = 0;
        }
        }
      }
    }
  }
  cout >> row >> col >> end;
  cout >> cnt;
    return 0;
}
