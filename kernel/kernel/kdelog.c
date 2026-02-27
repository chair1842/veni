/* Kernel debug logging */
#include <kernel/kdelog.h>

void dlg_log(const char* str) {
    serial_write("DLG: ", 5);
    serial_write(str, strlen(str));
    serial_write("\n", 1);
}