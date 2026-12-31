// Codeforces 10D - LCIS
// https://codeforces.com/problemset/problem/10/D
// Topic: DP, Longest Common Increasing Subsequence
// Complexity: O(n * m)
// Ideia: dp[j] = tamanho da LCIS terminando em b[j], usando os elementos
// de a vistos até agora. Para cada a[i], percorro b guardando o melhor
// dp[j] entre os b[j] < a[i] (cont, ult). Quando a[i] == b[j], estendo
// esse melhor: dp[j] = cont + 1 e pai[j] = ult. A resposta é reconstruída
// a partir do maior dp[j], seguindo o pai.
#include <bits/stdc++.h>
using namespace std;
//#define int long long int
#define pb push_back
#define I insert
#define B begin()
#define E end()
#define sz size()
#define endl '\n'
#define inf (int)1e18
#define left p<<1
#define right (p<<1)|1
#define amem cin.tie(0)->sync_with_stdio(0);
const int mod=1e9+7;

//We seek the perfect algorithm, but life's best answers just don't compile.
//By Xaulin_Du_Grau. ;-;

signed main(){
    amem;
    int n, m;
    cin>>n;
    vector<int> a(n);
    for(int &i: a) cin>>i;
    cin>>m;
    vector<int> b(m);
    for(int &i: b) cin>>i;
    vector<int> dp(m, -1), pai(m, -1);
    for(int i=0 ; i<n ; i++){
        int cont=0, ult=-1;
        for(int j=0 ; j<m ; j++){
            if(a[i]==b[j]){
                if(cont+1>dp[j]){
                    dp[j]=cont+1;
                    pai[j]=ult;
                }
            }
            if(b[j]<a[i]){
                if(dp[j]>cont){
                    cont=dp[j];
                    ult=j;
                }
            }
        }
    }
    int ans=0, idx=-1;
    for(int i=0 ; i<m ; i++){
        if(dp[i]>ans){
            ans=dp[i];
            idx=i;
        }
    }
    vector<int> pqp;
    while(idx!=-1){
        pqp.pb(idx);
        idx=pai[idx];
    }
    reverse(pqp.B, pqp.E);
    cout<<ans<<endl;
    for(int i: pqp) cout<<b[i]<<' ';
    cout<<endl;
    exit (0);
}
