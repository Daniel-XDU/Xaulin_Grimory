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
 * Conteudo: Segment Tree Persistente (Path Copying)
 *
 * Ideia:
 * Permite manter todas as versões anteriores da árvore após cada modificação.
 * Em um `update`, apenas os O(log n) nós no caminho da raiz até a folha alterada
 * são clonados; o filho inalterado continua apontando para a versão antiga.
 * Cada versão tem sua raiz guardada em `roots`.
 *
 * Complexidade:
 * - Tempo: O(n) para build, O(log n) por update e query em qualquer versão.
 * - Espaço: O(n + Q log n), onde Q é o número de updates.
 */

struct node{
    int val=0, esq=-1, dir=-1;
};

signed main(){
    amem;
    int n, q;
    cin>>n>>q;
    vector<int> ve(n);
    for(int &i: ve) cin>>i;
    vector<node> seg;
    auto new_node = [&] (int val=0, int esq=-1, int dir=-1)->int{
        seg.pb({val, esq, dir});
        return (int)seg.sz-1;
    };
    auto build = [&] (this auto &&build, int l, int r)->int{
        if(l==r) return new_node(ve[l]);
        int m=(l+r)>>1;
        int e=build(l, m);
        int d=build(m+1, r);
        return new_node(seg[e].val+seg[d].val, e, d);
    };
    auto update = [&] (this auto &&update, int prev, int l, int r, int idx, int val)->int{
        if(l==r) return new_node(val);
        int m=(l+r)>>1;
        int e=seg[prev].esq, d=seg[prev].dir;
        if(idx<=m) e=update(e, l, m, idx, val);
        else d=update(d, m+1, r, idx, val);
        return new_node(seg[e].val+seg[d].val, e, d);
    };
    auto query = [&] (this auto &&query, int p, int l, int r, int ql, int qr)->int{
        if(p==-1 or ql>r or qr<l) return 0;
        if(ql<=l and r<=qr) return seg[p].val;
        int m=(l+r)>>1;
        return query(seg[p].esq, l, m, ql, qr)+query(seg[p].dir, m+1, r, ql, qr);
    };
    vector<int> roots;
    roots.pb(build(0, n-1));
    while(q--){
        int op;
        cin>>op;
        if(op==1){
            int v, idx, val;
            cin>>v>>idx>>val;
            roots.pb(update(roots[v], 0, n-1, idx-1, val));
        }
        else{
            int v, l, r;
            cin>>v>>l>>r;
            cout<<query(roots[v], 0, n-1, l-1, r-1)<<endl;
        }
    }
    exit (0);
}
