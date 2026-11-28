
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







// ---------- PARSER ----------

int is_digit(char c) {
    return c >= '0' && c <= '9';
}

int count_digits(unsigned long long num) {
    int count = 0;

    if (num == 0) {
        count = 1;
    } else {
        while (num > 0) {
            num /= 10;
            count++;
        }
    }

    return count;
}

int parse_number(const char *str, int *index) {
    int result = 0;

    while (is_digit(str[*index])) {
        int digit = str[*index] - '0';

        if (result > (INT_MAX - digit) / 10)
            result = INT_MAX;
        else
            result = result * 10 + digit;

        (*index)++;
    }

    return result;
}

void parse_format(const char *format, int *index,
                  format_specifier *info) {
    (*index)++;

    while (format[*index] == '-' ||
           format[*index] == '+' ||
           format[*index] == ' ') {

        if (format[*index] == '-')
            info->flag_minus = 1;

        if (format[*index] == '+')
            info->flag_plus = 1;

        if (format[*index] == ' ')
            info->flag_space = 1;

        (*index)++;
    }

    if (is_digit(format[*index])) {
        info->width = parse_number(format, index);
        info->width_present = 1;
    }

    if (format[*index] == '.') {
        info->precision_present = 1;
        (*index)++;
    }

    if (info->precision_present &&
        is_digit(format[*index])) {
        info->precision = parse_number(format, index);
    }

    if (format[*index] == 'h' || format[*index] == 'l') {
        info->length = format[*index];
        (*index)++;
    }

    if (format[*index] != '\0' &&
        strchr("cdfsu%", format[*index]) != NULL) {
        info->spec = format[*index];
        (*index)++;
    }
}


// ---------- CONVERTER ----------

int converter(unsigned long long num, char *str) {
    int i = 0;

    if (num == 0)
        str[i++] = '0';

    while (num != 0) {
        str[i++] = (num % 10) + '0';
        num /= 10;
    }

    str[i] = '\0';

    return i;
}


// ---------- MEMORY MANAGEMENT ----------

int grow_capacity(format_result *result, size_t required) {
    size_t new_capacity = result->capacity;

    if (new_capacity == 0)
        new_capacity = 64;

    while (new_capacity < required) {
        if (new_capacity > SIZE_MAX / 2) {
            new_capacity = required;
            break;
        }

        new_capacity *= 2;
    }

    char *temp = realloc(result->buffer, new_capacity);

    if (temp != NULL) {
        result->buffer = temp;
        result->capacity = new_capacity;
    }

    return temp != NULL;
}

int reserve_result(format_result *result, size_t additional) {
    int status = 1;

    if (additional > SIZE_MAX - result->length) {
        status = 0;
    } else {
        size_t required = result->length + additional;

        if (required > result->capacity)
            status = grow_capacity(result, required);
    }

    return status;
}

int append_char(format_result *result, char c) {
    int status = reserve_result(result, 1);

    if (status)
        result->buffer[result->length++] = c;

    return status;
}

int append_string(format_result *result,
                  const char *str, size_t length) {
    int status = 1;

    if (length > 0) {
        status = reserve_result(result, length);

        if (status) {
            memcpy(result->buffer + result->length, str, length);
            result->length += length;
        }
    }

    return status;
}


// ---------- APPEND NUMBERS ----------

int append_reversed(format_result *result,
                    const char *digits, int count) {
    int status = 1;

    for (int i = count - 1; i >= 0 && status; i--)
        status = append_char(result, digits[i]);

    return status;
}

int append_unsigned(format_result *result,
                    unsigned long long num) {
    char digits[21];
    int count = converter(num, digits);
    int status = append_reversed(result, digits, count);

    return status;
}


// ---------- SPECIFIER CONVERTERS ----------

int convert_char(va_list *ar, format_result *result) {
    char c = (char)va_arg(*ar, int);
    int status = append_char(result, c);

    return status;
}

int convert_string(va_list *ar,
                   format_result *result,
                   format_specifier *info) {
    const char *str = va_arg(*ar, char *);
    int status = 1;
    size_t len = 0;

    if (str != NULL) {
        if (info->precision_present) {
             while (len < (size_t)info->precision && str[len] != '\0')
                len++;
        } else {
            len = strlen(str);
        }
    } else {
        status = 0;
    }
    
    if (status) {
        status = append_string(result, str, len);
    }

    return status;
}

int convert_signed(va_list *ar,
                   format_specifier *info,
                   format_result *result) {
    long long num = 0;

    if (info->length == 'h') {
        num = (short)va_arg(*ar, int);
    } else if (info->length == 'l') {
        num = va_arg(*ar, long);
    } else {
        num = va_arg(*ar, int);
    }

    unsigned long long magnitude = (unsigned long long)num;
    int status = 1;
    int zeros = 0;
    int suppress_zero = info->precision_present &&
                    info->precision == 0 &&
                    num == 0;

    if (num < 0) {
        status = append_char(result, '-');
        magnitude = 0ULL - magnitude;
    }
    else if (info->flag_plus) {
        status = append_char(result, '+');
    }
    else if (info->flag_space) {
        status = append_char(result, ' ');
    }

    if (info->precision_present && !suppress_zero) {
        int numbers = count_digits(magnitude);
        zeros = info->precision - numbers;
    }

    while (zeros > 0 && status) {
        status = append_char(result, '0');
        zeros--;
    }

    if (status && !suppress_zero)
        status = append_unsigned(result, magnitude);

    return status;
}

