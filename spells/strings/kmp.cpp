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
 * Conteudo: KMP (Knuth-Morris-Pratt)
 *
 * Ideia:
 * Pré-processa o padrão `pat` construindo o vetor `lps` (Longest Proper Prefix
 * which is also Suffix), onde `lps[i]` guarda o tamanho do maior prefixo próprio
 * de `pat[0..i]` que também é sufixo. Na busca em `txt`, quando ocorre mismatch,
 * usamos `j = lps[j-1]` para pular comparações redundantes sem voltar o índice `i`.
 *
 * Complexidade:
 * - Tempo: O(n + m), onde `n` é o tamanho de `txt` e `m` o de `pat`.
 * - Espaço: O(m) para o `lps` (além do espaço da entrada/lista de ocorrências).
 */

signed main(){
    amem;
    auto build_lps = [&] (auto &pat)->vector<int>{
        int m=pat.sz;
        vector<int> lps(m);
        for(int i=1 ; i<m ; i++){
            int j=lps[i-1];
            while(j>0 and pat[i]!=pat[j]) j=lps[j-1];
            if(pat[i]==pat[j]) lps[i]=j+1;
        }
        return lps;
    };
    auto kmp = [&] (auto &txt, auto &pat)->vector<int>{
        int n=txt.sz, m=pat.sz;
        vector<int> ans;
        if(!m or m>n) return ans;
        vector<int> lps=build_lps(pat);
        int j=0;
        for(int i=0 ; i<n ; i++){
            while(j>0 and txt[i]!=pat[j]){
                j=lps[j-1];
            }
            if(txt[i]==pat[j]){
                j++;
            }
            if(j==m){
                ans.pb(i-m+1); // indice 0-based da ocorrencia
                j=lps[j-1];    // permite sobreposicoes
            }
        }
        return ans;
    };
    string txt, pat;
    cin>>txt>>pat;
    vector<int> pos=kmp(txt, pat);
    cout<<pos.sz<<endl;
    for(auto &i: pos) cout<<i<<' ';
    cout<<endl;
    exit (0);
}
