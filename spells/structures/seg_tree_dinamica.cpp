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
 * Conteudo: Segment Tree Dinâmica (Sparse / Criação sob Demanda)
 *
 * Ideia:
 * Usada quando o domínio `[L, R]` é muito grande (ex: até 10^9 ou 10^18), mas o
 * número de updates é pequeno. Os nós só são criados em `seg` quando realmente
 * visitados em um `update`, usando índices `esq` e `dir` no lugar de `2*p` e `2*p+1`.
 *
 * Complexidade:
 * - Tempo: O(log R) por update e query, onde R é o tamanho do domínio.
 * - Espaço: O(Q log R), onde Q é a quantidade de updates.
 */

struct node{
    int val=0, esq=-1, dir=-1;
};

signed main(){
    amem;
    int q;
    cin>>q;
    int L=0, R=1e9;
    vector<node> seg;
    auto new_node = [&] ()->int{
        seg.pb(node());
        return (int)seg.sz-1;
    };
    int root=new_node();
    auto update = [&] (this auto &&update, int p, int l, int r, int idx, int val)->void{
        if(l==r){
            seg[p].val+=val;
            return;
        }
        int m=l+(r-l)/2;
        if(idx<=m){
            if(seg[p].esq==-1){
                int id=new_node();
                seg[p].esq=id;
            }
            update(seg[p].esq, l, m, idx, val);
        }
        else{
            if(seg[p].dir==-1){
                int id=new_node();
                seg[p].dir=id;
            }
            update(seg[p].dir, m+1, r, idx, val);
        }
        int vl=(seg[p].esq==-1 ? 0 : seg[seg[p].esq].val);
        int vr=(seg[p].dir==-1 ? 0 : seg[seg[p].dir].val);
        seg[p].val=vl+vr;
    };
    auto query = [&] (this auto &&query, int p, int l, int r, int ql, int qr)->int{
        if(p==-1 or ql>r or qr<l) return 0;
        if(ql<=l and r<=qr) return seg[p].val;
        int m=l+(r-l)/2;
        return query(seg[p].esq, l, m, ql, qr)+query(seg[p].dir, m+1, r, ql, qr);
    };
    while(q--){
        int op, a, b;
        cin>>op>>a>>b;
        if(op==1) update(root, L, R, a, b);
        else cout<<query(root, L, R, a, b)<<endl;
    }
    exit (0);
}
