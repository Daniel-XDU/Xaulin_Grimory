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
 * Conteudo: Bitmask-DP (Top-Down com memoização)
 *
 * Ideia:
 * Usa uma máscara de `k` bits para representar o subconjunto de elementos já
 * escolhidos/processados. A função `fufu(mask)` testa remover ou adicionar cada
 * bit ativo `i` (`sem = mask ^ (1 << i)`), combinando o custo da transição com
 * o ótimo do subproblema menor e salvando em `dp[mask]`.
 *
 * Complexidade:
 * - Tempo: O(k * 2^k).
 * - Espaço: O(2^k).
 */

signed main(){
    amem;
    int k;
    cin>>k;
    vector<int> dp(1<<k, -1);
    auto fufu = [&] (this auto &&fufu, int mask)->int{
        if(!mask) return 0;
        if(dp[mask]!=-1) return dp[mask];
        int ans=inf;
        int q=__builtin_popcount(mask);
        for(int i=0 ; i<k ; i++){
            if(mask&(1<<i)){
                int sem=mask^(1<<i);
                int custo=0; // adaptar conforme o problema
                ans=min(ans, fufu(sem)+custo*q);
            }
        }
        return dp[mask]=ans;
    };
    cout<<fufu((1<<k)-1)<<endl;
    exit (0);
}
