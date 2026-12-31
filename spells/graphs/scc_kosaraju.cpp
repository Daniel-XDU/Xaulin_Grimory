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
 * Conteudo: SCC (Kosaraju) + Grafo Condensado (DAG)
 *
 * Ideia:
 * Encontra as Componentes Fortemente Conexas (SCCs) de um grafo direcionado em
 * duas DFS: `dfs1` no grafo original salvando a ordem de término em `out`, e
 * `dfs2` no grafo reverso percorrendo `out` invertido. Em seguida, `ko[u]` guarda
 * o ID da componente de `u` (já em ordem topológica), permitindo montar o DAG
 * condensado entre componentes distintas.
 *
 * Complexidade:
 * - Tempo: O(n + m).
 * - Espaço: O(n + m).
 */

signed main(){
    amem;
    int n, m;
    cin>>n>>m;
    vector<vector<int>> adj(n), reve(n);
    for(int i=0 ; i<m ; i++){
        int to, vo;
        cin>>to>>vo;
        to--, vo--;
        adj[to].pb(vo);
        reve[vo].pb(to);
    }
    vector<int> vis1(n), vis2(n), out, ko(n);
    auto dfs1 = [&] (this auto &&dfs1, int a)->void{
        vis1[a]=true;
        for(auto &i: adj[a]){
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
    int comp=0;
    for(auto &i: out){
        if(!vis2[i]) dfs2(i, comp++);
    }
    vector<vector<int>> dag(comp);
    vector<int> in_deg(comp);
    for(int i=0 ; i<n ; i++){
        for(auto &it: adj[i]){
            if(ko[i]!=ko[it]){
                dag[ko[i]].pb(ko[it]);
                in_deg[ko[it]]++;
            }
        }
    }
    exit (0);
}
