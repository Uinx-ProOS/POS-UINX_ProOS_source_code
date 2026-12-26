/* user/hello.c - ProOS userland hello (PELF/EXEC) */
int main() {
    putchar('H'); putchar('i'); putchar(' ');
    putchar('P'); putchar('r'); putchar('o'); putchar('O'); putchar('S');
    putchar('!'); putnl();
    return 0;
}
