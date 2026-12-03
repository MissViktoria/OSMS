#include <iostream>
#include <vector>
#include <iomanip>
using namespace std;

int main() {
    const int N = 31; // период 2^5 - 1

    // номер 23: x = 10111, y = x + 7 = 11110
    int x_num = 23;
    int y_num = 30;

    vector<int> G1;

    // инициализация регистров
    int rx = x_num;
    int ry = y_num;

    // генерация G1
    for (int i = 0; i < N; i++) {
        // выходы 5-х разрядов
        int x5 = (rx >> 4) & 1;
        int y5 = (ry >> 4) & 1;

        // бит Голда: XOR выходов
        int g_bit = x5 ^ y5;
        G1.push_back(g_bit);

        // обратная связь: X = x4 ^ x5, Y = y2 ^ y5
        int fbX = ((rx >> 3) & 1) ^ x5;
        int fbY = ((ry >> 1) & 1) ^ y5;

        // сдвиг вправо, ОС в 1-й разряд
        rx = ((rx >> 1) | (fbX << 4)) & 0x1F;
        ry = ((ry >> 1) | (fbY << 4)) & 0x1F;
    }

    cout << "1) Последовательность Голда G1:\n";
    for (int bit : G1) cout << bit;
    cout << "\n\n";

    // таблица автокорреляции
    cout << "2) Автокорреляция G1:\n";
    cout << "---------------------------------------------------------\n";
    cout << "| Сдвиг | Сдвинутая последовательность | Автокорреляция |\n";
    cout << "---------------------------------------------------------\n";

    for (int shift = 0; shift < N; shift++) {
        int hit = 0;
        cout << "| " << setw(5) << shift << " | ";

        for (int i = 0; i < N; i++) {
            int bit = G1[(i + shift) % N]; // циклический сдвиг
            cout << bit;
            if (bit == G1[i]) hit++;
        }

        int miss = N - hit;
        double corr = (double)(hit - miss) / N; // R = (совпадения - несовпадения)/N

        cout << " | " << fixed << setprecision(4) << setw(7) << corr << " |\n";
    }
    cout << "---------------------------------------------------------\n\n";

    // вторая последовательность: x = x+1, y = y-5
    int x2_num = x_num + 1; // 24
    int y2_num = y_num - 5; // 25

    vector<int> G2;
    rx = x2_num;
    ry = y2_num;

    for (int i = 0; i < N; i++) {
        int x5 = (rx >> 4) & 1;
        int y5 = (ry >> 4) & 1;
        G2.push_back(x5 ^ y5);

        int fbX = ((rx >> 3) & 1) ^ x5;
        int fbY = ((ry >> 1) & 1) ^ y5;

        rx = ((rx >> 1) | (fbX << 4)) & 0x1F;
        ry = ((ry >> 1) | (fbY << 4)) & 0x1F;
    }

    cout << "3) Последовательность Голда G2:\n";
    for (int bit : G2) cout << bit;
    cout << "\n\n";

    // взаимная корреляция G1 и G2 при сдвиге 0
    int hit2 = 0;
    for (int i = 0; i < N; i++) {
        if (G1[i] == G2[i]) hit2++;
    }
    int miss2 = N - hit2;
    double cross_corr = (double)(hit2 - miss2) / N;

    cout << "4) Взаимная корреляция G1 и G2 (сдвиг 0): "
         << fixed << setprecision(4) << cross_corr << "\n";

    return 0;
}