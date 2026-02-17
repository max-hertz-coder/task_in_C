// При такой рекурсии память будет заниматься и пролыми программами
int fact (int n) {
if (n == 0)
return 1;
else
return n*fact (n-1);
}
// А при таком особождаться при вызове новой
int fact (int n) {
return tfact (n, 1);
}
int tfact (int n, int acc) {
if (n == 0)
return acc;
return tfact (n-1, n*acc);
}
