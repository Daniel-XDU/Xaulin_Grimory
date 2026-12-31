/*
 * Problema: Cards and Joy 999F (DP com memoização / Independência por cor)
 *
 * Ideia:
 * Como cada jogador só ganha alegria com o seu próprio número favorito, podemos
 * resolver cada valor de carta de forma totalmente independente e somar os resultados.
 * 1. Contamos quantas cartas de cada valor existem (`cnt[i]`) e quantos jogadores
 *    preferem cada valor (`pessoas[i]`).
 * 2. Definimos `dp[i][j]` como a alegria máxima ao distribuir `j` cartas iguais entre
 *    `i` jogadores que têm esse valor como favorito. A tabela `dp` é reaproveitada
 *    entre todos os valores, pois a transição depende apenas das quantidades `i` e `j`.
 * 3. `fufu(i, j)` testa entregar `fds` cartas (`0 <= fds <= min(k, j)`) para um jogador,
 *    somando `happy[fds]` com o melhor resultado para `i - 1` jogadores e `j - fds` cartas.
 * 4. Por fim, somamos `fufu(pessoas[i], min(cnt[i], pessoas[i] * k))` para todo valor
 *    `i` desejado por pelo menos um jogador.
 *
 * Complexidade:
 * - Tempo: O(n² * k² + V), onde V = 10^5 é o limite dos valores das cartas
 *          (O(n² * k) estados com transição em O(k)).
 * - Espaço: O(n² * k + V), para a tabela `dp` e os vetores de frequência.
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
    auto conta = [&] (int x)->int{
        int l=0, r=20000;
        int ans=0;
        while(l<r){
            int m=(l+r)>>1;
            if(m*(m+1)/2<=x){
                ans=m;
                l=m+1;
            }
            else r=m;
        }
        return (ans+1)*x-ans*(ans+1)*(2*ans+4)/12;
    };
    int n, m;
    cin>>n>>m;
    vector<vector<pair<int, int>>> adj(n);
    vector<vector<int>> reve(n);
    for(int i=0 ; i<m ; i++){
        int to, vo, p;
        cin>>to>>vo>>p;
        to--, vo--;
        adj[to].pb({vo, p});
        reve[vo].pb(to);
    }
    vector<int> ko(n), out, vis1(n), vis2(n);
    int time=0;
    auto dfs1 = [&] (this auto &&dfs1, int a)->void{
        vis1[a]=true;
        for(auto &[i, j]: adj[a]){
            if(!vis1[i]) dfs1(i);
        }
        out.pb(a);
    };
    for(int i=0 ; i<n ; i++){
        if(!vis1[i]) dfs1(i);
    }
    auto dfs2 = [&] (this auto &&dfs2, int a, int no)->void{
        vis2[a]=true;
        ko[a]=no;
        for(auto &i: reve[a]){
            if(!vis2[i]) dfs2(i, no);
        }
    };
    reverse(out.B, out.E);
    int no=0;
    for(auto &i: out) if(!vis2[i]) dfs2(i, no++);
    vector<int> sum(no);
    vector<vector<pair<int, int>>> dag(no);
    for(int i=0 ; i<n ; i++){
        for(auto &[j, k]: adj[i]){
            if(ko[i]==ko[j]){
                sum[ko[i]]+=conta(k);
            }
            else dag[ko[i]].pb({ko[j], k});
        }
    }
    int s;
    cin>>s;
    s--;
    vector<int> dp(no, -1);
    auto fufu = [&] (this auto &&fufu, int i)->int{
        if(dp[i]!=-1) return dp[i];
        int fds=0;
        for(auto &[j, k]: dag[i]){
            fds=max(fds, fufu(j)+k);
        }
        return dp[i]=fds+sum[i];
    };
    cout<<fufu(ko[s])<<endl;
    exit (0);
}
