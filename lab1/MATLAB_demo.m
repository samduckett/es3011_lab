% This script is written for the MATLAB
% demo of ES3011 Lab 2 on 28th Oct 2026
% T. Jones
% 28th Oct 2026

clear all; clc;

%% set system properties
% m=5; % mass [Kg]
% k=1.0; % spring constant [N/m]
% b=0.5; % damping constant [N*s/m]
% F= 2; % input force [N]

%% create a time array
T=10; % simulation time [s]
dt=0.05; % time step [s]
t = 0:dt:T; % time array [t]

y = 2*exp(-t) - exp(-3*t);

%% Plot COmpairison
figure;
plot(t_1, y_1);

xlabel('t (s)'); 
ylabel('y(t)');
title('Comparison');