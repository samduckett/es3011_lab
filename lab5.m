%% Questoin 1
% constants
m = 5;
k = 1.0;
b = .5;
f = 2;

% Example
%m=1
%b=3
%k=2
%f=2

% transfer function
num = 1;
den = [m, b, k];
G=tf(num, den);

s=tf('s');

figure
subplot(311);
impulse(G*f);

subplot(312);
step(G*f);
stepinfo(G*f)

subplot(313);
step((G*f)/s);
title("Ramp Response")

%% Question 2

% constants
a = 5;
b = 100;
c = 1/300;
u = 300;

% transfer function
num = 1;
den = [a, b, c];
G=tf(num, den);

s=tf('s');

figure
subplot(311);
impulse(G*u);

subplot(312);
step(G*u);
stepinfo(G*u)

subplot(313);
step((G*u)/s);
title("Ramp Response")

%% Question 2

% constants
a = 1500;
b = 50;
u = 1500;

% transfer function
num = 1;
den = [a, b];
G=tf(num, den);

s=tf('s');

figure
subplot(311);
impulse(G*u);

subplot(312);
step(G*u);
stepinfo(G*u)

subplot(313);
step((G*u)/s);
title("ramp Response")


%% Question 4

% constants
J =3 * 10 ^ (-6);
B = 3.5 * 10 ^ (-6);
K = .025;
R = 5;
L = 3 * 10 ^ (-6);

a = L * J;
b = L*B + J*R;
c = R*B;
d = K^2;
u = 100;

% transfer function
num = 1;
den = [a, b, c, d];
G=tf(num, den);

s=tf('s');

figure
subplot(311);
impulse(G*u);

subplot(312);
step(G*u);
stepinfo(G*u)

subplot(313);
step((G*u)/s);
title("Ramp Response")