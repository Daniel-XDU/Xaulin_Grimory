/*
 * Problema: MUH-and-Cube-Walls 471D (KMP + Vetor de Diferenças)
 *
 * Ideia:
 * Como a altura absoluta não importa (apenas o formato relativo dos muros), duas
 * sequências têm o mesmo formato se e somente se seus vetores de diferenças
 * adjacentes forem iguais.
 * 1. Tratamos os casos base: se `m == 1`, qualquer posição casa (`n`); se `m > n`,
 *    a resposta é `0`.
 * 2. Construímos os vetores de diferenças `dif1` (de tamanho `n - 1`) e `dif2`
 *    (de tamanho `m - 1`), onde cada posição guarda `v[i+1] - v[i]`.
 * 3. Pré-processamos a função de prefixo (`lps`) de `dif2` e rodamos o algoritmo
 *    KMP para contar quantas vezes `dif2` ocorre como subvetor de `dif1`
 *    (inclusive sobreposições, via `j = lps[j-1]`).
 *
 * Complexidade:
 * - Tempo: O(n + m), pela construção das diferenças, cálculo do `lps` e busca KMP.
 * - Espaço: O(n + m), para armazenar `ve`, `ur`, `dif1`, `dif2` e `lps`.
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
    for(int &i: ve) cin>>i;
    vector<int> ur(m);
    for(int &i: ur) cin>>i;
    if(m==1){
        cout<<n<<endl;
        return 0;
    }
    if(m>n){
        cout<<0<<endl;
        return 0;
    }
    vector<int> dif1(n), dif2(m);
    for(int i=0 ; i<n-1 ; i++){
        dif1[i]=ve[i+1]-ve[i];
    }
    for(int i=0 ; i<m-1 ; i++){
        dif2[i]=ur[i+1]-ur[i];
    }
    vector<int> lps(m);
    for(int i=1 ; i<m-1 ; i++){
        int j=lps[i-1];
        while(j>0 and dif2[i]!=dif2[j]) j=lps[j-1];
        if(dif2[i]==dif2[j]) lps[i]=j+1;
    }   
    int cont=0;
    int j=0;
    for(int i=0 ; i<n-1 ; i++){
        while(j>0 and dif1[i]!=dif2[j]){
            j=lps[j-1];
        }
        if(dif1[i]==dif2[j]){
            j++;
        }
        if(j==m-1){
            cont++;
            j=lps[j-1];
        }
    }
    cout<<cont<<endl;
    exit (0);
} 
