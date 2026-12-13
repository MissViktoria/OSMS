clear; clc;

fs = 1000;

data = load('data.txt');
tx   = load('tx.txt');
sm   = load('s_mid.txt');
sig  = load('sig.txt');
rx   = load('rx.txt'); 
ss   = load('s_short.txt');
sl   = load('s_long.txt');

%2 данные ASCII
figure('Name','П.2 Данные');
stairs(0:length(data)-1, data, 'LineWidth', 1.5); grid on;
xlabel('Бит'); ylabel('Значение'); ylim([-0.2 1.2]);
title('Битовая последовательность ASCII');

%4 полная последовательность
figure('Name','П.4 Полная последовательность');
stairs(0:length(tx)-1, tx, 'LineWidth', 1.5); grid on;
xlabel('Бит'); ylabel('Значение'); ylim([-0.2 1.2]);
xlim([0, length(tx)-1]); 
title('Голд + данные + CRC');

%5 Отсчёты (первые 200)
figure('Name','П.5 Отсчёты');
stairs(0:199, sm(1:200), 'LineWidth', 1.5, 'Color', 'b'); grid on;
xlabel('Отсчёт'); ylabel('Амплитуда');
title('Временные отсчёты сигнала (первые 200, N=8)');

%6 Signal со сдвигом
figure('Name','П.6 Signal');
stairs(0:length(sig)-1, sig, 'LineWidth', 1.2, 'Color', 'b'); grid on;
xlabel('Отсчёт'); ylabel('Амплитуда');
title('Signal (со сдвигом)');

%7 Принятый сигнал
figure('Name','П.7 Принятый сигнал');
plot(0:length(rx)-1, rx, 'LineWidth', 1); hold on;
plot(0:length(sig)-1, sig, 'r--', 'LineWidth', 1);
legend('Принятый (с шумом)','Переданный'); grid on;
xlabel('Отсчёт'); ylabel('Амплитуда');
title('Зашумлённый принятый сигнал');

%8 Корреляционный пик
gs = load('gs.txt');
ref = repelem(gs(:), 8);
ref(ref == 0) = -1;

rxb = 2 * rx(:) - 1;
[C, lags] = xcorr(rxb, ref);

figure;
plot(lags, C);
grid on;
xlabel('Сдвиг (отсчёты)');
ylabel('Корреляция');
title('Корреляция');

%13 СПЕКТРЫ (ИСПРАВЛЕНО)

% 1. Переданный и принятый
X1 = abs(fft(sig - mean(sig)));  X1 = X1(1:floor(end/2));
X2 = abs(fft(rx - mean(rx)));    X2 = X2(1:floor(end/2));
f = (0:length(X1)-1) * fs / (2*length(X1));

figure('Name','П.13 Спектры переданный/принятый');
plot(f, 20*log10(X1/max(X1)), 'b', f, 20*log10(X2/max(X2)), 'r', 'LineWidth', 1.2);
grid on; xlabel('Частота, Гц'); ylabel('Норм. амплитуда, дБ');
legend('Переданный','Принятый', 'Location', 'southwest');
title('Спектр передаваемого и принятого сигналов');
ylim([-60 5]);

% 2. Разная длительность
Xs = abs(fft(ss - mean(ss))); Xs = Xs(1:floor(end/2));
Xm = abs(fft(sm - mean(sm))); Xm = Xm(1:floor(end/2));
Xl = abs(fft(sl - mean(sl))); Xl = Xl(1:floor(end/2));

fs_ = (0:length(Xs)-1) * fs / (2*length(Xs));
fm_ = (0:length(Xm)-1) * fs / (2*length(Xm));
fl_ = (0:length(Xl)-1) * fs / (2*length(Xl));

figure('Name','П.13 Спектры при разной длительности');
plot(fs_, 20*log10(Xs/max(Xs)), 'r', ... 
     fm_, 20*log10(Xm/max(Xm)), 'b', ... 
     fl_, 20*log10(Xl/max(Xl)), 'g', 'LineWidth', 1.2); 
grid on; xlabel('Частота, Гц'); ylabel('Норм. амплитуда, дБ');
legend('N/2 (короткие)','N (средние)','2N (длинные)', 'Location', 'southwest');
title('Спектры при разной длительности символа');
ylim([-60 5]);