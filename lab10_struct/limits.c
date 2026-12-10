#include "common.c"

void limits_init(Limits *l) { l->count = 0; }

void limits_set(Limits *l, const char *category, double limit)
{
    for (int i = 0; i < l->count; i++)
        if (strcmp(l->items[i].category, category) == 0) {
            l->items[i].limit = limit; return;
        }
    if (l->count < MAX_LIMITS) {
        strncpy(l->items[l->count].category, category, MAX_CATEGORY - 1);
        l->items[l->count].category[MAX_CATEGORY - 1] = '\0';
        l->items[l->count].limit = limit;
        l->count++;
    }
}

static double spent_in_category(const Storage *st, const char *category)
{
    double s = 0.0;
    for (int i = 0; i < st->count; i++)
        if (strcmp(st->items[i].category, category) == 0)
            s += st->items[i].amount;
    return s;
}

double limits_remaining(const Limits *l, const Storage *st, const char *category)
{
    for (int i = 0; i < l->count; i++)
        if (strcmp(l->items[i].category, category) == 0)
            return l->items[i].limit - spent_in_category(st, category);
    return 0.0;
}

void limits_check_all(const Limits *l, const Storage *st)
{
    if (l->count == 0) { printf("Лимиты не заданы.\n"); return; }
    int warned = 0;
    for (int i = 0; i < l->count; i++) {
        double spent = spent_in_category(st, l->items[i].category);
        double rem   = l->items[i].limit - spent;
        if (spent > l->items[i].limit) {
            printf("  ⚠  %-12s потрачено %8.2f / %8.2f  (перерасход %.2f)\n",
                   l->items[i].category, spent, l->items[i].limit, -rem);
            warned = 1;
        } else {
            printf("  ✔  %-12s потрачено %8.2f / %8.2f  (остаток %.2f)\n",
                   l->items[i].category, spent, l->items[i].limit, rem);
        }
    }
    if (warned) printf("  !!! Есть превышения лимитов !!!\n");
}