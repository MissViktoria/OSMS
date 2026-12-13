#include <iostream>
#include <vector>
#include <string>
#include <cmath>
#include <random>
#include <fstream>

using namespace std;

typedef vector<int> vi;
typedef vector<double> vd;

const int M = 7;
const int G = 31;
const int N = 8;

vi crc7(const vi& d) {
    vi t = d;
    for (int i = 0; i < M; i++) t.push_back(0);
    vi p = {1,1,0,0,0,0,0,0};
    int n = d.size();
    for (int i = 0; i < n; i++) {
        if (t[i] == 1) {
            for (size_t j = 0; j < p.size(); j++)
                t[i+j] ^= p[j];
        }
    }
    vi r(M);
    for (int i = 0; i < M; i++) r[i] = t[n+i];
    return r;
}

vi gold(int xn, int yn, int len) {
    vi g(len);
    int rx = xn, ry = yn;
    for (int i = 0; i < len; i++) {
        int x5 = (rx >> 4) & 1;
        int y5 = (ry >> 4) & 1;
        g[i] = x5 ^ y5;
        int fbX = ((rx >> 3) & 1) ^ x5;
        int fbY = ((ry >> 1) & 1) ^ y5;
        rx = ((rx >> 1) | (fbX << 4)) & 0x1F;
        ry = ((ry >> 1) | (fbY << 4)) & 0x1F;
    }
    return g;
}

void save(const string& fn, const vd& v) {
    ofstream f(fn);
    for (double x : v) f << x << "\n";
    f.close();
}

int main() {
    string name;
    cout << "Введите имя и фамилию латиницей: ";
    getline(cin, name);

    vi data;
    for (char c : name) {
        int b = (int)(unsigned char)c;
        for (int k = 7; k >= 0; k--)
            data.push_back((b >> k) & 1);
    }
    int L = data.size();
    cout << "L = " << L << "\n";

    vi crc = crc7(data);
    cout << "CRC: ";
    for (int b : crc) cout << b;
    cout << "\n";

    vi dcr = data;
    for (int b : crc) dcr.push_back(b);

    vi gs = gold(23, 30, G);
    cout << "Голд: ";
    for (int b : gs) cout << b;
    cout << "\n";

    vi tx;
    for (int b : gs) tx.push_back(b);
    for (int b : dcr) tx.push_back(b);
    int Lt = tx.size();
    cout << "L+M+G = " << Lt << "\n";

    vi samp;
    for (int b : tx)
        for (int k = 0; k < N; k++) samp.push_back(b);

    int total = 2*N*Lt;
    vi sig(total, 0);

    int sh;
    cout << "Сдвиг (0.." << N*Lt << "): ";
    cin >> sh;
    if (!cin || sh < 0 || sh > N*Lt) sh = 0;
    for (int i = 0; i < (int)samp.size(); i++)
        sig[sh + i] = samp[i];
    cout << "Сдвиг: " << sh << "\n";

    double sigma;
    cout << "sigma: ";
    cin >> sigma;
    if (!cin || sigma < 0) sigma = 0.1;

    mt19937 gen(42);
    normal_distribution<double> nd(0.0, sigma);
    vd rx(total);
    for (int i = 0; i < total; i++)
        rx[i] = sig[i] + nd(gen);

    vd ref(N*G);
    for (int i = 0; i < G; i++)
        for (int k = 0; k < N; k++)
            ref[i*N+k] = gs[i] ? 1.0 : -1.0;

    vd rxb(total);
    for (int i = 0; i < total; i++)
        rxb[i] = 2.0*rx[i] - 1.0;

    int best = 0;
    double bestC = -1e18;
    for (int lag = 0; lag <= total - (int)ref.size(); lag++) {
        double c = 0;
        for (size_t k = 0; k < ref.size(); k++)
            c += rxb[lag+k] * ref[k];
        if (c > bestC) { bestC = c; best = lag; }
    }
    cout << "Синхро с отсчёта: " << best << "\n";

    vd rxt(rx.begin() + best, rx.end());

    vi bits;
    for (int k = 0; k*N + N <= (int)rxt.size(); k++) {
        double s = 0;
        for (int j = 0; j < N; j++) s += rxt[k*N + j];
        bits.push_back(s / N > 0.5 ? 1 : 0);
        if ((int)bits.size() == Lt) break;
    }

    if ((int)bits.size() < Lt) {
        cout << "Недостаточно бит для декодирования\n";
        return 1;
    }

    vi pl(bits.begin() + G, bits.begin() + Lt);
    vi rd(pl.begin(), pl.end() - M);
    vi rc(pl.end() - M, pl.end());
    vi cc = crc7(rd);

    if (cc == rc) {
        cout << "CRC OK\n";
        string msg;
        for (size_t i = 0; i + 8 <= rd.size(); i += 8) {
            int b = 0;
            for (int k = 0; k < 8; k++) b = (b << 1) | rd[i+k];
            msg.push_back((char)b);
        }
        cout << "Текст: " << msg << "\n";
    } else {
        cout << "CRC ERROR\n";
    }

    vd s_sig(sig.begin(), sig.end());
    save("sig.txt", s_sig);
    save("rx.txt", rx);

    vd short_s, mid_s, long_s;
    for (int b : tx) for (int k = 0; k < N/2; k++) short_s.push_back(b);
    for (int b : tx) for (int k = 0; k < N; k++)   mid_s.push_back(b);
    for (int b : tx) for (int k = 0; k < 2*N; k++) long_s.push_back(b);
    save("s_short.txt", short_s);
    save("s_mid.txt", mid_s);
    save("s_long.txt", long_s);

    vd v_data(data.begin(), data.end());
    vd v_tx(tx.begin(), tx.end());
    vd v_gs(gs.begin(), gs.end());

    save("data.txt", v_data);  // только ASCII данные
    save("tx.txt", v_tx);      // Голд + данные + CRC
    save("gs.txt", v_gs);      // только Голд
    
    return 0;
}