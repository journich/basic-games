/*
 * SPDX-License-Identifier: MIT
 * Copyright (c) 2025 Tim Buchalka
 *
 * BASIC Compatibility Layer Implementation
 *
 * This implementation wraps the Altair-C-Basic interpreter's functions
 * to provide a simple C interface for game ports. When USE_INTERPRETER
 * is defined, we link against the real interpreter; otherwise, we use
 * standalone implementations for testing.
 */

#include "basic_compat.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

#ifdef USE_INTERPRETER
/* ============================================================================
 * INTERPRETER-LINKED IMPLEMENTATION
 *
 * Uses the actual Altair-C-Basic interpreter library for 100% compatibility.
 * ============================================================================ */

#include "basic/basic.h"

/* Global interpreter state */
static basic_state_t *g_basic = NULL;

/* Static buffers for string returns */
static char g_string_buf[256];
static char g_input_buf[256];

bool basic_compat_init(int terminal_width) {
    if (g_basic) return true;  /* Already initialized */

    basic_config_t config = {
        .memory_size = BASIC8K_DEFAULT_MEMORY,
        .terminal_width = (terminal_width > 0) ? terminal_width : BASIC8K_DEFAULT_WIDTH,
        .want_trig = true,
        .input = stdin,
        .output = stdout
    };

    g_basic = basic_init(&config);
    return g_basic != NULL;
}

void basic_compat_cleanup(void) {
    if (g_basic) {
        basic_free(g_basic);
        g_basic = NULL;
    }
}

/* RND functions */
double bc_rnd(void) {
    if (!g_basic) basic_compat_init(0);
    mbf_t one = mbf_from_int16(1);
    mbf_t result = basic_rnd(g_basic, one);
    return mbf_to_double(result);
}

double bc_rnd_arg(double arg) {
    if (!g_basic) basic_compat_init(0);
    mbf_t mbf_arg = mbf_from_double(arg);
    mbf_t result = basic_rnd(g_basic, mbf_arg);
    return mbf_to_double(result);
}

int bc_rnd_int(int max) {
    return (int)(max * bc_rnd()) + 1;
}

int bc_rnd_range(int min, int max) {
    return (int)((max - min + 1) * bc_rnd()) + min;
}

void bc_rnd_reset(void) {
    if (!g_basic) basic_compat_init(0);
    rnd_init(&g_basic->rnd);
}

/* Output functions */
void bc_print_num(double value) {
    if (!g_basic) basic_compat_init(0);
    mbf_t mbf_val = mbf_from_double(value);
    io_print_number(g_basic, mbf_val);
}

void bc_print_num_ln(double value) {
    bc_print_num(value);
    bc_print_ln();
}

void bc_print_num_semi(double value) {
    bc_print_num(value);
    /* Semicolon: no newline, no zone advance */
}

void bc_print_num_comma(double value) {
    bc_print_num(value);
    /* Advance to next 14-column zone */
    if (!g_basic) basic_compat_init(0);
    int next_zone = ((g_basic->terminal_x / 14) + 1) * 14;
    io_tab(g_basic, next_zone);
}

void bc_print_str(const char *str) {
    if (!g_basic) basic_compat_init(0);
    if (str) io_print_cstring(g_basic, str);
}

void bc_print_str_ln(const char *str) {
    bc_print_str(str);
    bc_print_ln();
}

void bc_print_ln(void) {
    if (!g_basic) basic_compat_init(0);
    io_newline(g_basic);
}

void bc_tab(int column) {
    if (!g_basic) basic_compat_init(0);
    io_tab(g_basic, column);
}

void bc_spc(int count) {
    if (!g_basic) basic_compat_init(0);
    io_spc(g_basic, count);
}

int bc_pos(void) {
    if (!g_basic) basic_compat_init(0);
    return g_basic->terminal_x;
}

/* Input functions */
double bc_input_num(const char *prompt) {
    if (!g_basic) basic_compat_init(0);
    if (prompt) {
        io_print_cstring(g_basic, prompt);
    }
    io_print_cstring(g_basic, "? ");
    fflush(stdout);

    size_t len;
    if (io_input_line(g_basic, g_input_buf, sizeof(g_input_buf), &len)) {
        return atof(g_input_buf);
    }
    return 0;
}

const char *bc_input_str(const char *prompt) {
    if (!g_basic) basic_compat_init(0);
    if (prompt) {
        io_print_cstring(g_basic, prompt);
    }
    io_print_cstring(g_basic, "? ");
    fflush(stdout);

    size_t len;
    if (io_input_line(g_basic, g_input_buf, sizeof(g_input_buf), &len)) {
        return g_input_buf;
    }
    g_input_buf[0] = '\0';
    return g_input_buf;
}

