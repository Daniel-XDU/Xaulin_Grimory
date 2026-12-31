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
 * Conteudo: Segment Tree com Lazy Propagation (Range Add + Range Sum)
 *
 * Ideia:
 * Suporta atualizações em intervalo inteiro `[ql, qr]` sem descer até todas as
 * folhas. Quando um nó está totalmente contido no intervalo, acumulamos o valor
 * em `lazy[p]` e só repassamos (`push`) para os filhos quando precisarmos descer
 * nele em um futuro `update` ou `query`.
 *
 * Complexidade:
 * - Tempo: O(n) para build, O(log n) por update em intervalo e query.
 * - Espaço: O(n).
 */

signed main(){
    amem;
    int n, q;
    cin>>n>>q;
    vector<int> ve(n), seg(4*n), lazy(4*n);
    for(int &i: ve) cin>>i;
    auto push = [&] (int p, int l, int r)->void{
        if(!lazy[p]) return;
        seg[p]+=lazy[p]*(r-l+1);
        if(l!=r){
            lazy[left]+=lazy[p];
            lazy[right]+=lazy[p];
        }
        lazy[p]=0;
    };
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
    auto update = [&] (this auto &&update, int p, int l, int r, int ql, int qr, int val)->void{
        push(p, l, r);
        if(ql>r or qr<l) return;
        if(ql<=l and r<=qr){
            lazy[p]+=val;
            push(p, l, r);
            return;
        }
        int m=(l+r)>>1;
        update(left, l, m, ql, qr, val);
        update(right, m+1, r, ql, qr, val);
        seg[p]=seg[left]+seg[right];
    };
    auto query = [&] (this auto &&query, int p, int l, int r, int ql, int qr)->int{
        push(p, l, r);
        if(ql>r or qr<l) return 0;
        if(ql<=l and r<=qr) return seg[p];
        int m=(l+r)>>1;
        return query(left, l, m, ql, qr)+query(right, m+1, r, ql, qr);
    };
    build(1, 0, n-1);
    while(q--){
        int op;
        cin>>op;
        if(op==1){
            int l, r, val;
            cin>>l>>r>>val;
            update(1, 0, n-1, l-1, r-1, val);
        }
        else{
            int l, r;
            cin>>l>>r;
            cout<<query(1, 0, n-1, l-1, r-1)<<endl;
        }
    }
    exit (0);
}
