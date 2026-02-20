#ifndef SBI_LIB_H
#define SBI_LIB_H

void putchar(char ch);
int getchar(void);
int getline(char *buf, int max_len);
void putline(const char *s);
void putlong(long x);

struct sbiret {
    long error;
    union {
        long value;
        unsigned long uvalue;
    };
};

struct ans {
    struct sbiret ret;
    char *msg;
};

struct sbiret sbi_get_impl_version(void);

struct sbiret sbi_hart_get_status(unsigned long hartid);

struct sbiret sbi_hart_stop(void);

void sbi_shutdown(void);

struct ans hart_get_status(unsigned long hartid);
struct ans hart_stop(void);

#endif