double bc_input_num_default(void) {
    return bc_input_num(NULL);
}

const char *bc_input_str_default(void) {
    return bc_input_str(NULL);
}

/* Numeric functions - these use MBF for exact compatibility */
int bc_int(double x) {
    mbf_t mbf_x = mbf_from_double(x);
    mbf_t result = mbf_int(mbf_x);
    return (int)mbf_to_double(result);
}

int bc_sgn(double x) {
    mbf_t mbf_x = mbf_from_double(x);
    return mbf_sign(mbf_x);
}

double bc_abs(double x) {
    mbf_t mbf_x = mbf_from_double(x);
    mbf_t result = mbf_abs(mbf_x);
    return mbf_to_double(result);
}

double bc_sqr(double x) {
    mbf_t mbf_x = mbf_from_double(x);
    mbf_t result = mbf_sqr(mbf_x);
    return mbf_to_double(result);
}

double bc_sin(double x) {
    mbf_t mbf_x = mbf_from_double(x);
    mbf_t result = mbf_sin(mbf_x);
    return mbf_to_double(result);
}

double bc_cos(double x) {
    mbf_t mbf_x = mbf_from_double(x);
    mbf_t result = mbf_cos(mbf_x);
    return mbf_to_double(result);
}

double bc_tan(double x) {
    mbf_t mbf_x = mbf_from_double(x);
    mbf_t result = mbf_tan(mbf_x);
    return mbf_to_double(result);
}

double bc_atn(double x) {
    mbf_t mbf_x = mbf_from_double(x);
    mbf_t result = mbf_atn(mbf_x);
    return mbf_to_double(result);
}

double bc_log(double x) {
    mbf_t mbf_x = mbf_from_double(x);
    mbf_t result = mbf_log(mbf_x);
    return mbf_to_double(result);
}

double bc_exp(double x) {
    mbf_t mbf_x = mbf_from_double(x);
    mbf_t result = mbf_exp(mbf_x);
    return mbf_to_double(result);
}

/* String functions - use interpreter's string space */
const char *bc_left(const char *str, int n) {
    if (!g_basic) basic_compat_init(0);
    string_desc_t desc = string_create(g_basic, str);
    string_desc_t result = string_left(g_basic, desc, n);
    const char *data = string_get_data(g_basic, result);
    if (data) {
        size_t len = (result.length < sizeof(g_string_buf) - 1) ?
                     result.length : sizeof(g_string_buf) - 1;
        memcpy(g_string_buf, data, len);
        g_string_buf[len] = '\0';
    } else {
        g_string_buf[0] = '\0';
    }
    return g_string_buf;
}

const char *bc_right(const char *str, int n) {
    if (!g_basic) basic_compat_init(0);
    string_desc_t desc = string_create(g_basic, str);
    string_desc_t result = string_right(g_basic, desc, n);
    const char *data = string_get_data(g_basic, result);
    if (data) {
        size_t len = (result.length < sizeof(g_string_buf) - 1) ?
                     result.length : sizeof(g_string_buf) - 1;
        memcpy(g_string_buf, data, len);
        g_string_buf[len] = '\0';
    } else {
        g_string_buf[0] = '\0';
    }
    return g_string_buf;
}

const char *bc_mid(const char *str, int start, int n) {
    if (!g_basic) basic_compat_init(0);
    string_desc_t desc = string_create(g_basic, str);
    string_desc_t result = string_mid(g_basic, desc, start, n);
    const char *data = string_get_data(g_basic, result);
    if (data) {
        size_t len = (result.length < sizeof(g_string_buf) - 1) ?
                     result.length : sizeof(g_string_buf) - 1;
        memcpy(g_string_buf, data, len);
        g_string_buf[len] = '\0';
    } else {
        g_string_buf[0] = '\0';
    }
    return g_string_buf;
}

const char *bc_mid_to_end(const char *str, int start) {
    if (!str) return "";
    int len = strlen(str);
    return bc_mid(str, start, len - start + 1);
}

int bc_len(const char *str) {
    return str ? (int)strlen(str) : 0;
}

int bc_asc(const char *str) {
    if (!g_basic) basic_compat_init(0);
    string_desc_t desc = string_create(g_basic, str);
    return string_asc(g_basic, desc);
}

const char *bc_chr(int code) {
    if (!g_basic) basic_compat_init(0);
    string_desc_t result = string_chr(g_basic, (uint8_t)code);
    const char *data = string_get_data(g_basic, result);
    if (data && result.length > 0) {
        g_string_buf[0] = data[0];
        g_string_buf[1] = '\0';
    } else {
        g_string_buf[0] = '\0';
    }
    return g_string_buf;
}

