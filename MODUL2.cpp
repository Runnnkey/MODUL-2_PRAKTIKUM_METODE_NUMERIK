#include <iostream>
#include <cstdlib>
#include <ctime>
#include <cmath>
#include <iomanip>
using namespace std;

const int n = 10;

double A[n][n];
double b[n];
double x[n];

double Random_Matrix() {
    return rand() % 10 + 1; // 1–10 biar tidak nol
}

void Cetak_Matriks() {
    cout << "\nMatriks A dan vektor b:\n";
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++)
            cout << setw(6) << A[i][j];
        cout << "  |" << setw(6) << b[i] << endl;
    }
}

int main() {
    srand(time(0));

    // --- Inisialisasi Matriks A dan Vektor b ---
    double b_temp[] = {1, -1, 1, -1, 1, -1, 1, -1, 1, 1}; // NIM 11 → digit terakhir = 1
    for (int i = 0; i < n; i++) {
        b[i] = b_temp[i];
        double sum = 0;
        for (int j = 0; j < n; j++) {
            if (i != j) {
                A[i][j] = rand() % 5; // nilai kecil agar tidak dominan
                sum += fabs(A[i][j]);
            }
        }
        // Buat diagonal lebih besar dari jumlah elemen lain (dominant)
        A[i][i] = sum + (rand() % 5 + 5);
    }

    Cetak_Matriks();

    // --- Inisialisasi awal x ---
    for (int i = 0; i < n; i++)
        x[i] = 0;

    const int maxIter = 500;
    const double eps = 1e-6;

    cout << "\nProses Iterasi Gauss-Seidel:\n";

    for (int iter = 1; iter <= maxIter; iter++) {
        double maxError = 0.0;

        for (int i = 0; i < n; i++) {
            double sum = b[i];
            for (int j = 0; j < n; j++) {
                if (j != i)
                    sum -= A[i][j] * x[j];
            }

            double x_new = sum / A[i][i];

            maxError = max(maxError, fabs(x_new - x[i]));
            x[i] = x_new;
        }

        cout << "Iterasi ke-" << setw(3) << iter << " | Error: " << fixed << setprecision(8) << maxError << endl;

        if (maxError < eps) {
            cout << "\nKonvergen pada iterasi ke-" << iter << " dengan error < " << eps << endl;
            break;
        }
    }

    cout << "\nHasil akhir (vektor x):\n";
    for (int i = 0; i < n; i++)
        cout << "x" << i + 1 << " = " << fixed << setprecision(6) << x[i] << endl;

    return 0;
}
