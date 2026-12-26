#include <stdio.h>
#include <string.h>
#include "prboot_efi.h"

static EFI_STATUS EFIAPI mock_clear(EFI_SIMPLE_TEXT_OUTPUT_PROTOCOL *This) {
    (void)This;
    puts("[UEFI mock] ClearScreen()");
    return EFI_SUCCESS;
}

static EFI_STATUS EFIAPI mock_out(EFI_SIMPLE_TEXT_OUTPUT_PROTOCOL *This, CHAR16 *s) {
    (void)This;
    printf("[UEFI mock] ");
    while (s && *s) { putchar((char)(*s++ & 0x7F)); }
    return EFI_SUCCESS;
}

int main(void) {
    EFI_SIMPLE_TEXT_OUTPUT_PROTOCOL con = {0};
    con.ClearScreen = mock_clear;
    con.OutputString = mock_out;
    EFI_SYSTEM_TABLE st;
    memset(&st, 0, sizeof(st));
    st.ConOut = &con;
    EFI_STATUS rc = efi_main(NULL, &st);
    printf("[prboot EFI] efi_main returned %llu\n", (unsigned long long)rc);
    return rc == EFI_SUCCESS ? 0 : 1;
}
