#include <bits/stdc++.h>
using namespace std;

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n; long long k;
    if(!(cin >> n >> k)) return 0;
    vector<vector<int>> adj(n+1);
    for(int i=0;i<n-1;i++){
        int a,b; cin >> a >> b;
        adj[a].push_back(b);
        adj[b].push_back(a);
    }

    // Root the tree at 1 (input guarantees a tree)
    vector<int> parent(n+1, 0);
    vector<int> order; order.reserve(n);
    order.push_back(1);
    parent[1] = -1;
    for(size_t i=0; i<order.size(); ++i){
        int u = order[i];
        for(int v: adj[u]){
            if(v == parent[u]) continue;
            parent[v] = u;
            order.push_back(v);
        }
    }

    // Compute subtree sizes bottom-up
    vector<int> sz(n+1, 1);
    for(int i=(int)order.size()-1;i>=0;--i){
        int u = order[i];
        for(int v: adj[u]){
            if(v == parent[u]) continue;
            sz[u] += sz[v];
        }
    }

    vector<int> ok; ok.reserve(n);
    for(int u=1; u<=n; ++u){
        long long max_comp = 0;
        for(int v: adj[u]){
            if(v == parent[u]) continue;
            max_comp = max<long long>(max_comp, sz[v]);
        }
        long long rest = n - sz[u];
        max_comp = max(max_comp, rest);
        if(max_comp <= k) ok.push_back(u);
    }

    if(ok.empty()){
        cout << "None\n";
    } else {
        sort(ok.begin(), ok.end(), greater<int>());
        for(size_t i=0;i<ok.size();++i){
            if(i) cout << ' ';
            cout << ok[i];
        }
        cout << '\n';
    }
    return 0;
}
