/* user/calc.c - ProOS calculator tool (PELF/EXEC) */
int main() {
    int res = kmul(6, 7);
    putchar('6'); putchar('*'); putchar('7'); putchar('=');
    putint(res); putnl();
    return res;
}
