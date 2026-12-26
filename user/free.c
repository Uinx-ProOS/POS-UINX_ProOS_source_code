int main() {
    putchar('t'); putchar('o'); putchar('t'); putchar('a'); putchar('l'); putchar('=');
    putint(4096); putchar(' ');
    putchar('u'); putchar('s'); putchar('e'); putchar('d'); putchar('=');
    putint(mem_used()); putchar(' ');
    putchar('f'); putchar('r'); putchar('e'); putchar('e'); putchar('=');
    putint(mem_avail());
    putnl();
    return 0;
}