double bc_val(const char *str) {
    if (!g_basic) basic_compat_init(0);
    string_desc_t desc = string_create(g_basic, str);
    mbf_t result = string_val(g_basic, desc);
    return mbf_to_double(result);
}

const char *bc_str(double x) {
    if (!g_basic) basic_compat_init(0);
    mbf_t mbf_x = mbf_from_double(x);
    string_desc_t result = string_str(g_basic, mbf_x);
    const char *data = string_get_data(g_basic, result);
    if (data) {
        size_t len = (result.length < sizeof(g_string_buf) - 1) ?
                     result.length : sizeof(g_string_buf) - 1;
        memcpy(g_string_buf, data, len);
        g_string_buf[len] = '\0';
    } else {
        g_string_buf[0] = '\0';
    }
    return g_string_buf;
}

const char *bc_concat(const char *a, const char *b) {
    if (!g_basic) basic_compat_init(0);
    string_desc_t desc_a = string_create(g_basic, a ? a : "");
    string_desc_t desc_b = string_create(g_basic, b ? b : "");
    string_desc_t result = string_concat(g_basic, desc_a, desc_b);
    const char *data = string_get_data(g_basic, result);
    if (data) {
        size_t len = (result.length < sizeof(g_string_buf) - 1) ?
                     result.length : sizeof(g_string_buf) - 1;
        memcpy(g_string_buf, data, len);
        g_string_buf[len] = '\0';
    } else {
        g_string_buf[0] = '\0';
    }
    return g_string_buf;
}

int bc_strcmp(const char *a, const char *b) {
    if (!g_basic) basic_compat_init(0);
    string_desc_t desc_a = string_create(g_basic, a ? a : "");
    string_desc_t desc_b = string_create(g_basic, b ? b : "");
    return string_compare(g_basic, desc_a, desc_b);
}

/* DATA/READ support */
static const char **g_data_values = NULL;
static int g_data_count = 0;
static int g_data_ptr = 0;

void bc_data_init(const char **values, int count) {
    g_data_values = values;
    g_data_count = count;
    g_data_ptr = 0;
}

double bc_read_num(void) {
    if (g_data_ptr < g_data_count) {
        return bc_val(g_data_values[g_data_ptr++]);
    }
    /* OUT OF DATA error in real BASIC */
    return 0;
}

const char *bc_read_str(void) {
    if (g_data_ptr < g_data_count) {
        return g_data_values[g_data_ptr++];
    }
    return "";
}

void bc_restore(void) {
    g_data_ptr = 0;
}

#else
/* ============================================================================
 * STANDALONE IMPLEMENTATION
 *
 * For testing/development when not linked against interpreter.
 * Uses the basic_rnd implementation for RND, standard C for everything else.
 * This is NOT guaranteed to match original BASIC output exactly!
 * ============================================================================ */

#include "basic_rnd.h"

static basic_rnd_state_t g_rnd_state;
static int g_terminal_x = 0;
static int g_terminal_width = 72;
static char g_string_buf[256];
static char g_input_buf[256];
static bool g_initialized = false;

bool basic_compat_init(int terminal_width) {
    if (g_initialized) return true;
    basic_rnd_init(&g_rnd_state);
    g_terminal_width = (terminal_width > 0) ? terminal_width : 72;
    g_terminal_x = 0;
    g_initialized = true;
    return true;
}

void basic_compat_cleanup(void) {
    g_initialized = false;
}

double bc_rnd(void) {
    if (!g_initialized) basic_compat_init(0);
    return basic_rnd_next(&g_rnd_state);
}

double bc_rnd_arg(double arg) {
    if (!g_initialized) basic_compat_init(0);
    return basic_rnd(&g_rnd_state, arg);
}

int bc_rnd_int(int max) {
    return (int)(max * bc_rnd()) + 1;
}

int bc_rnd_range(int min, int max) {
    return (int)((max - min + 1) * bc_rnd()) + min;
}

void bc_rnd_reset(void) {
    basic_rnd_init(&g_rnd_state);
}

void bc_print_num(double value) {
    /* BASIC format: leading space for positive, trailing space */
    if (value >= 0) putchar(' ');
    printf("%g ", value);
    /* Update column tracking (approximate) */
    g_terminal_x += 10;  /* Rough estimate */
}

void bc_print_num_ln(double value) {
    bc_print_num(value);
    bc_print_ln();
}

void bc_print_num_semi(double value) {
    bc_print_num(value);
}

void bc_print_num_comma(double value) {
    bc_print_num(value);
    int next_zone = ((g_terminal_x / 14) + 1) * 14;
    while (g_terminal_x < next_zone) {
        putchar(' ');
        g_terminal_x++;
    }
}

