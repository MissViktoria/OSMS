#include <iostream>
#include <bitset>
#include <cstdlib>
#include <ctime>

using namespace std;

const int N = 43;
const int D = 7;

bitset<N + D> calc_crc(bitset<N> in) {
    bitset<N + D> tmp;
    for (int i = 0; i < N; i++) tmp[i + D] = in[i];
    for (int i = 0; i < D; i++) tmp[i] = 0;

    bitset<8> poly;
    poly[7] = 1; poly[6] = 1;

    for (int i = N + D - 1; i >= D; i--) {
        if (tmp[i] == 1) {
            for (int j = 0; j < 8; j++) {
                tmp[i - 7 + j] = tmp[i - 7 + j] ^ poly[j];
            }
        }
    }
    return tmp;
}

int main() {
    srand(time(0));

    bitset<N> data;
    for (int i = 0; i < N; i++) data[i] = rand() % 2;

    bitset<N + D> pkt = calc_crc(data);

    for (int i = 0; i < N; i++) pkt[i + D] = data[i];


    cout << "1. Длина данных: " << N << " бит" << endl;
    cout << "2. Пакет для отправки: " << pkt.to_string() << endl;

    bitset<N + D> rx_pkt = pkt;
    bitset<8> poly;
    poly[7] = 1; poly[6] = 1;

    for (int i = N + D - 1; i >= D; i--) {
        if (rx_pkt[i] == 1) {
            for (int j = 0; j < 8; j++) {
                rx_pkt[i - 7 + j] = rx_pkt[i - 7 + j] ^ poly[j];
            }
        }
    }

    bitset<D> rem;
    for (int i = 0; i < D; i++) rem[i] = rx_pkt[i];
    
    cout << "3. CRC на приемнике: " << rem.to_string() << endl;
    cout << (rem.none() ? "Статус: Ошибок нет" : "Статус: ОШИБКА") << endl;
    cout << endl;

    const int N2 = 250;
    bitset<N2> d2;
    for (int i = 0; i < N2; i++) d2[i] = rand() % 2;
    
    bitset<N2 + D> p2;
    for (int i = 0; i < N2; i++) p2[i + D] = d2[i]; 
    for (int i = 0; i < D; i++) p2[i] = 0;
    
    for (int i = N2 + D - 1; i >= D; i--) {
        if (p2[i] == 1) {
            for (int j = 0; j < 8; j++) {
                p2[i - 7 + j] = p2[i - 7 + j] ^ poly[j];
            }
        }
    }
    
    bitset<N2 + D> tx;
    for (int i = 0; i < N2; i++) tx[i + D] = d2[i];
    for (int i = 0; i < D; i++) tx[i] = p2[i];

    int det = 0;
    int und = 0;

    for (int i = 0; i < N2 + D; i++) {
        bitset<N2 + D> rx = tx;
        rx[i] = rx[i] ^ 1;
        
        for (int k = N2 + D - 1; k >= D; k--) {
            if (rx[k] == 1) {
                for (int j = 0; j < 8; j++) {
                    rx[k - 7 + j] = rx[k - 7 + j] ^ poly[j];
                }
            }
        }
        
        bool err = false;
        for (int k = 0; k < D; k++) {
            if (rx[k] == 1) err = true;
        }
        
        if (err) det++;
        else und++;
    }

    cout << "4. Тестирование N=250 с длиной CRC=" << D << endl;
    cout << "5. Обнаружено ошибок: " << det << endl;
    cout << "   Не обнаружено ошибок: " << und << endl;

    return 0;
}