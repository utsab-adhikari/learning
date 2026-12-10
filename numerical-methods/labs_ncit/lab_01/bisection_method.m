% Title: to calculate root of given equation using Bisection Method

close all;
clear variables;
clc;

% function declaration section --->

fun = input("Enter the function:");
f = inline(fun);
disp(f);
E = 0.0005;

% User input section --- >

a = input("Enter starting point of root interval, a: ");
b = input("Enter end point of root interval, b:");

fa= f(a);
fb = f(b);

while(fa*fb>0)
   clc;
   disp('The interval doesnt contain any root');
   fun = input("Enter the function:");
   f = inline(fun);
   disp(f);
   E = 0.0005;
end

out = [a, b, fa, fb];
disp(out);

% calculation section --->

x = (a+b)/2;
fx = f(x);
disp('------------------------------------------------------------------------');
disp('          a    f(a)         b         f(b)      x=a(a+b)/2   f(x)');
disp('------------------------------------------------------------------------');
out = [a, fa, b, fb, x, fx];
disp(out);

while(abs(b-a)>E)
if(fa*fx>0)
   a=x;
   fa = fx;
else
   b = x;
   fb = fx;
end
x = (a+b)/2;
fx = f(x);
out = [a, fa, b, fb, x, fx];
disp(out);
end

% output section
disp('-------------------------------------------------------------------------');
 result = strcat('The root of the function lies at x ', num2str(x), ' with f(x)=', num2str(fx));

disp(result);