void bc_print_str(const char *str) {
    if (str) {
        printf("%s", str);
        g_terminal_x += strlen(str);
    }
}

void bc_print_str_ln(const char *str) {
    bc_print_str(str);
    bc_print_ln();
}

void bc_print_ln(void) {
    printf("\n");
    g_terminal_x = 0;
}

void bc_tab(int column) {
    if (g_terminal_x > column) {
        bc_print_ln();
    }
    while (g_terminal_x < column) {
        putchar(' ');
        g_terminal_x++;
    }
}

void bc_spc(int count) {
    for (int i = 0; i < count; i++) {
        putchar(' ');
        g_terminal_x++;
    }
}

int bc_pos(void) {
    return g_terminal_x;
}

double bc_input_num(const char *prompt) {
    if (prompt) printf("%s", prompt);
    printf("? ");
    fflush(stdout);
    if (fgets(g_input_buf, sizeof(g_input_buf), stdin)) {
        return atof(g_input_buf);
    }
    return 0;
}

const char *bc_input_str(const char *prompt) {
    if (prompt) printf("%s", prompt);
    printf("? ");
    fflush(stdout);
    if (fgets(g_input_buf, sizeof(g_input_buf), stdin)) {
        size_t len = strlen(g_input_buf);
        if (len > 0 && g_input_buf[len-1] == '\n') {
            g_input_buf[len-1] = '\0';
        }
        return g_input_buf;
    }
    g_input_buf[0] = '\0';
    return g_input_buf;
}

double bc_input_num_default(void) {
    return bc_input_num(NULL);
}

const char *bc_input_str_default(void) {
    return bc_input_str(NULL);
}

int bc_int(double x) { return (int)floor(x); }
int bc_sgn(double x) { return (x > 0) - (x < 0); }
double bc_abs(double x) { return fabs(x); }
double bc_sqr(double x) { return sqrt(x); }
double bc_sin(double x) { return sin(x); }
double bc_cos(double x) { return cos(x); }
double bc_tan(double x) { return tan(x); }
double bc_atn(double x) { return atan(x); }
double bc_log(double x) { return log(x); }
double bc_exp(double x) { return exp(x); }

const char *bc_left(const char *str, int n) {
    if (!str) return "";
    int len = strlen(str);
    if (n > len) n = len;
    if (n < 0) n = 0;
    strncpy(g_string_buf, str, n);
    g_string_buf[n] = '\0';
    return g_string_buf;
}

const char *bc_right(const char *str, int n) {
    if (!str) return "";
    int len = strlen(str);
    if (n > len) n = len;
    if (n < 0) n = 0;
    strcpy(g_string_buf, str + len - n);
    return g_string_buf;
}

const char *bc_mid(const char *str, int start, int n) {
    if (!str) return "";
    int len = strlen(str);
    start--;  /* Convert to 0-based */
    if (start < 0) start = 0;
    if (start >= len) { g_string_buf[0] = '\0'; return g_string_buf; }
    if (n > len - start) n = len - start;
    strncpy(g_string_buf, str + start, n);
    g_string_buf[n] = '\0';
    return g_string_buf;
}

const char *bc_mid_to_end(const char *str, int start) {
    if (!str) return "";
    int len = strlen(str);
    return bc_mid(str, start, len);
}

int bc_len(const char *str) { return str ? (int)strlen(str) : 0; }
int bc_asc(const char *str) { return (str && str[0]) ? (int)(unsigned char)str[0] : 0; }

const char *bc_chr(int code) {
    g_string_buf[0] = (char)code;
    g_string_buf[1] = '\0';
    return g_string_buf;
}

double bc_val(const char *str) { return str ? atof(str) : 0; }

const char *bc_str(double x) {
    sprintf(g_string_buf, "%g", x);
    return g_string_buf;
}

const char *bc_concat(const char *a, const char *b) {
    g_string_buf[0] = '\0';
    if (a) strcat(g_string_buf, a);
    if (b) strcat(g_string_buf, b);
    return g_string_buf;
}

int bc_strcmp(const char *a, const char *b) {
    return strcmp(a ? a : "", b ? b : "");
}

static const char **g_data_values = NULL;
static int g_data_count = 0;
static int g_data_ptr = 0;

void bc_data_init(const char **values, int count) {
    g_data_values = values;
    g_data_count = count;
    g_data_ptr = 0;
}

double bc_read_num(void) {
    if (g_data_ptr < g_data_count) {
        return atof(g_data_values[g_data_ptr++]);
    }
    return 0;
}

const char *bc_read_str(void) {
    if (g_data_ptr < g_data_count) {
        return g_data_values[g_data_ptr++];
    }
    return "";
}

void bc_restore(void) {
    g_data_ptr = 0;
}

#endif /* USE_INTERPRETER */
