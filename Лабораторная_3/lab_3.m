k = 23;
f1 = k;
f2 = k + 4;
f3 = 2*k + 1;

t = (0:100-1)/100;

s1 = cos(2*pi*f1*t);
s2 = cos(2*pi*f2*t);
s3 = cos(2*pi*f3*t);

a = 3*s1 + 2*s2 + s3;
b = s1 + s3;

C1a = corr(s1, a);
C1b = corr(s1, b);

N1a = norm(s1, a);
N1b = norm(s1, b);

disp('Мяу 3');
fprintf('Корреляция s1 и a: %.4f\n', C1a);
fprintf('Корреляция s1 и b: %.4f\n', C1b);
fprintf('Норм. корреляция s1 и a: %.4f\n', N1a);
fprintf('Норм. корреляция s1 и b: %.4f\n\n', N1b);

a2 = [0.3 0.2 -0.1 4.2 -2 1.5 0];
b2 = [0.3 4 -2.2 1.6 0.1 0.1 0.2];

disp('Мяу 6');
fprintf('Корреляция a2 и b2: %.3f\n', corr(a2, b2));
fprintf('Норм. корреляция a2 и b2: %.3f\n\n', norm(a2, b2));

N = length(b2);
sh = -(N-1):(N-1);
C = zeros(1, length(sh));

for i = 1:length(sh)
    if sh(i) >= 0
        x = a2(1:end-sh(i));
        y = b2(1+sh(i):end);
    else
        x = a2(1-sh(i):end);
        y = b2(1:end+sh(i));
    end
    C(i) = corr(x, y);
end

[mx, imx] = max(C);
best = sh(imx);

disp('Мяу 7');
fprintf('Макс. корреляция = %.3f при сдвиге = %d\n', mx, best);

figure;

subplot(3,1,1);
plot(sh, C, '-o');
grid on;
title('Корреляция от сдвига');
xlabel('сдвиг'); ylabel('C');

subplot(3,1,2);
stem(a2, 'filled');
grid on;
title('Сигнал a');

subplot(3,1,3);
stem(circshift(b2, -best), 'filled');
grid on;
title(sprintf('Сигнал b, сдвинутый на %d', best));


function y = corr(x, z)
    y = sum(x .* z);
end

function y = norm(x, z)
    y = sum(x .* z) / sqrt(sum(x.^2) * sum(z.^2));
end