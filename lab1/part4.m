% This script is adabted from demo of ES3011 Lab 2 on 28th Oct 2026
% Group 11
% 3rd Nov 2026

clear all; clc;

%% set system properties
J = 3 * 10 ^ (-6); % kg.m^2
b = 3.5 * 10 ^ (-6); %N.s/m
K = 0.025; % V/rad/sec
R = 5; % ohms
L = 3 * 10 ^ (-6); %H
V = 100; %V

%% create a time array
T=10; % simulation time [s]
dt=0.05; % time step [s]
t = 0:dt:T; % time array [t]

%% create state space equations
A = [0    1     0;
     0  -b/J   K/J;
     0  -K/L  -R/L];
B = [0; 
    0; 
    1/L];
C = [1 0 0];
D = 0;
sys = ss(A,B,C,D);

%% set input array
u=V*ones(size(t));

%% run simulation
lsim(sys,u,t)