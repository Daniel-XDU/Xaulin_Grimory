/*
 * Problema: The Door Problem 776D (2-SAT com Kosaraju / SCC)
 *
 * Ideia:
 * Cada porta é controlada por exatamente dois interruptores (`in[i][0]` e `in[i][1]`).
 * Modelamos o problema como um 2-SAT, onde cada interruptor `x` tem dois nós:
 * `2*x` (acionado / verdadeiro) e `2*x + 1` (não acionado / falso, obtido via `^ 1`).
 * 1. Para cada porta `i`, adicionamos as implicações no grafo:
 *    - Se `ve[i] == 1` (já aberta), os dois interruptores precisam ter o mesmo estado
 *      (`a <-> b`), adicionando `a->b`, `b->a`, `~a->~b` e `~b->~a`.
 *    - Se `ve[i] == 0` (trancada), os dois interruptores precisam ter estados opostos
 *      (`a <-> ~b`), adicionando `a->~b`, `b->~a`, `~a->b` e `~b->a`.
 * 2. Aplicamos o algoritmo de Kosaraju (`dfs1` no grafo `adj` e `dfs2` no grafo
 *    reverso `reve` na ordem inversa de término) para encontrar as Componentes
 *    Fortemente Conexas (SCCs) em `ko`.
 * 3. Existe solução se e somente se nenhum interruptor compartilhar a mesma SCC com
 *    sua negação (`ko[a] == ko[a^1]` ou `ko[b] == ko[b^1]`).
 *
 * Complexidade:
 * - Tempo: O(n + m), já que o grafo tem 2*m vértices e 4*n arestas.
 * - Espaço: O(n + m), para armazenar `in`, `adj`, `reve` e os vetores auxiliares.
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
    int n, m;
    cin>>n>>m;
    vector<int> ve(n);
    for(auto &i: ve) cin>>i;
    vector<vector<int>> in(n);
    for(int i=0 ; i<m ; i++){
        int j;
        cin>>j;
        while(j--){
            int a;
            cin>>a;
            in[a-1].pb(i);
        }
    }
    vector<vector<int>> adj(2*m+1), reve(2*m+1);
    for(int i=0 ; i<n ; i++){
        //x = 2* in -x 2*in+1
        int a=in[i][0]*2, b=in[i][1]*2;
        if(ve[i]){//abre abre ou fecha fehca -a ou b e -b ou a
            adj[a].pb(b);
            adj[b].pb(a);
            adj[a^1].pb(b^1);
            adj[b^1].pb(a^1);
        }
        else{
            adj[a].pb(b^1);
            adj[b].pb(a^1);
            adj[a^1].pb(b);
            adj[b^1].pb(a);
        }
    }
    for(int i=0 ; i<2*m ; i++){
        for(auto &it: adj[i]){
            reve[it].pb(i);
        }
    }
    vector<int> ko(2*m+1), out, vis1(2*m+1), vis2(2*m+1);
    auto dfs1 = [&] (this auto &&dfs1, int a)->void{
        vis1[a]=true;
        for(auto &i: adj[a]){
            if(!vis1[i]) dfs1(i);
        }
        out.pb(a);
    };
    for(int i=0 ; i<2*m ; i++) if(!vis1[i]) dfs1(i);
    auto dfs2 = [&] (this auto &&dfs2, int a, int no)->void{
        vis2[a]=true;
        ko[a]=no;
        for(auto &i: reve[a]) if(!vis2[i]) dfs2(i, no);
    };
    reverse(out.B, out.E);
    int no=0;
    for(auto &i: out) if(!vis2[i]) dfs2(i, no++);
    for(int i=0 ; i<n ; i++){
        int a=in[i][0]*2, b=in[i][1]*2;
        if(ko[a]==ko[a^1] or ko[b]==ko[b^1]){
            cout<<"NO"<<endl;
            return 0;
        }
    }
    cout<<"YES"<<endl;
    exit (0);
}
