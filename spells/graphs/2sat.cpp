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
 * Conteudo: 2-SAT (com Kosaraju / SCC)
 *
 * Ideia:
 * Cada variável booleana `x` gera dois nós: `2*x` (true) e `2*x + 1` (false),
 * alternados via `^ 1`. As cláusulas viram implicações no grafo (`a -> b`).
 * Rodamos Kosaraju para obter as SCCs em `ko`: existe solução se e somente se
 * `ko[2*i] != ko[2*i+1]` para todo `i`. Como `ko` sai em ordem topológica,
 * a atribuição válida é `ans[i] = (ko[2*i] > ko[2*i+1])`.
 *
 * Complexidade:
 * - Tempo: O(n + m), onde `n` é o número de variáveis e `m` o de cláusulas.
 * - Espaço: O(n + m).
 */

signed main(){
    amem;
    int n, m;
    cin>>n>>m;
    vector<vector<int>> adj(2*n), reve(2*n);
    auto add_imp = [&] (int a, int b)->void{
        adj[a].pb(b);
        reve[b].pb(a);
    };
    auto add_or = [&] (int a, int b)->void{
        add_imp(a^1, b);
        add_imp(b^1, a);
    };
    auto add_xor = [&] (int a, int b)->void{
        add_or(a, b);
        add_or(a^1, b^1);
    };
    auto add_eq = [&] (int a, int b)->void{
        add_or(a, b^1);
        add_or(a^1, b);
    };
    // Exemplo de leitura de clausulas (use add_or / add_xor / add_eq conforme o problema)
    for(int i=0 ; i<m ; i++){
        int a, b;
        cin>>a>>b;
        a--, b--;
        add_or(a*2, b*2);
    }
    vector<int> vis1(2*n), vis2(2*n), out, ko(2*n);
    auto dfs1 = [&] (this auto &&dfs1, int a)->void{
        vis1[a]=true;
        for(auto &i: adj[a]){
            if(!vis1[i]) dfs1(i);
        }
        out.pb(a);
    };
    for(int i=0 ; i<2*n ; i++){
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
    for(auto &i: out){
        if(!vis2[i]) dfs2(i, no++);
    }
    vector<int> ans(n);
    for(int i=0 ; i<n ; i++){
        if(ko[i<<1]==ko[(i<<1)|1]){
            cout<<"IMPOSSIBLE"<<endl;
            return 0;
        }
        ans[i]=(ko[i<<1]>ko[(i<<1)|1]);
    }
    exit (0);
}
