#include <bits/stdc++.h>
using namespace std;
#define int long long int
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

/*
 * Conteudo: LIS (Longest Increasing Subsequence)
 *
 * Ideia:
 * Mantém o vetor `lis` onde `lis[i]` guarda o menor valor final possível de uma
 * subsequência crescente de tamanho `i + 1`. Para cada elemento `x`:
 * - `lower_bound`: LIS estritamente crescente (`<`).
 * - `upper_bound`: LIS não-decrescente / LNDS (`<=`).
 * Ao final, `lis.sz` é o tamanho da maior subsequência.
 *
 * Complexidade:
 * - Tempo: O(n log n).
 * - Espaço: O(n).
 */

signed main(){
    amem;
    int n;
    cin>>n;
    vector<int> ve(n);
    for(int &i: ve) cin>>i;
    vector<int> lis;
    for(auto &x: ve){
        auto it=lower_bound(lis.B, lis.E, x); // troque para upper_bound se permitir iguais
        if(it==lis.E) lis.pb(x);
        else *it=x;
    }
    cout<<lis.sz<<endl;
    exit (0);
}
