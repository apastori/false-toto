#ifndef FALSE_TOTO_CLI_H
#define FALSE_TOTO_CLI_H

typedef enum {
    FALSE_TOTO_NONE,
    FALSE_TOTO_HELP,
    FALSE_TOTO_VERSION
} false_toto_flag;

false_toto_flag scan_meta_flags(int argc, char *argv[]);
void print_help(void);
void print_version(void);
void print_extra_args_notice(void);

#endif /* FALSE_TOTO_CLI_H */
