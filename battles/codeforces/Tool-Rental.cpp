/*
 * Problema: Tool Rental 2305H (Inclusão-Exclusão + SOS DP + Bitmask DP)
 *
 * Ideia:
 * Queremos escolher a ordem ideal de aquisição das `k` ferramentas para minimizar
 * o custo total ponderado pela quantidade de ferramentas já compradas (`q`).
 * 1. Para cada índice `i`, marcamos em `cont` com inclusão-exclusão:
 *    +1 em `ve[i]`, +1 em `va[i]` e -1 em `ve[i] | va[i]`.
 * 2. Após aplicar SOS DP (Sum Over Subsets), `cont[mask]` guarda exatamente quantos
 *    pares `(ve[i], va[i])` têm pelo menos uma das duas opções totalmente contida
 *    em `mask` (já que [ve ⊆ mask] + [va ⊆ mask] - [(ve | va) ⊆ mask] vale 1 se e
 *    somente se `ve ⊆ mask` ou `va ⊆ mask`).
 * 3. `fufu(mask)` faz uma Bitmask DP com memoização escolhendo qual ferramenta `i`
 *    será adicionada por último ao conjunto `sem = mask ^ (1 << i)`. As `nova`
 *    opções recém-desbloqueadas (`cont[mask] - cont[sem]`) são multiplicadas por
 *    `q = __builtin_popcount(mask)`.
 *
 * Complexidade (por caso de teste):
 * - Tempo: O(n + k * 2^k), pela inclusão-exclusão, SOS DP e transições da Bitmask DP.
 * - Espaço: O(n + 2^k), para os vetores `ve`, `va`, `cont` e `dp`.
 */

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

struct pt{
    long long x, y;
    pt(long long x_ = 0, long long y_ = 0) : x(x_), y(y_) {}
    pt operator -(pt fds) const{
        return pt(x-fds.x, y-fds.y);
    }
    pt operator +(pt fds) const{
        return pt(x+fds.x, y+fds.y);
    }
    long long operator ^(pt fds) const{//produto vetorial cross
        return (x*fds.y - y*fds.x);
    }
    long long operator *(pt fds) const{//produto escalar(projeçao)
        return (x*fds.x + y*fds.y);
    }
};

istream &operator >>(istream &in, pt &p){
    in>>p.x>>p.y;
    return in;
}
ostream &operator <<(ostream &out, pt &p){
    out<<p.x<<' '<<p.y;
    return out;
}

signed main(){
    amem;
    int t;
    cin>>t;
    while(t--){
        int n, k;
        cin>>n>>k;
        vector<int> ve(n), va(n);
        for(int &i: ve) cin>>i;
        for(int &i: va) cin>>i;
        vector<int> cont(1<<k);
        for(int i=0 ; i<n ; i++){
            cont[ve[i]]++;
            cont[va[i]]++;
            cont[ve[i]|va[i]]--;
        }
        for(int i=0 ; i<k ; i++){
            for(int mask=0 ; mask<(1<<k) ; mask++){
                if(mask&(1<<i)){
                    cont[mask]+=cont[mask^(1<<i)];
                }
            }
        }
        vector<int> dp(1<<k, -1);
        auto fufu = [&] (this auto &&fufu, int mask)->int{
            if(!mask) return 0;
            if(dp[mask]!=-1) return dp[mask];
            int ans=inf;
            int q=__builtin_popcount(mask);
            for(int i=0 ; i<k ; i++){
                if(mask&(1<<i)){
                    int sem=mask^(1<<i);
                    int nova=abs(cont[mask]-cont[sem]);
                    ans=min(ans, fufu(sem)+nova*q);
                }
            }
            return dp[mask]=ans;
        };
        cout<<fufu((1<<k)-1)<<endl;
    }
    exit (0);
}
