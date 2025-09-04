#include<bits/stdc++.h>
using namespace std;

int max_periodidy = 0;

vector<int> compute_lps(const string& s){
    int n = s.size(), length = 0, i = 0;
    vector<int> lps(n, 0);

    while(i < n){
        if(s[i] == s[length]){
            ++length; lps[i] = length; ++i;
        } else {
            if(length != 0){
                lps[i] = 0; ++i;
            }
        }
    };
    return lps;
}

int get_min_periodicity(const string& s){
    int n = s.size();
    if(n == 0){
        return 0;
    }
    vector<int> lps = compute_lps(s);
    
    int last_lps = lps[n-1];

    int period_candidate = n - last_lps;
    if(last_lps > 0 && (n % period_candidate == 0)){
        return period_candidate;
    } else return 0;
}

void dfs(int u, string& current_sequence, const vector<vector<pair<int, char>>>& adj){
    max_periodidy = max(max_periodidy, get_min_periodicity(current_sequence));

    for(const auto& edge: adj[u]){
        int v = edge.first;
        char label = edge.second;

        current_sequence.push_back(label);
        dfs(v, current_sequence, adj);
        current_sequence.pop_back();
    };
}

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    int n; cin >> n;
    
    vector<vector<pair<int, char>>> adj(n+1);
    vector<int>parents(n);

    for(int i = 0; i < n; ++i){
        cin >> parents[i];
    };
    string labels; cin >> labels;

    for(int i = 0; i < n; ++i){
        int parent = parents[i];
        char label = labels[i];
        int child = i+2;
        adj[parent].push_back({child, label});
    };

    string sequence = "";
    dfs(1, sequence, adj);

    cout << max_periodidy << endl;
    return 0;
}