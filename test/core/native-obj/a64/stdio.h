/* Our own writing (knative-1226): what the fixtures' other sides ask of a C library, for a program of arm64's on a64i (rt.c). */
#ifndef A64_STDIO_H
#define A64_STDIO_H
typedef __SIZE_TYPE__ size_t;
typedef __PTRDIFF_TYPE__ ptrdiff_t;
#define NULL ((void *)0)
int printf(const char *, ...); int vprintf(const char *, __builtin_va_list); int puts(const char *); int putchar(int);
int sprintf(char *, const char *, ...); int snprintf(char *, size_t, const char *, ...); int vsnprintf(char *, size_t, const char *, __builtin_va_list);
void *memcpy(void *, const void *, size_t), *memset(void *, int, size_t), *memmove(void *, const void *, size_t); int memcmp(const void *, const void *, size_t);
size_t strlen(const char *); int strcmp(const char *, const char *), strncmp(const char *, const char *, size_t); char *strchr(const char *, int), *strcpy(char *, const char *);
void exit(int) __attribute__((__noreturn__)); void abort(void) __attribute__((__noreturn__));
#endif
