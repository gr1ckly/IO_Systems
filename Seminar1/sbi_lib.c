#include "sbi_lib.h"

struct sbiret sbi_call(long arg0, long arg1, long arg2, long arg3, long arg4, long arg5, long fid, long eid) {
    register long a0 __asm__("a0") = arg0;
    register long a1 __asm__("a1") = arg1;
    register long a2 __asm__("a2") = arg2;
    register long a3 __asm__("a3") = arg3;
    register long a4 __asm__("a4") = arg4;
    register long a5 __asm__("a5") = arg5;
    register long a6 __asm__("a6") = fid;
    register long a7 __asm__("a7") = eid;

    __asm__ __volatile__("ecall"
                         : "=r"(a0), "=r"(a1)
                         : "r"(a0), "r"(a1), "r"(a2), "r"(a3), "r"(a4), "r"(a5),
                           "r"(a6), "r"(a7)
                         : "memory");

    return (struct sbiret){.error = a0, .value = a1};
}

void putchar(char ch) {
    sbi_call(ch, 0, 0, 0, 0, 0, 0, 1);
}

int getchar(void) {
    struct sbiret ret = sbi_call(0, 0, 0, 0, 0, 0, 0, 2);
    return (int)ret.error;
}

int getline(char *buf, int max_len) {
    int ch;
    int i = 0;
    while (i < max_len) {
        do {
            ch = getchar();
        } while (ch < 0);
        if (ch == '\r') {
            break;
        }
        putchar(ch);
        buf[i++] = (char)ch;
    }
    buf[i] = '\0';
    return ch;
}

void putline(const char *s) {
    if (!s) {
        return;
    }

    while (*s) {
        putchar(*s++);
    }
}

void putlong(long x) {
    char buf[32];
    int i = 0;

    if (x == 0) {
        putchar('0');
        return;
    }

    if (x < 0) {
        putchar('-');
        x = -x;
    }

    while (x > 0 && i < (int)sizeof(buf)) {
        buf[i++] = (char)('0' + (x % 10));
        x /= 10;
    }

    while (i > 0) {
        putchar(buf[--i]);
    }
}

struct sbiret sbi_get_impl_version(void) {
    return sbi_call(0, 0, 0, 0, 0, 0, 2, 16);
}

struct sbiret sbi_hart_get_status(unsigned long hartid){
    return sbi_call(hartid, 0, 0, 0, 0, 0, 2, 0x48534D);
}

struct sbiret sbi_hart_stop(void){
    return sbi_call(0, 0, 0, 0, 0, 0, 1, 0x48534D);
}

void sbi_shutdown(void){
    sbi_call(0, 0, 0, 0, 0, 0, 8, 0x0F);
}

struct ans hart_get_status(unsigned long hartid) {
    struct sbiret ret = sbi_hart_get_status(hartid);
    if (ret.error != 0) {
        return (struct ans){.ret = ret, .msg = "The given hartid is not valid.\0"};
    }
    switch (ret.value) {
        case 0:
            return (struct ans){.ret = ret, .msg = "STARTED\0"};
        case 1:
            return (struct ans){.ret = ret, .msg = "STOPPED\0"};
        case 2:
            return (struct ans){.ret = ret, .msg = "START_PENDING\0"};
        case 3:
            return (struct ans){.ret = ret, .msg = "STOP_PENDING\0"};
        case 4:
            return (struct ans){.ret = ret, .msg = "SUSPENDED\0"};
        case 5:
            return (struct ans){.ret = ret, .msg = "SUSPEND_PENDING\0"};
        case 6:
            return (struct ans){.ret = ret, .msg = "RESUME_PENDING\0"};
        default:
            return (struct ans){.ret = ret, .msg = "UNKNOWN\0"};
    }
}

struct ans hart_stop(void) {
    struct sbiret ret = sbi_hart_stop();
    if (ret.error != 0) {
        return (struct ans){.ret = ret, .msg = "Failed to stop execution of the current hart\0"};
    }
    return (struct ans){.ret = ret, .msg = "Hart stopped.\0"};
}