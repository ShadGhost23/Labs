#include "common.c"

int storage_valid_date(const char *date)
{
    if (strlen(date) != 10) return 0;
    for (int i = 0; i < 10; i++) {
        if (i == 4 || i == 7) {
            if (date[i] != '-') return 0;
        } else {
            if (!isdigit((unsigned char)date[i])) return 0;
        }
    }
    return 1;
}

int storage_load(Storage *st, const char *filename, int *bad_lines)
{
    *bad_lines = 0;
    st->count = 0;

    FILE *f = fopen(filename, "r");
    if (!f) return 1;

    char line[256];
    while (fgets(line, sizeof(line), f) && st->count < MAX_RECORDS) {
        char date[MAX_DATE], category[MAX_CATEGORY];
        double amount;

        int only_space = 1;
        for (int i = 0; line[i]; i++)
            if (!isspace((unsigned char)line[i])) { only_space = 0; break; }
        if (only_space) continue;

        int ok = sscanf(line, "%15s %31s %lf", date, category, &amount);
        if (ok != 3 || !storage_valid_date(date) || amount <= 0) {
            (*bad_lines)++;
            fprintf(stderr, "[storage] Битая строка пропущена: %s", line);
            continue;
        }

        strncpy(st->items[st->count].date, date, MAX_DATE - 1);
        st->items[st->count].date[MAX_DATE - 1] = '\0';
        strncpy(st->items[st->count].category, category, MAX_CATEGORY - 1);
        st->items[st->count].category[MAX_CATEGORY - 1] = '\0';
        st->items[st->count].amount = amount;
        st->count++;
    }
    fclose(f);
    return 0;
}

int storage_save(const Storage *st, const char *filename)
{
    FILE *f = fopen(filename, "w");
    if (!f) return -1;
    for (int i = 0; i < st->count; i++)
        fprintf(f, "%s %s %.2f\n",
                st->items[i].date,
                st->items[i].category,
                st->items[i].amount);
    fclose(f);
    return 0;
}

int storage_add(Storage *st, const char *date,
                const char *category, double amount)
{
    if (st->count >= MAX_RECORDS) return -1;
    strncpy(st->items[st->count].date, date, MAX_DATE - 1);
    st->items[st->count].date[MAX_DATE - 1] = '\0';
    strncpy(st->items[st->count].category, category, MAX_CATEGORY - 1);
    st->items[st->count].category[MAX_CATEGORY - 1] = '\0';
    st->items[st->count].amount = amount;
    st->count++;
    return 0;
}