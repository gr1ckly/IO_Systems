#include "sbi_lib.h"

extern char __bss[], __bss_end[], __stack_top[];

void putcommands() {
    putline("Доступные команды:\n\0");
    putline("1 - Get SBI implementation version\n\0");
    putline("2 - Hart get status\n\0");
    putline("3 - Hart stop\n\0");
    putline("4 - System Shutdown\n\0");
}

int streq(const char *a, const char *b) {
    while (*a && *b) {
        if (*a != *b) {
            return 0;
        }
        a++;
        b++;
    }
    return (*a == '\0' && *b == '\0');
}

unsigned long parse_ulong(const char *s, int *ok) {
    unsigned long v = 0;
    int any = 0;

    while (*s == ' ' || *s == '\t') {
        s++;
    }

    while (*s >= '0' && *s <= '9') {
        any = 1;
        v = v * 10 + (unsigned long)(*s - '0');
        s++;
    }

    while (*s == ' ' || *s == '\t') {
        s++;
    }

    if (ok) {
        *ok = any && (*s == '\0');
    }
    return v;
}

void prompt(void) {
    putline("\n> \0");
}

void kernel_main(void) {
    char cmd[32];

    putline("\nTerminal started\n\n\0");

    for (;;) {
        putcommands();
        prompt();
        getline(cmd, (int)sizeof(cmd));
        putline("\n\0");

        if (streq(cmd, "1")) {
            struct sbiret ret = sbi_get_impl_version();
            putline("SBI impl version: \0");
            putlong(ret.value);
        } else if (streq(cmd, "2")) {
            char buf[64];
            int ok = 0;

            putline("hartid: \0");
            getline(buf, (int)sizeof(buf));
            putline("\n\0");

            unsigned long hartid = parse_ulong(buf, &ok);
            if (!ok) {
                putline("Invalid hartid\n\0");
            } else {
                struct ans a = hart_get_status(hartid);
                putline(a.msg);
            }
        } else if (streq(cmd, "3")) {
            struct ans a = hart_stop();
            putline(a.msg);
        } else if (streq(cmd, "4")) {
            putline("Shutting down...\n\0");
            sbi_shutdown();
            while(1);
        } else {
            putline("Unknown command\n\0");
        }
        putline("\n\n\0");
    }
}

__attribute__((section(".text.boot")))
__attribute__((naked))
void boot(void) {
    __asm__ __volatile__(
        "mv sp, %[stack_top]\n"
        "j kernel_main\n"
        :
        : [stack_top] "r" (__stack_top)
    );
}
