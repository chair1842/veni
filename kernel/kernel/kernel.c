/* Kernel main entry point and initialization */

#include <stdio.h>
#include <kernel/tty.h>
#include <kernel/kb_keys.h>
#include <kernel/vfs.h>
#include <string.h>
#include <kernel/kdelog.h>

// Main kernel entry point
void kernel_main() {
    dlg_log("kernel_main entry\n");
    terminal_clear();
    dlg_log("terminal cleared\n");

    int random = vfs_open("/veni/dvcf/random");
    dlg_log("opened random device\n");
    if (random >= 0) {
        printf("Random device opened with fd %d\n", random);
        dlg_log("reading random buffer\n");

        uint8_t buffer[16];

        vfs_read(random, buffer, sizeof(buffer));

        for (int i = 0; i < sizeof(buffer); i++) {
            printf("%d ", buffer[i]);
        }

        printf("\n\n");
    } else {
        printf("Failed to open random device\n");
    }

    int kbd = vfs_open("/veni/dvcf/kbd");
    dlg_log("opened keyboard device\n");
    if (kbd >= 0) {
        printf("Keyboard device opened with fd %d\n", kbd);
        printf("Waiting for keyboard input... Press 'q' to quit.\n");
        dlg_log("entering keyboard read loop\n");

        while (1) {
            KeyPacket_t pkt = {0};
            vfs_read(kbd, &pkt, sizeof(KeyPacket_t));
            printf("KeyPacket received: code=%d, pressed=%d, shift=%d, ctrl=%d, alt=%d, capslock=%d, scrolllock=%d, numlock=%d\n",
                   pkt.keycode, pkt.pressed, pkt.shift, pkt.ctrl, pkt.alt,
                   pkt.capslock, pkt.scrolllock, pkt.numlock);

            char ch = key_to_ascii(pkt);
            if (ch != 0) {
                printf("Key pressed: %c (code %d)\n", ch, pkt.keycode);
            } else {
                printf("Non-printable key pressed (code %d)\n", pkt.keycode);
            }

            if (pkt.keycode == KEY_Q && pkt.pressed) {
                dlg_log("q pressed, exiting loop\n");
                break; // Quit on 'q' press
            }
        }

        vfs_close(kbd);
    } else {
        printf("Failed to open keyboard device\n");
    }

    int timer = vfs_open("/veni/dvcf/timer");
    dlg_log("opened timer device\n");
    if (timer >= 0) {
        printf("\n\nTimer device opened with fd %d\n", timer);
        printf("Waiting for timer ticks, will quit after 10 seconds\n");
        dlg_log("entering timer read loop\n");

        uint32_t first_ticks;
        vfs_read(timer, &first_ticks, sizeof(first_ticks));
        printf("Initial timer ticks: %d\n", first_ticks);

        uint32_t last_printed = 0;

        while (1) {
            uint32_t ticks;
            vfs_read(timer, &ticks, sizeof(ticks));
            uint32_t seconds = (ticks - first_ticks) / 100;
            if (seconds != last_printed) {
                printf("Seconds since test start: %d\n", seconds);
                last_printed = seconds;
            }
            if (ticks >= first_ticks + 1000) { // Quit after 10 seconds
                dlg_log("10 seconds passed, exiting loop\n");
                break;
            }
        }

        vfs_close(timer);
    } else {
        printf("Failed to open timer and device\n");
    }

    printf("\n\nIt is done\n");
    dlg_log("kernel_main completed\n");

    while (1) {} // never return
}