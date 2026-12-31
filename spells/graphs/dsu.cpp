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
 * Conteudo: DSU (Disjoint Set Union / Union-Find)
 *
 * Ideia:
 * Mantém conjuntos disjuntos usando um representante (`pai`) e o tamanho de cada
 * componente (`tam`). Combina compressão de caminho no `find` com união por tamanho
 * no `unite` (sempre ligando a menor árvore na maior).
 *
 * Complexidade:
 * - Tempo: O(alpha(n)) amortizado por operação (~O(1)).
 * - Espaço: O(n).
 */

signed main(){
    amem;
    int n, q;
    cin>>n>>q;
    vector<int> pai(n), tam(n, 1);
    iota(pai.B, pai.E, 0);
    auto find = [&] (this auto &&find, int a)->int{
        if(pai[a]==a) return a;
        return pai[a]=find(pai[a]);
    };
    auto unite = [&] (int a, int b)->bool{
        a=find(a);
        b=find(b);
        if(a==b) return false;
        if(tam[a]<tam[b]) swap(a, b);
        pai[b]=a;
        tam[a]+=tam[b];
        return true;
    };
    while(q--){
        int op, a, b;
        cin>>op>>a>>b;
        a--, b--;
        if(op==1) unite(a, b);
        else cout<<(find(a)==find(b) ? "YES" : "NO")<<endl;
    }
    exit (0);
}
