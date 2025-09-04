#include <iostream>
#include <vector>
#include <string>
#include <numeric>

using namespace std;

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    int n, m;
    cin >> n >> m;

    int matrix_size = 1 << n;
    vector<int> permutation(matrix_size);
    iota(permutation.begin(), permutation.end(), 0);

    for (int k = 0; k < m; ++k) {
        int t;
        cin >> t;
        if (t == 1) { // CNOT gate
            int c, target;
            cin >> c >> target;
            int target_bit = 1 << target;
            int control_bit = 1 << c;

            for (int i = 0; i < matrix_size; ++i) {
                if ((i & control_bit) != 0) {
                    permutation[i] = permutation[i] ^ target_bit;
                }
            }
        } else { // CCNOT gate
            int c1, c2, target;
            cin >> c1 >> c2 >> target;
            int target_bit = 1 << target;
            int control1_bit = 1 << c1;
            int control2_bit = 1 << c2;

            for (int i = 0; i < matrix_size; ++i) {
                if ((i & control1_bit) != 0 && (i & control2_bit) != 0) {
                    permutation[i] = permutation[i] ^ target_bit;
                }
            }
        }
    }

    for (int i = 0; i < matrix_size; ++i) {
        for (int j = 0; j < matrix_size; ++j) {
            if (permutation[i] == j) {
                cout << '1';
            } else {
                cout << '0';
            }
        }
        cout << '\n';
    }

    return 0;
}