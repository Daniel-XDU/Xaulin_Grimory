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
 * Conteudo: Segment Tree (Range Sum + Point Update)
 *
 * Ideia:
 * Árvore binária implícita em `seg` (tamanho 4*n) onde cada nó guarda a soma de
 * um intervalo `[l, r]`. Permite atualizar um único índice (`update`) e consultar
 * a soma de qualquer subintervalo `[ql, qr]` (`query`).
 *
 * Complexidade:
 * - Tempo: O(n) para build, O(log n) por update e query.
 * - Espaço: O(n).
 */

signed main(){
    amem;
    int n, q;
    cin>>n>>q;
    vector<int> ve(n), seg(4*n);
    for(int &i: ve) cin>>i;
    auto build = [&] (this auto &&build, int p, int l, int r)->void{
        if(l==r){
            seg[p]=ve[l];
            return;
        }
        int m=(l+r)>>1;
        build(left, l, m);
        build(right, m+1, r);
        seg[p]=seg[left]+seg[right];
    };
    auto update = [&] (this auto &&update, int p, int l, int r, int idx, int val)->void{
        if(l==r){
            seg[p]=val;
            return;
        }
        int m=(l+r)>>1;
        if(idx<=m) update(left, l, m, idx, val);
        else update(right, m+1, r, idx, val);
        seg[p]=seg[left]+seg[right];
    };
    auto query = [&] (this auto &&query, int p, int l, int r, int ql, int qr)->int{
        if(ql>r or qr<l) return 0;
        if(ql<=l and r<=qr) return seg[p];
        int m=(l+r)>>1;
        return query(left, l, m, ql, qr)+query(right, m+1, r, ql, qr);
    };
    build(1, 0, n-1);
    while(q--){
        int op, a, b;
        cin>>op>>a>>b;
        if(op==1) update(1, 0, n-1, a-1, b);
        else cout<<query(1, 0, n-1, a-1, b-1)<<endl;
    }
    exit (0);
}
