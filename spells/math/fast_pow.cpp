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
 * Conteudo: Exponenciacao Rapida Modular (Binary Exponentiation)
 *
 * Ideia:
 * Calcula (a^b) % mod usando a representacao binaria do expoente `b`.
 * A cada iteracao, eleva a base ao quadrado e divide o expoente por 2 (`b >>= 1`);
 * sempre que o bit menos significativo de `b` for 1 (`b & 1`), multiplica a
 * resposta pela base atual.
 *
 * Bonus:
 * Quando `mod` e primo e `a % mod != 0`, o inverso modular de `a` e fexp(a, mod-2)
 * (Pequeno Teorema de Fermat).
 *
 * Complexidade:
 * - Tempo: O(log b).
 * - Espaco: O(1).
 */

signed main(){
    amem;
    auto fexp = [&] (int a, int b)->int{
        int ans=1;
        a%=mod;
        while(b>0){
            if(b&1) ans=(ans*a)%mod;
            a=(a*a)%mod;
            b>>=1;
        }
        return ans;
    };
    auto inv = [&] (int a)->int{
        return fexp(a, mod-2);
    };
    int a, b;
    cin>>a>>b;
    cout<<fexp(a, b)<<endl;
    exit (0);
}
