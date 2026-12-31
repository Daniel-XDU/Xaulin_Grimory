/*
 * Problema: Ring-Road-2 27D (2-SAT com Kosaraju / SCC)
 *
 * Ideia:
 * Cada nova estrada conecta duas cidades em um anel e deve ficar do lado de dentro
 * ('i') ou do lado de fora ('o') sem cruzar nenhuma outra.
 * 1. Normalizamos cada estrada para ter `a < b`. Duas estradas `(a, b)` e `(c, d)`
 *    se cruzam caso colocadas no mesmo lado se e somente se seus extremos se
 *    intercalam (`c < a < d < b` ou `a < c < b < d`).
 * 2. Modelamos como 2-SAT, onde `2*i` representa a estrada `i` fora ('o') e `2*i + 1`
 *    representa dentro ('i'). Sempre que duas estradas se cruzam, forçamos lados
 *    opostos adicionando as implicações `a1 -> ~b1`, `b1 -> ~a1`, `~a1 -> b1` e
 *    `~b1 -> a1`.
 * 3. Aplicamos Kosaraju (`dfs1` e `dfs2`) para achar as Componentes Fortemente
 *    Conexas (`ko`) em ordem topológica. Se alguma estrada estiver na mesma SCC que
 *    sua negação (`ko[2*i] == ko[2*i+1]`), imprimimos "Impossible". Caso contrário,
 *    escolhemos 'o' se `ko[2*i] > ko[2*i+1]` e 'i' caso contrário.
 *
 * Complexidade:
 * - Tempo: O(m²), para checar todos os pares de estradas e rodar o Kosaraju no grafo
 *          resultante (que tem 2*m vértices e até O(m²) arestas).
 * - Espaço: O(m²) no pior caso, para armazenar `adj` e `reve`.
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
    vector<pair<int, int>> ve(m);
    for(auto &[i, j]: ve){
        cin>>i>>j;
        i--, j--;
        if(i>j) swap(i, j);
    }
    vector<vector<int>> adj(2*m+1), reve(2*m+1);
    for(int i=0 ; i<m ; i++){
        for(int j=i+1 ; j<m ; j++){
            auto [a, b]=ve[i];
            auto [c, d]=ve[j];
            int a1=i*2, b1=j*2;
            if(d>a and d<b and c<a){
                adj[a1].pb(b1^1);
                adj[b1].pb(a1^1);
                adj[a1^1].pb(b1);
                adj[b1^1].pb(a1);
            }
            else if(c>a and c<b and d>b){
                adj[a1].pb(b1^1);
                adj[b1].pb(a1^1);
                adj[a1^1].pb(b1);
                adj[b1^1].pb(a1);
            }
        }
    }
    for(int i=0 ; i<2*m ; i++){
        for(auto it: adj[i]) reve[it].pb(i);
    }
    vector<int> ko(2*m+1), out, vis1(2*m+1), vis2(2*m+1);
    auto dfs1=[&] (this auto &&dfs1, int a)->void{
        vis1[a]=true;
        for(auto &i: adj[a]) if(!vis1[i]) dfs1(i);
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
    for(auto it: out) if(!vis2[it]) dfs2(it, no++);
    vector<char> ans(m);
    for(int i=0 ; i<m ; i++){
        if(ko[i<<1]==ko[(i<<1)|1]){
            cout<<"Impossible"<<endl;
            return 0;
        }
        if(ko[i<<1]>ko[(i<<1)|1]) ans[i]='o';
        else ans[i]='i';
    }
    for(auto it: ans) cout<<it;
    cout<<endl;
    exit (0);
}
