#include "drivers/kbd64.h"
#include <string.h>

static const char sc_norm[58] = {
    0, 27, '1','2','3','4','5','6','7','8','9','0','-','=','\b',
    '\t','q','w','e','r','t','y','u','i','o','p','[',']','\n', 0,
    'a','s','d','f','g','h','j','k','l',';','\'','`', 0,'\\',
    'z','x','c','v','b','n','m',',','.','/', 0,'*', 0,' '
};

static const char sc_shift[58] = {
    0, 27, '!','@','#','$','%','^','&','*','(',')','_','+','\b',
    '\t','Q','W','E','R','T','Y','U','I','O','P','{','}','\n', 0,
    'A','S','D','F','G','H','J','K','L',':','"','~', 0,'|',
    'Z','X','C','V','B','N','M','<','>','?', 0,'*', 0,' '
};

void kbd64_init(kbd64_state_t *k) {
    if (!k) return;
    memset(k, 0, sizeof(*k));
}

int kbd64_feed_scancode(kbd64_state_t *k, uint8_t sc) {
    if (!k) return 0;
    if (sc == 0xE0u) { k->extended = 1; return 0; }
    int release = (sc & 0x80u) != 0;
    uint8_t code = (uint8_t)(sc & 0x7Fu);
    if (k->extended) {
        k->extended = 0;
        if (release) return 0;
        if (code == 0x48u) return -1; /* UP */
        if (code == 0x50u) return -2; /* DOWN */
        if (code == 0x4Bu) return -3; /* LEFT */
        if (code == 0x4Du) return -4; /* RIGHT */
        return 0;
    }
    if (code == 0x2Au || code == 0x36u) { k->shift = release ? 0u : 1u; return 0; }
    if (code == 0x1Du) { k->ctrl = release ? 0u : 1u; return 0; }
    if (code == 0x38u) { k->alt  = release ? 0u : 1u; return 0; }
    if (code == 0x3Au && !release) { k->caps ^= 1u; return 0; }
    if (release || code >= 58u) return 0;
    char ch = k->shift ? sc_shift[code] : sc_norm[code];
    if (k->caps && ch >= 'a' && ch <= 'z') ch = (char)(ch - ('a' - 'A'));
    else if (k->caps && ch >= 'A' && ch <= 'Z') ch = (char)(ch + ('a' - 'A'));
    if (k->ctrl && ch >= 'a' && ch <= 'z') return ch - 'a' + 1;
    return (unsigned char)ch;
}
