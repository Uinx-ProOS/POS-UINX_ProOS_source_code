#include "prboot_efi.h"
#include "../include/prboot.h"

static CHAR16 banner[] = {
    'p','r','b','o','o','t',' ','U','E','F','I',' ','0','.','1','.','0','-','x','6','4',
    ' ','(','P','r','o','O','S',' ','x','8','6','_','6','4',')','\r','\n',0
};

EFI_STATUS EFIAPI efi_main(EFI_HANDLE ImageHandle, EFI_SYSTEM_TABLE *SystemTable) {
    (void)ImageHandle;
    if (!SystemTable || !SystemTable->ConOut) return 1;
    if (SystemTable->ConOut->ClearScreen)
        SystemTable->ConOut->ClearScreen(SystemTable->ConOut);
    if (SystemTable->ConOut->OutputString)
        SystemTable->ConOut->OutputString(SystemTable->ConOut, banner);
    return EFI_SUCCESS;
}
