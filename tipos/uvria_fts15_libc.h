#ifndef UVRIA_FTS15_LIBC_H
#define UVRIA_FTS15_LIBC_H
#include <stddef.h>
void *memcpy(void *, const void *, size_t);
void *memmove(void *, const void *, size_t);
void *memset(void *, int, size_t);
int memcmp(const void *, const void *, size_t);
size_t strlen(const char *);
int strcmp(const char *, const char *);
int strncmp(const char *, const char *, size_t);
int strcasecmp(const char *, const char *);
char *strcpy(char *, const char *);
size_t strlcpy(char *, const char *, size_t);
size_t strlcat(char *, const char *, size_t);
char *strncpy(char *, const char *, size_t);
char *strcat(char *, const char *);
char *strchr(const char *, int);
char *strrchr(const char *, int);
char *strstr(const char *, const char *);
int sprintf(char *, const char *, ...);
int snprintf(char *, size_t, const char *, ...);
int abs(int), atoi(const char *), toupper(int), tolower(int);
float sinf(float), cosf(float), tanf(float), sqrtf(float), atanf(float), acosf(float), atan2f(float, float), floorf(float), ceilf(float), fmodf(float, float), powf(float, float), expf(float), logf(float), rintf(float);
double sin(double), cos(double), tan(double), sqrt(double), asin(double), atan(double), atan2(double, double), floor(double), ceil(double), fmod(double, double), pow(double, double), exp(double), log(double), log10(double), rint(double);
#endif
