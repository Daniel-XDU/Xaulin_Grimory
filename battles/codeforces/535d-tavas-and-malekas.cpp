// Codeforces 535D - Tavas and Malekas
// https://codeforces.com/contest/535/problem/D
// Topic: Strings, KMP (prefix function)
// Complexity: O(n + m)
// Ideia: para cada par de ocorrências i e j, vejo se a string i colide
// com a j. Se colidir, a sobreposição precisa ser uma borda válida de p,
// o que verifico com KMP. Posições livres (não cobertas por nenhuma
// ocorrência) têm 26 opções cada.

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
    string s;
    cin>>s;
    vector<int> ve(m);
    if(!m){
        int ans=1;
        for(int i=0 ; i<n ; i++){
            ans*=26;
            ans%=mod;
        }
        cout<<ans<<endl;
        return 0;
    }
    for(int &i: ve) cin>>i;
    vector<int> lps(s.sz);
    for(int i=1 ; i<s.sz ; i++){
        int j=lps[i-1];
        while(j>0 and s[i]!=s[j]) j=lps[j-1];
        if(s[i]==s[j]) lps[i]=j+1;
    }
    vector<bool> pode(s.sz+1);
    int to=lps[s.sz-1];
    while (to>0){
        pode[to]=true;
        to=lps[to-1];
    }
    bool deu=true;
    int cont=0;
    cont+=ve[0]-1;
    for(int i=1 ; i<m ; i++){
        if(ve[i]>=ve[i-1]+s.sz){
            cont+=ve[i]-(ve[i-1]+s.sz);
        }
        else{
            int passa=ve[i-1]+s.sz-ve[i];
            if(!pode[passa]){
                deu=false;
                break;
            }
        }
    }
    if(!deu){
        cout<<0<<endl;
    }
    else{
        cont+=n-(ve[m-1]+s.sz);
        int ans=1;
        while(cont>=0){
            ans*=26;
            ans%=mod;
            cont--;
        }
        cout<<ans<<endl;
    }
    exit (0);
}
