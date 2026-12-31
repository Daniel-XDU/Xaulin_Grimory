/*
 * Problema: Vowels 383E (SOS DP)
 *
 * Ideia:
 * Em vez de contar diretamente quantas palavras têm pelo menos uma vogal em uma
 * máscara `m`, usamos contagem complementar:
 * 1. Cada palavra de 3 letras vira uma bitmask `t` com os bits de suas letras ligados,
 *    incrementando `dp[t]`.
 * 2. Aplicamos SOS DP (Sum Over Subsets) nos 24 bits ('a' a 'x'). Ao final, `dp[mask]`
 *    guarda quantas palavras são subconjuntos de `mask` (ou seja, não possuem nenhuma
 *    letra fora de `mask`).
 * 3. Assim, `n - dp[i]` é o número de palavras que contêm pelo menos uma letra no
 *    complemento de `i`. Como iteramos por todas as 2^24 máscaras e aplicamos XOR,
 *    percorrer pelo complemento gera exatamente o mesmo conjunto de valores.
 *
 * Complexidade:
 * - Tempo: O(n + K * 2^K), onde K = 24.
 * - Espaço: O(n + 2^K).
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
    int n;
    cin>>n;
    vector<string> ve(n);
    for(auto &i: ve) cin>>i;
    vector<int> dp(1<<24);
    for(int i=0 ; i<n ; i++){
        int t=0;
        t|=1<<(ve[i][0]-'a');
        t|=1<<(ve[i][1]-'a');
        t|=1<<(ve[i][2]-'a');
        dp[t]++;
    }
    for(int i=0 ; i<24 ; i++){
        for(int mask=0 ; mask<(1<<24) ; mask++){
            if(mask&(1<<i)){
                dp[mask]+=dp[mask^(1<<i)];
            }
        }
    }
    int ans=0;
    for(int i=0 ; i<(1<<24) ; i++){
        int fds=n-dp[i];
        ans^=(fds*fds);
    }
    cout<<ans<<endl;
    exit (0);
}
