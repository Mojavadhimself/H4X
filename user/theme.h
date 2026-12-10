
#ifndef X4AGE_THEME_H
#define X4AGE_THEME_H

/* X4AGE identity */
#define X4AGE_NAME       "X4AGE"
#define X4AGE_VERSION    "1.2.0"
#define X4AGE_TAGLINE    "AMIRKABIR GENERATIONAL EDUCATION OPERATING SYSTEM"
#define X4AGE_ARCH       "RISC-V 64-bit"

/* ANSI colors */
#define X4AGE_RESET      "\033[0m"
#define X4AGE_PURPLE     "\033[38;5;141m"
#define X4AGE_CYAN       "\033[38;5;81m"
#define X4AGE_GREEN      "\033[38;5;82m"
#define X4AGE_YELLOW     "\033[38;5;220m"
#define X4AGE_RED        "\033[38;5;196m"
#define X4AGE_GRAY       "\033[38;5;245m"
#define X4AGE_WHITE      "\033[97m"

/* Text styles */
#define X4AGE_BOLD       "\033[1m"
#define X4AGE_DIM        "\033[2m"

/* Terminal controls */
#define X4AGE_CLEAR      "\033[2J\033[H"
#define X4AGE_HOME       "\033[H"

/* Temporary compatibility with existing source files */
#define H4X_RESET        X4AGE_RESET
#define H4X_PURPLE       X4AGE_PURPLE
#define H4X_CYAN         X4AGE_CYAN
#define H4X_GREEN        X4AGE_GREEN
#define H4X_YELLOW       X4AGE_YELLOW
#define H4X_RED          X4AGE_RED
#define H4X_GRAY         X4AGE_GRAY
#define H4X_WHITE        X4AGE_WHITE
#define H4X_BOLD         X4AGE_BOLD
#define H4X_DIM          X4AGE_DIM
#define H4X_CLEAR        X4AGE_CLEAR
#define H4X_HOME         X4AGE_HOME

#endif
