/*
 * Problema: Reachability from the Capital 999E (Kosaraju / SCC)
 *
 * Ideia:
 * Queremos o número mínimo de novas estradas saindo da capital `c` para que todas
 * as cidades fiquem alcançáveis.
 * 1. Usamos o algoritmo de Kosaraju (`dfs1` no grafo original e `dfs2` no grafo
 *    reverso na ordem inversa de término) para encontrar as Componentes Fortemente
 *    Conexas (SCCs) e condensar o grafo em um DAG.
 * 2. Contamos o grau de entrada (`cont`) de cada SCC no DAG condensado observando
 *    arestas que cruzam componentes diferentes (`ko[i] != ko[it]`).
 * 3. Toda SCC com grau de entrada 0 é inalcançável a partir de qualquer outra.
 *    Logo, precisamos de uma nova aresta saindo da capital para cada SCC com
 *    `cont[i] == 0`, exceto a própria componente da capital (`ko[c]`).
 *
 * Complexidade:
 * - Tempo: O(n + m), pelas duas buscas em profundidade e varredura das arestas.
 * - Espaço: O(n + m), para armazenar os grafos `adj` e `reve` e vetores auxiliares.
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
    int n, m, c;
    cin>>n>>m>>c;
    c--;
    vector<vector<int>> adj(n), reve(n);
    for(int i=0 ; i<m ; i++){
        int to, vo;
        cin>>to>>vo;
        to--, vo--;
        adj[to].pb(vo);
        reve[vo].pb(to);
    }
    int time=0;
    vector<int> vis(n), vis2(n), saida;
    auto dfs1 = [&] (this auto &&dfs1, int a)->void{
        vis[a]=true;
        for(auto &i: adj[a]){
            if(vis[i]) continue;
            dfs1(i);
        }
        saida.pb(a);
    };
    for(int i=0 ; i<n ; i++) if(!vis[i]) dfs1(i);
    vector<int> ko(n);
    auto dfs2 = [&] (this auto &&dfs2, int a, int no)->void{
        vis2[a]=true;
        ko[a]=no;
        for(auto &i: reve[a]){
            if(vis2[i]) continue;
            dfs2(i, no);
        }
    };
    reverse(saida.B, saida.E);
    int comp=0;
    for(auto &i: saida){
        if(!vis2[i]) dfs2(i, comp++);
    }
    vector<int> cont(comp);
    for(int i=0 ; i<n ; i++){
        for(auto &it: adj[i]){
            if(ko[i]!=ko[it]) cont[ko[it]]++;
        }
    }
    int ans=0;
    for(int i=0 ; i<comp ; i++){
        if(!cont[i] and i!=ko[c]) ans++;
    }
    cout<<ans<<endl;
    exit (0);
}
