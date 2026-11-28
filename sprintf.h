#include <stdio.h>
#include <stdarg.h>
#include <string.h>
#include <math.h>
#include <stdlib.h>
#include <stdint.h>
#include <limits.h>

typedef struct {
    int flag_minus;
    int flag_plus;
    int flag_space;
    int width;
    int precision;
    char length;
    char spec;
    int width_present;
    int precision_present;
} format_specifier;

typedef struct {
    char *buffer;
    size_t length;
    size_t capacity;
} format_result;


/* Main functions */
int s21_sprintf(char *str, const char *format, ...);
int s21_vsprintf(char *str, const char *format, va_list ap);

/* Parser */
int parse_format(const char *format,
                 int *index,
                 format_specifier *info);

int parse_number(const char *format,
                 int *index);

/* Memory and buffer management */
int grow_capacity(format_result *result,
                  size_t needed);

int reserve_result(format_result *result,
                   size_t additional);

int append_char(format_result *result,
                char c);

int append_string(format_result *result,
                  const char *str,
                  size_t len);

/* Number conversion */
int converter(unsigned long long num,
              char *str);

int count_digits(unsigned long long num);

int append_reversed(format_result *result,
                    const char *str,
                    int len);

int append_unsigned(format_result *result,
                    unsigned long long num);

/* Formatting */
int apply_width(format_result *result,
                format_specifier *info);

/* Specifier converters */
int convert_char(va_list *ar,
                 format_result *result);

int convert_string(va_list *ar,
                   format_result *result,
                   format_specifier *info);

int convert_signed(va_list *ar,
                   format_specifier *info,
                   format_result *result);

int convert_unsigned(va_list *ar,
                     format_specifier *info,
                     format_result *result);

int convert_float(va_list *ar,
                  format_specifier *info,
                  format_result *result);

/* Specifier dispatcher */
int process_specifier(va_list *ar,
                      format_specifier *info,
                      format_result *result);
int apply_width(format_result *result, format_specifier *info);
