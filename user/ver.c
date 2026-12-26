/* user/ver.c - ProOS version tool (PELF/EXEC) */
int main() {
    putchar('P'); putchar('r'); putchar('o'); putchar('O'); putchar('S'); putchar(' ');
    putchar('0'); putchar('.'); putint(get_os_version()); putnl();
    return get_os_version();
}
