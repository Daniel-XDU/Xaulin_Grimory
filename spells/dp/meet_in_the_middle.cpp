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
 * Conteudo: Meet-in-the-Middle
 *
 * Ideia:
 * Divide o vetor de tamanho `n` em duas metades (`[0, n/2)` e `[n/2, n)`),
 * gera todas as somas de subconjuntos de cada lado em `esq` e `dir`, ordena
 * a metade direita e usa busca binária (`lower_bound` / `upper_bound`) para
 * contar quantas combinações somam exatamente `s` sem precisar de hash.
 *
 * Complexidade:
 * - Tempo: O(2^(n/2) * n).
 * - Espaço: O(2^(n/2)).
 */

signed main(){
    amem;
    int n, s;
    cin>>n>>s;
    vector<int> ve(n);
    for(int &i: ve) cin>>i;
    vector<int> esq, dir;
    auto fufu = [&] (this auto &&fufu, int soma, int i, int fim, auto &quem)->void{
        if(soma>s) return;
        if(i==fim){
            quem.pb(soma);
            return;
        }
        fufu(soma, i+1, fim, quem);
        fufu(soma+ve[i], i+1, fim, quem);
    };
    int m=n/2;
    fufu(0, 0, m, esq);
    fufu(0, m, n, dir);
    sort(dir.B, dir.E);
    int ans=0;
    for(auto &x: esq){
        int falta=s-x;
        auto l=lower_bound(dir.B, dir.E, falta);
        auto r=upper_bound(dir.B, dir.E, falta);
        ans+=(r-l);
    }
    cout<<ans<<endl;
    exit (0);
}
