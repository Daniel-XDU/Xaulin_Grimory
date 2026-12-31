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
 * Conteudo: SOS-DP (Sum Over Subsets)
 *
 * Ideia:
 * Dado um vetor `dp` indexado por bitmasks de `k` bits, acumula em `dp[mask]`
 * a soma dos valores de todos os subconjuntos de `mask` (submask ⊆ mask).
 * O laço externo fixa o bit `i` e o interno propaga os subconjuntos que não têm
 * o bit `i` para os que têm, evitando contagem duplicada.
 *
 * Complexidade:
 * - Tempo: O(k * 2^k).
 * - Espaço: O(2^k).
 */

signed main(){
    amem;
    int n, k;
    cin>>n>>k;
    vector<int> dp(1<<k);
    for(int i=0 ; i<n ; i++){
        int mask;
        cin>>mask;
        dp[mask]++;
    }
    for(int i=0 ; i<k ; i++){
        for(int mask=0 ; mask<(1<<k) ; mask++){
            if(mask&(1<<i)){
                dp[mask]+=dp[mask^(1<<i)];
            }
        }
    }
    // dp[mask] agora guarda a soma de todos os subconjuntos de mask
    exit (0);
}
