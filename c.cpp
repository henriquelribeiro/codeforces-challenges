#include <bits/stdc++.h>
using namespace std;

void ccnot(int matrix_size, vector<int>& permutation){
    int c1, c2, target;
    cin >> c1 >> c2 >> target;

    int target_bit = 1 << target;
    int control1_bit = 1 << c1;
    int control2_bit = 1 << c2;

    for(int i = 0; i < matrix_size; ++i){
        if((i & control1_bit) != 0 && (i & control2_bit) != 0){
            permutation[i] = permutation[i] ^ target_bit;
        }
    }
}

void cnot(vector<int>& permutation, int matrix_size) {
    int c, target; cin >> c >> target;
    
    int target_bit = 1 << target;
    int control_bit = 1 << c;

    for(int i = 0; i < matrix_size; ++i){
        if((i & control_bit) != 0){
            permutation[i] = permutation[i] ^ target;
        }
    }
};

int main(){
    int n, m; cin >> n >> m;
    int matrix_size = 1 << n;
    
    vector<int> permutation(matrix_size);
    iota(permutation.begin(), permutation.end(), 0);

    for(int k =0; k < m; ++k){
        int t; cin >> t;

        if(t == 1){
            cnot(permutation, matrix_size);
        } else {
            ccnot(matrix_size, permutation);
        }
    }

    for(int i = 0; i < matrix_size; ++i) { //O(N^2)
        for(int j = 0; j < matrix_size; ++j){
            if(permutation[i] == j) {
                cout << '1';
            } else {
                cout << '0';
            }
        }
        cout << '\n';
    }
    return 0;
};

