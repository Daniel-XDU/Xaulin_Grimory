/*
 * Problema: Greenhouse-Effect 270D (DP / LIS)
 *
 * Ideia:
 * Como queremos mover o mínimo de plantas possível para que os tipos fiquem em
 * ordem não-decrescente, basta manter fixa a maior LIS (permitindo iguais) dos
 * tipos (`ve[i].first`) e reposicionar todas as demais plantas.
 * 1. `dp[i]` guarda o tamanho da maior LIS terminando no índice `i`
 *    (inicializada com 1 para cada elemento).
 * 2. Para cada `i`, comparamos com todos os índices anteriores `j < i`; sempre
 *    que `ve[i].first >= ve[j].first`, atualizamos `dp[i] = max(dp[i], dp[j] + 1)`.
 * 3. A posição real (`double`) não interfere na resposta porque sempre é possível
 *    encaixar as plantas movidas entre quaisquer duas vizinhas. O resultado final
 *    é `n - ans`, onde `ans` é o maior valor em `dp`.
 *
 * Complexidade:
 * - Tempo: O(n²), pelos dois laços aninhados da DP.
 * - Espaço: O(n), para armazenar o vetor `ve` e a tabela `dp`.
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
    vector<pair<int, double>> ve(n);
    for(auto &[i, j]: ve) cin>>i>>j;
    vector<int> dp(n+1, 1);
    for(int i=0 ; i<n ; i++){
        for(int j=0 ; j<i ; j++){
            if(ve[i].first>=ve[j].first){
                if(dp[j]+1>dp[i]){
                    dp[i]=dp[j]+1;
                }
            }
        }
    }
    int ans=0;
    int idx=-1;
    for(int i=0 ; i<n ; i++){
        ans=max(ans, dp[i]);
    }
    cout<<n-ans<<endl;
    exit (0);
}
