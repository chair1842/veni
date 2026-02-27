#include <kernel/serial.h>
#include <string.h>

// Do a kernel log. Adds a "DLG: " prefix.
void dlg_log(const char* str);
