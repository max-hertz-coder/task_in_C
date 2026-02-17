int fib (int n) {
if (n == 1 || n == 2)
return 1;
else {
int g, h, fb;
g = h = 1;
for (int k = 2; k < n; k++) {
fb = g + h;
h = g;
g = fb;
}
return fb;
}
}
