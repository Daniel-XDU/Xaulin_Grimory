#include <bits/stdc++.h>
using namespace std;
#define int long long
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
 * Conteudo: Segment Tree Dinamica com Lazy Propagation (Otimizada em Memoria)
 *
 * Ideia:
 * Suporta Range Add e Range Sum em dominios gigantes (ex: [0, 1e9]) sem
 * compressao de coordenadas e sem estourar memoria:
 * 1. Usa `int32_t`/`uint32_t` no `node` (24 bytes com alinhamento) e
 *    `seg.reserve(...)` para evitar realocacoes do vector.
 * 2. Na `query`, o `lazy` e acumulado no parametro `ac` ao descer na arvore,
 *    evitando dar `push` e criar nos novos durante consultas.
 *
 * Obs: Se a soma de `lazy` em um mesmo no puder passar de ~4e9, troque
 * `uint32_t lazy` por `int lazy`. Se o limite de memoria for apertado, ajuste
 * o valor do `seg.reserve(...)` (7.8e6 nos ~ 187 MB).
 *
 * Complexidade:
 * - Tempo: O(log R) por update e query, onde R é o tamanho do dominio.
 * - Espaço: O(N log R) nos criados apenas pelos updates (queries nao alocam).
 */

struct node{
    int sum=0;
    uint32_t lazy=0;
    int32_t esq=-1;
    int32_t dir=-1;
};

vector<node> seg;

signed main(){
    amem;
    seg.reserve(7800000);
    auto create = [&] ()->int32_t{
        seg.pb(node());
        return (int32_t)seg.sz-1;
    };
    int32_t root=create();
    auto espalha = [&] (int32_t p, int32_t l, int32_t r)->void{
        if(seg[p].lazy==0) return;
        uint32_t fds=seg[p].lazy;
        seg[p].sum+=seg[p].lazy*(r-l+1ll);
        seg[p].lazy=0;
        if(l==r) return;
        if(seg[p].esq==-1) seg[p].esq=create();
        if(seg[p].dir==-1) seg[p].dir=create();
        seg[seg[p].esq].lazy+=fds;
        seg[seg[p].dir].lazy+=fds;
    };
    auto up = [&] (this auto &&up, int32_t p, int32_t l, int32_t r, int32_t i, int32_t j, int32_t x)->int{
        if(r<i or l>j) return seg[p].sum+seg[p].lazy*(r-l+1ll);
        if(l>=i and r<=j){
            seg[p].lazy+=x;
            return seg[p].sum+seg[p].lazy*(r-l+1ll);
        }
        espalha(p, l, r);
        int32_t m=l+((r-l)>>1);
        int la=(seg[p].esq!=-1 ? seg[seg[p].esq].sum+seg[seg[p].esq].lazy*(m-l+1ll) : 0);
        int ca=(seg[p].dir!=-1 ? seg[seg[p].dir].sum+seg[seg[p].dir].lazy*(r-(m+1)+1ll) : 0);
        if(seg[p].esq==-1 and m>=i){
            int32_t fds=create();
            seg[p].esq=fds;
        }
        if(seg[p].dir==-1 and m+1<=j){
            int32_t fds=create();
            seg[p].dir=fds;
        }
        if(m>=i) la=up(seg[p].esq, l, m, i, j, x);
        if(m+1<=j) ca=up(seg[p].dir, m+1, r, i, j, x);
        return seg[p].sum=la+ca;
    };
    auto query = [&] (this auto &&query, int32_t p, int32_t l, int32_t r, int32_t i, int32_t j, int ac)->int{
        if(l>j or r<i) return 0;
        if(l>=i and r<=j){
            return seg[p].sum+(ac+seg[p].lazy)*(r-l+1ll);
        }
        int32_t m=l+((r-l)>>1);
        int ans=0;
        if(seg[p].esq!=-1) ans+=query(seg[p].esq, l, m, i, j, seg[p].lazy+ac);
        else{
            int pqp=max(0ll, (int)min(m, j)-max(l, i)+1ll);
            ans+=pqp*(ac+seg[p].lazy);
        }
        if(seg[p].dir!=-1) ans+=query(seg[p].dir, m+1, r, i, j, seg[p].lazy+ac);
        else{
            int pqp=max(0ll, (int)min(r, j)-max(m+1, i)+1ll);
            ans+=pqp*(ac+seg[p].lazy);
        }
        return ans;
    };
    int L=0, R=1e9;
    int n, q;
    cin>>n>>q;
    while(n--){
        int a, b, c;
        cin>>a>>b>>c;
        up(root, L, R, a, b-1, c); // intervalo [a, b-1]
    }
    while(q--){
        int a, b;
        cin>>a>>b;
        cout<<query(root, L, R, a, b-1, 0)<<endl; // intervalo [a, b-1]
    }
    exit (0);
}