int convert_unsigned(va_list *ar,
                     format_specifier *info,
                     format_result *result) {
    unsigned long long num = 0;
    int status = 1;

    if (info->length == 'h') {
        num = (unsigned short)va_arg(*ar, int);
    } else if (info->length == 'l') {
        num = va_arg(*ar, unsigned long);
    } else {
        num = va_arg(*ar, unsigned int);
    }

    int zeros = 0;
    int suppress_zero = info->precision_present &&
                    info->precision == 0 &&
                    num == 0;

    if (info->precision_present && !suppress_zero) {
        int numbers = count_digits(num);
        zeros = info->precision - numbers;
    }

    while (zeros > 0 && status) {
        status = append_char(result, '0');
        zeros--;
    }

    if (status && !suppress_zero)
        status = append_unsigned(result, num);

    return status;
}

int convert_float(va_list *ar,
                  format_specifier *info,
                  format_result *result) {
    double num = va_arg(*ar, double);

    unsigned long long scale = 1;
    unsigned long long rounded = 0;
    unsigned long long int_part = 0;
    unsigned long long frac_part = 0;

    char whole[21];
    char fraction[21];

    int precision = info->precision_present
                    ? info->precision : 6;

    int status = 1;

    if (precision > 18 || !isfinite(num))
        status = 0;

    if (status) {
        for (int k = 0; k < precision; k++)
            scale *= 10;

        long double scaled = rintl(fabsl((long double)num) * scale);

        if (scaled >= 18446744073709551616.0L) {
            status = 0;
        } else {
            rounded = (unsigned long long)scaled;
            int_part = rounded / scale;
            frac_part = rounded % scale;
        }
    }

    if (status && signbit(num))
        status = append_char(result, '-');
    else if (status && info->flag_plus) {
        status = append_char(result, '+');
    }
    else if (status && info->flag_space) {
        status = append_char(result, ' ');
    }

    int whole_count = 0;
    int frac_count = 0;

    if (status) {
        whole_count = converter(int_part, whole);
        frac_count = converter(frac_part, fraction);

        status = append_reversed(result, whole, whole_count);
    }

    if (status && precision > 0) {
        status = append_char(result, '.');

        for (int k = 0; k < precision - frac_count && status; k++)
            status = append_char(result, '0');

        if (status)
            status = append_reversed(result, fraction, frac_count);
    }

    return status;
}


// ---------- SPECIFIER PROCESSOR ----------

int process_specifier(va_list *ar,
                      format_specifier *info,
                      format_result *result) {
    int status = 0;

    switch (info->spec) {
        case 'c':
            status = convert_char(ar, result);
            break;

        case 's':
            status = convert_string(ar, result, info);
            break;

        case 'd':
            status = convert_signed(ar, info, result);
            break;

        case 'u':
            status = convert_unsigned(ar, info, result);
            break;

        case 'f':
            status = convert_float(ar, info, result);
            break;

        case '%':
            status = append_char(result, '%');
            break;

        default:
            status = 0;
            break;
    }

    return status;
}

int apply_width(format_result *result, format_specifier *info) {
    size_t padding = 0;
    int status = 1;

    if (info->width > 0 && (size_t)info->width > result->length) {
        padding = (size_t)info->width - result->length;
    }

    if (padding > 0) {
        status = reserve_result(result, padding);

        if (status) {
            if (info->flag_minus == 0) {
                memmove(result->buffer + padding,
                        result->buffer,
                        result->length);

                memset(result->buffer, ' ', padding);
            } else {
                memset(result->buffer + result->length, ' ', padding);
            }

            result->length += padding;
        }
    }

    return status;
}


// ---------- MAIN FUNCTION ----------

int s21_vsprintf(char *str, const char *format, va_list args) {
    int i = 0;
    size_t j = 0;

    int status = 1;

    va_list ar;
    va_copy(ar, args);

    while (format[i] != '\0' && status) {
        if (format[i] == '%') {
            format_specifier info = {0};
            format_result result = {0};

            parse_format(format, &i, &info);

            status = process_specifier(&ar, &info, &result);

            if (status)
                status = apply_width(&result, &info);

            if (status && result.length > (size_t)INT_MAX - j)
                status = 0;

            if (status) {
                memcpy(str + j, result.buffer, result.length);
                j += result.length;
            }

            free(result.buffer);

        } else {
            if (j >= INT_MAX) { 
                status = 0;
            } else {
                str[j++] = format[i++];
            }
        }
    }

    str[j] = '\0';

    va_end(ar);

    int return_value = status ? (int)j : -1;

    return return_value;
}

int s21_sprintf(char *str, const char *format, ...) {
    va_list args;
    va_start(args, format);

    int result = s21_vsprintf(str, format, args);

    va_end(args);

    return result;
}
