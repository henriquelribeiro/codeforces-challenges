#include<bits/stdc++.h>
using namespace std;

int calc_periodic(const string &seq) {
    int n = seq.length();

    for(int p = 1; p <= n/2; ++p){
        if(n % p == 0){
            string repeated = "";

            for(int i = 0; i < n/p; ++i){
                repeated += seq.substr(0, p);
            }
            if(repeated == seq) {
                return p;
            }
        }
    }
    return n;
};

void explore_paths(int current_states, vector<int>& states, const string& edges, string path, int higher_periodicity) {
    if(current_states == states.size()){
        int period = calc_periodic(path);
        higher_periodicity = max(higher_periodicity, period);
        return;
    }

    explore_paths(current_states + 1, states, edges, path + edges[current_states], higher_periodicity);

    for(int i = current_states +1; i < states.size(); ++i) {
        if(edges[current_states] == edges[i]) {
            explore_paths(i+1, states, edges, path + edges[current_states], higher_periodicity);
        }
    }
};

int main() {
    int N; cin >> N;
    vector<int> states(N);

    for(int i = 0; i < N; ++i){
        cin >> states[i];
    };

    string edges; cin >> edges;
    int highest_periodicity = 0;
    explore_paths(0, states, edges, "", highest_periodicity);
    cout << highest_periodicity << endl;
    
    return 0;
}