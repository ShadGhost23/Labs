/* common.c — общие объявления. НЕ компилируется отдельно,
   только #include-ится в другие .c. */
#ifndef COMMON_C
#define COMMON_C

#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include <stdlib.h>

#define MAX_RECORDS   1000
#define MAX_CATEGORY  32
#define MAX_DATE      16
#define MAX_CATS      64
#define MAX_CAT_NAME  32
#define MAX_LIMITS    32

typedef struct {
    char   date[MAX_DATE];
    char   category[MAX_CATEGORY];
    double amount;
} Record;

typedef struct {
    Record items[MAX_RECORDS];
    int    count;
} Storage;

typedef struct {
    char   name[MAX_CAT_NAME];
    double total;
} CategoryTotal;

typedef struct {
    double        balance;
    int           cat_count;
    CategoryTotal cats[MAX_CATS];
    int           largest_index;
} Stats;

typedef struct {
    char   category[MAX_CATEGORY];
    double limit;
} CategoryLimit;

typedef struct {
    CategoryLimit items[MAX_LIMITS];
    int           count;
} Limits;

/* --- прототипы --- */
/* storage */
int  storage_load(Storage *st, const char *filename, int *bad_lines);
int  storage_save(const Storage *st, const char *filename);
int  storage_add(Storage *st, const char *date,
                 const char *category, double amount);
int  storage_valid_date(const char *date);

/* stats */
void stats_compute(const Storage *st, Stats *out);

/* limits */
void   limits_init(Limits *l);
void   limits_set(Limits *l, const char *category, double limit);
double limits_remaining(const Limits *l, const Storage *st, const char *category);
void   limits_check_all(const Limits *l, const Storage *st);

/* ui */
void ui_run(Storage *st, Limits *lim);

#endif /* COMMON_C */