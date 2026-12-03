% исходные данные
N = 31;            % период (2^5 - 1)
rx = [1 0 1 1 1];  % x = 23
ry = [1 1 1 1 0];  % y = 30

G1 = zeros(1, N);
G2 = zeros(1, N);

% генерация G1
for i = 1:N
    G1(i) = xor(rx(5), ry(5));      % бит Голда
    fbX = xor(rx(4), rx(5));        % ОС X: x4 ^ x5
    fbY = xor(ry(2), ry(5));        % ОС Y: y2 ^ y5
    rx = [fbX, rx(1:4)];            % сдвиг регистра X
    ry = [fbY, ry(1:4)];            % сдвиг регистра Y
end

disp('1) Последовательность Голда G1:');
fprintf('%d', G1);
fprintf('\n\n');

% таблица автокорреляции
disp('2) Автокорреляция G1:');
disp('---------------------------------------------------');
disp('| sh | Сдвинутая последовательность | Автокорреляция |');
disp('---------------------------------------------------');

for sh = 0:(N-1)
    if sh == 0
        sh_seq = G1;
    else
        sh_seq = [G1(end-sh+1:end), G1(1:end-sh)]; % циклический сдвиг
    end

    hit = sum(G1 == sh_seq);  % совпадения
    miss = N - hit;           % несовпадения
    R = (hit - miss) / N;     % R = (совпадения - несовпадения)/N

    fprintf('| %2d | ', sh);
    fprintf('%d', sh_seq);
    fprintf(' | %7.4f |\n', R);
end
disp('---------------------------------------------------');

% вторая последовательность: x = 24 = 11000, y = 25 = 11001
rx = [1 1 0 0 0];
ry = [1 1 0 0 1];

for i = 1:N
    G2(i) = xor(rx(5), ry(5));
    fbX = xor(rx(4), rx(5));
    fbY = xor(ry(2), ry(5));
    rx = [fbX, rx(1:4)];
    ry = [fbY, ry(1:4)];
end

disp('3) Последовательность Голда G2:');
fprintf('%d', G2);
fprintf('\n\n');

% взаимная корреляция при сдвиге 0
hit = sum(G1 == G2);
miss = N - hit;
R_cross = (hit - miss) / N;
fprintf('4) Взаимная корреляция G1 и G2 (sh=0): %.4f\n\n', R_cross);

% встроенные функции: xcorr (biased)
sig1 = 2*G1 - 1;  % 0/1 -> -1/+1
sig2 = 2*G2 - 1;

[acf, lags] = xcorr(sig1, 'biased');
[ccf, lags_ccf] = xcorr(sig1, sig2, 'biased');

idx = find(lags_ccf == 0);
disp('5) Взаимная корреляция через xcorr:');
fprintf('%.4f\n\n', ccf(idx));

% график автокорреляции
figure;
stem(lags, acf, 'filled');
grid on;
title('Автокорреляция G1');
xlabel('Lag (задержка)');
ylabel('R(\tau)');