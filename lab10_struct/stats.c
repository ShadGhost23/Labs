#include "common.c"

void stats_compute(const Storage *st, Stats *out)
{
    out->balance = 0.0;
    out->cat_count = 0;
    out->largest_index = -1;

    for (int i = 0; i < st->count; i++) {
        double a = st->items[i].amount;
        out->balance += a;

        if (out->largest_index < 0 ||
            a > st->items[out->largest_index].amount)
            out->largest_index = i;

        int found = -1;
        for (int j = 0; j < out->cat_count; j++) {
            if (strcmp(out->cats[j].name, st->items[i].category) == 0) {
                found = j; break;
            }
        }
        if (found >= 0) {
            out->cats[found].total += a;
        } else if (out->cat_count < MAX_CATS) {
            strncpy(out->cats[out->cat_count].name,
                    st->items[i].category, MAX_CAT_NAME - 1);
            out->cats[out->cat_count].name[MAX_CAT_NAME - 1] = '\0';
            out->cats[out->cat_count].total = a;
            out->cat_count++;
        }
    }
}