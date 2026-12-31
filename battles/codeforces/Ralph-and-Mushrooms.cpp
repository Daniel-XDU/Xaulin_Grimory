/*
 * Problema: Ralph and Mushrooms 894E (Kosaraju / SCC + DP em DAG)
 *
 * Ideia:
 * Dentro de uma mesma Componente Fortemente Conexas (SCC), podemos revisitar qualquer
 * aresta até que seus cogumelos se esgotem; já entre SCCs diferentes, cada aresta é
 * cruzada no máximo uma vez.
 * 1. `conta(x)` calcula o máximo de cogumelos coletáveis em uma aresta de valor inicial
 *    `x`, onde na k-ésima passagem (k >= 0) coleta-se x - k*(k+1)/2. Usamos busca
 *    binária para achar o maior `ans` com ans*(ans+1)/2 <= x e fechamos a soma pela
 *    fórmula analítica: (ans+1)*x - ans*(ans+1)*(2*ans+4)/12.
 * 2. Aplicamos Kosaraju (`dfs1` e `dfs2`) para encontrar as SCCs e condensar o grafo
 *    em um DAG (`dag`). Arestas internas (`ko[i] == ko[j]`) somam `conta(k)` em
 *    `sum[ko[i]]`; arestas externas entram no `dag` com peso simples `k`.
 * 3. `fufu(i)` faz uma DP com memoização sobre o DAG partindo de `ko[s]`, escolhendo
 *    o caminho de maior soma total entre componentes e arestas de transição.
 *
 * Complexidade:
 * - Tempo: O(n + m * log R), onde R = 20000 (limite da busca binária em `conta`).
 *          Na prática, como log2(20000) é constante, fica O(n + m).
 * - Espaço: O(n + m), para armazenar `adj`, `reve`, `dag` e os vetores auxiliares.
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
