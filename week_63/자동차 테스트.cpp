// [Codetree] 자동차 테스트 / L11 / Mathematics / 54 ms / 2 MB
/*
    Main Logic

        step 1. 자동차의 연비를 오름차순 정렬한다.

        step 2. 이분탐색으로 중앙값 m의 위치를 찾는다.
            m이 없으면 중앙값으로 나올 수 없으므로 0이다.

        step 3. m보다 작은 자동차와 큰 자동차를 한 대씩 고른다.
            mid는 0부터 시작하므로 왼쪽은 mid대, 오른쪽은 n - mid - 1대이다.
            경우의 수는 mid * (n - mid - 1)이다.
*/

#include<bits/stdc++.h>
using namespace std;

const int MX = 50'000 + 2;
int n,q;
int arr[MX];

int main(void){
    cin.tie(0);
    ios::sync_with_stdio(0);

    cin >> n >> q;
    for(int i = 0 ; i < n ; i ++ ) cin >> arr[i];
    sort(arr,arr+n);

    while(q--){
        int m;
        cin >> m;

        int st = 0;
        int en = n - 1;
        int ans = 0;

        while(st <= en){
            int mid = (st + en) / 2;

            if(arr[mid] == m){
                ans = mid * (n - mid - 1);
                break;
            } else if(arr[mid] < m){
                st = mid + 1;
            } else{
                en = mid - 1;
            }
        }
        cout << ans << '\n';
    }
}
