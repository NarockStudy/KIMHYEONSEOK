// [Codetree] 격자 숫자 놀이 / L12 / 시뮬레이션 / 14 ms / 0 MB
/*
    Main Logic
1. 행 >= 열 , 빈도 수 적음, 숫자 작음 정렬. 이후 숫자 출력, 출현 빈도 수.
2. 열 < 행 , 빈도 수 적음, 숫자 작음 정렬,  이후 숫자 출력, 출현 빈도 수.
3. 격자가 100이 넘어가면, 격자100만 유지 
*/

#include<bits/stdc++.h>
using namespace std;

#define X first
#define Y second

const int n = 3;
// const int MX = 100 * 2 + 50;
const int MX = 105;
int r, c, k;

int mx_r, mx_c;
int arr[MX][MX];
int tmp_arr[MX][MX];

int ans = -1;

void print_arr(int tmp[MX][MX]);

void rot_all(){
    // 회전 
    fill(&tmp_arr[0][0], &tmp_arr[0][0] + MX * MX, 0);
    for(int i = 1; i <= mx_r; i++){
        for(int j = 1; j <= mx_c; j++){
            tmp_arr[j][i] = arr[i][j];
        }
    }

    // mx_r,mx_c 도 변경
    swap(mx_r, mx_c);

    for(int i = 1; i <= 100; i++){
        for(int j = 1; j <= 100; j++){
            arr[i][j] = tmp_arr[i][j];
        }
    }
}


int main(void){
    cin.tie(0);
    ios::sync_with_stdio(0);
    
    cin >> r >> c >> k; 
    for(int i = 1; i <= n ; i ++){
        for(int j = 1; j <= n; j++){
            cin >> arr[i][j];
        }
    }
    mx_r = mx_c = n;
    
    // debug
    // print_arr(arr);
    // cout << r << ' ' << c << ' ' << k << '\n';

    if(arr[r][c] == k){
        cout << 0;
        return 0;
    }

    for(int t = 1; t <= 100; t++){

        // if(mx_r < mx_c)  rot_all();
        bool rotated = false;
        if(mx_r < mx_c){
            rot_all();
            rotated = true;
        }

        int new_mx_c = 0;
        fill(&tmp_arr[0][0], &tmp_arr[0][0] + MX * MX, 0);

        for(int i = 1 ; i <= mx_r; i ++){
            map<int,int> tmp_mp;
            for(int j = 1 ; j <= mx_c; j ++){
                if(arr[i][j] == 0) continue;
                tmp_mp[arr[i][j]]++;
            }
            vector<pair<int,int>> tmp_vec(tmp_mp.begin(),tmp_mp.end());
            sort(tmp_vec.begin(),tmp_vec.end(),[](const pair<int,int>& a, const pair<int,int>& b){
                if(a.Y != b.Y) return a.Y < b.Y;
                return a.X  < b.X;
            });

            // debug
            // for(auto v : tmp_vec) cout << v.X << ' ' << v.Y << '\n';
            // break;

            // for(int i = 1 ; i <=)
            int idx = 1;
            for(auto& v : tmp_vec){
                if(idx > 100) break;
                tmp_arr[i][idx++] = v.X;
                if(idx > 100) break;
                tmp_arr[i][idx++] = v.Y;
            }
            new_mx_c = max(new_mx_c, idx - 1);
        }
    
        // break;

        mx_c = new_mx_c;
        for(int i = 1; i <= 100; i++){
            for(int j = 1; j <= 100; j++){
                arr[i][j] = tmp_arr[i][j];
            }
        }

        if(rotated){
            rot_all();
        }

        if(arr[r][c] == k) {
            ans = t;
            break;
        }
    }

    cout << ans;
}


void print_arr(int tmp[MX][MX]){
    for(int i = 1 ; i <= mx_r; i ++){
        for(int j = 1; j <= mx_c; j ++){
            cout << arr[i][j] << ' ';
        }
        cout << '\n';
    }
    cout << '\n';
}