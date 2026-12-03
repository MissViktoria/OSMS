#include <iostream>
#include <cmath>
#include <iomanip>
#include <vector>

using namespace std;

double corr(const vector<double>& x, const vector<double>& y) {
    double sum = 0;
    for (size_t i = 0; i < x.size(); ++i) {
        sum += x[i] * y[i];
    }
    return sum;
}

double norm_corr(const vector<double>& x, const vector<double>& y) {
    double sum_xy = 0, sum_x2 = 0, sum_y2 = 0;
    for (size_t i = 0; i < x.size(); ++i) {
        sum_xy += x[i] * y[i];
        sum_x2 += x[i] * x[i];
        sum_y2 += y[i] * y[i];
    }
    if (sum_x2 == 0 || sum_y2 == 0) return 0;
    return sum_xy / sqrt(sum_x2 * sum_y2);
}

int main() {
    vector<double> a = { 8, 3, 7, 2, -2, -4, -1, 4 };
    vector<double> b = { 2, 1, 5, 0, -2, -3, 2, 4 };
    vector<double> c = { -5, -1, 3, -9, 2, 3, 4, -4 };

    double ab = corr(a, b);
    double ac = corr(a, c);
    double bc = corr(b, c);

    double nab = norm_corr(a, b);
    double nac = norm_corr(a, c);
    double nbc = norm_corr(b, c);

    cout << "Корреляция между a, b и c:\n";
    cout << "  \\  |  a  |  b  |  c  |\n";
    cout << "------------------------\n";
    cout << "  a |  -  | " << setw(2) << ab << "  | " << setw(2) << ac << "  |\n";
    cout << "  b | " << setw(2) << ab << "  |  -  | " << setw(2) << bc << "  |\n";
    cout << "  c | " << setw(2) << ac << "  | " << setw(2) << bc << "  |  -  |\n\n";

    cout << "Нормированная корреляция между a, b и c:\n";
    cout << fixed << setprecision(3);
    cout << "  \\  |   a   |   b   |   c   |\n";
    cout << "--------------------------------\n";
    cout << "  a |   -   | " << nab << " | " << nac << " |\n";
    cout << "  b | " << nab << " |   -   | " << nbc << " |\n";
    cout << "  c | " << nac << " | " << nbc << " |   -   |\n";

    return 0;
}