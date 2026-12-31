/*
 * Problema: Anya-and-Cubes 525E (Meet-in-the-Middle)
 *
 * Ideia:
 * Dividimos os `n` elementos ao meio (`[0, n/2)` e `[n/2, n)`) para reduzir o espaço
 * de busca de 3^n para 2 * 3^(n/2).
 * 1. Pré-calculamos os fatoriais até 18! em `fat`, já que 19! ultrapassa o limite
 *    possível da soma `s` (e há poda direta quando `soma > s` ou `use > k`).
 * 2. `fufu` gera todas as combinações de cada metade com 3 opções por elemento:
 *    ignorar, somar `ve[i]` ou aplicar fatorial `fat[ve[i]]` (se `ve[i] < 19`),
 *    gastando 1 operação. As frequências de cada `(uso, soma)` são salvas em
 *    `cnt` (metade esquerda) e `cont` (metade direita).
 * 3. Na junção, para cada soma `fi` obtida com `i` fatoriais na esquerda,
 *    procuramos `falta = s - fi` em `cont[j]` para todo `0 <= j <= k - i`,
 *    somando o produto das frequências à resposta.
 *
 * Complexidade:
 * - Tempo: O(3^(n/2) * k) em média (com `unordered_map` na geração e na junção
 *          varrendo `j` de 0 até `k - i`).
 * - Espaço: O(3^(n/2)), para armazenar os estados nos mapas `cnt` e `cont`.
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
    int n, k, s;
    cin>>n>>k>>s;
    vector<int> ve(n);
    for(int &i: ve) cin>>i;
    vector<int> fat(19);
    fat[0]=fat[1]=1;
    for(int i=2 ; i<19 ; i++) fat[i]=i*fat[i-1];
    if(n==1){
        int deu=ve[0]==s;
        if(ve[0]<19 and k) deu+=fat[ve[0]]==s;
        cout<<deu<<endl;
        return 0;
    }
    vector<unordered_map<int, int>> cnt(k+1), cont(k+1);
    auto fufu = [&] (this auto &&fufu, int soma, int use, int i, int fim, auto &quem)->void{
        if(soma>s or use>k) return;
        if(i==fim){
            quem[use][soma]++;
            return;
        }
        fufu(soma, use, i+1, fim, quem);
        fufu(soma+ve[i], use, i+1, fim, quem);
        if(ve[i]<19){
            fufu(soma+fat[ve[i]], use+1, i+1, fim, quem);
        }
    };
    int m=n/2;
    fufu(0, 0, 0, m, cnt);
    fufu(0, 0, m, n, cont);
    int ans=0;
    for(int i=0 ; i<=k ; i++){
        for(auto &[fi, se]: cnt[i]){
            //if(fi>s) break;
            int falta=s-fi;
            for(int j=0; j<=k-i ; j++){
                if(cont[j].count(falta)){
                    ans+=se*cont[j][falta];
                }
            }
        }
    }
    cout<<ans<<endl;
    exit (0);
}
