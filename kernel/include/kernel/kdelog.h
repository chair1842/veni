#include <kernel/serial.h>
#include <string.h>

// Do a kernel log. Adds a "DLG: " prefix and a newline suffix.
void dlg_log(const char* str);
