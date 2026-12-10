#include "common.c"

/* ---- вспомогательные (ввод с проверкой) ---- */
static int read_int(const char *prompt, int *out)
{
    char buf[64];
    printf("%s", prompt);
    if (!fgets(buf, sizeof(buf), stdin)) return 0;
    char *end;
    long v = strtol(buf, &end, 10);
    while (isspace((unsigned char)*end)) end++;
    if (end == buf || *end != '\0') return 0;
    *out = (int)v;
    return 1;
}

static int read_double(const char *prompt, double *out)
{
    char buf[64];
    printf("%s", prompt);
    if (!fgets(buf, sizeof(buf), stdin)) return 0;
    char *end;
    double v = strtod(buf, &end);
    while (isspace((unsigned char)*end)) end++;
    if (end == buf || *end != '\0') return 0;
    *out = v;
    return 1;
}

static int read_word(const char *prompt, char *out, int size)
{
    printf("%s", prompt);
    if (!fgets(out, size, stdin)) return 0;
    out[strcspn(out, "\n")] = '\0';
    if (out[0] == '\0') return 0;
    for (int i = 0; out[i]; i++)
        if (isspace((unsigned char)out[i])) return 0;
    return 1;
}

static void print_bar(const char *name, double value, double max, int width)
{
    int len = max > 0 ? (int)(value / max * width) : 0;
    if (len == 0 && value > 0) len = 1;
    printf("  %-12s | ", name);
    for (int i = 0; i < len; i++) putchar('#');
    for (int i = len; i < width; i++) putchar(' ');
    printf(" %9.2f\n", value);
}

static void ui_show_summary(const Storage *st, const Limits *lim)
{
    printf("\n╔══════════════════════════ СВОДКА ══════════════════════════╗\n");
    printf("  Всего записей: %d\n", st->count);

    if (st->count == 0) {
        printf("  (пусто — добавьте трату)\n");
        printf("╚════════════════════════════════════════════════════════════╝\n");
        return;
    }

    Stats s;
    stats_compute(st, &s);

    printf("  Баланс (сумма трат): %.2f\n", s.balance);

    printf("\n  По категориям:\n");
    for (int i = 0; i < s.cat_count; i++)
        printf("    %-15s %10.2f\n", s.cats[i].name, s.cats[i].total);

    if (s.largest_index >= 0) {
        const Record *r = &st->items[s.largest_index];
        printf("\n  Крупнейшая трата: %s | %s | %.2f\n",
               r->date, r->category, r->amount);
    }

    printf("\n  Расходы по категориям (столбики):\n");
    double max_total = 0.0;
    for (int i = 0; i < s.cat_count; i++)
        if (s.cats[i].total > max_total) max_total = s.cats[i].total;
    for (int i = 0; i < s.cat_count; i++)
        print_bar(s.cats[i].name, s.cats[i].total, max_total, 30);

    printf("\n  Лимиты:\n");
    limits_check_all(lim, st);
    printf("╚════════════════════════════════════════════════════════════╝\n");
}

static void ui_add(Storage *st, Limits *lim)
{
    char date[MAX_DATE], category[MAX_CATEGORY];
    double amount;

    if (!read_word("  Дата (YYYY-MM-DD): ", date, sizeof(date))) {
        printf("  ✘ Пустой ввод.\n"); return;
    }
    if (!storage_valid_date(date)) {
        printf("  ✘ Неверный формат даты. Ожидается YYYY-MM-DD.\n"); return;
    }
    if (!read_word("  Категория: ", category, sizeof(category))) {
        printf("  ✘ Пустая категория.\n"); return;
    }
    if (!read_double("  Сумма: ", &amount)) {
        printf("  ✘ Это не число.\n"); return;
    }
    if (amount <= 0) {
        printf("  ✘ Сумма должна быть > 0.\n"); return;
    }
    if (storage_add(st, date, category, amount) != 0) {
        printf("  ✘ Хранилище переполнено.\n"); return;
    }
    printf("  ✔ Добавлено: %s %s %.2f\n", date, category, amount);
    printf("\n  Проверка лимитов после добавления:\n");
    limits_check_all(lim, st);
}

static void ui_set_limit(Limits *lim, const Storage *st)
{
    char category[MAX_CATEGORY];
    double limit;

    if (!read_word("  Категория: ", category, sizeof(category))) {
        printf("  ✘ Пустая категория.\n"); return;
    }
    if (!read_double("  Лимит: ", &limit)) {
        printf("  ✘ Это не число.\n"); return;
    }
    if (limit <= 0) { printf("  ✘ Лимит должен быть > 0.\n"); return; }

    limits_set(lim, category, limit);
    printf("  ✔ Лимит для '%s' = %.2f, остаток %.2f\n",category, limit, limits_remaining(lim, st, category));
}

void ui_run(Storage *st, Limits *lim)
{
    int choice;
    do {
        printf("\n╔══════════════════════ ЛИЧНЫЕ ФИНАНСЫ ══════════════════════╗\n");
        printf("║  1.  Добавить трату                                         ║\n");
        printf("║  2.  Показать сводку                                        ║\n");
        printf("║  3.  Задать лимит на категорию                              ║\n");
        printf("║  4.  Проверить лимиты                                       ║\n");
        printf("║  0.  Выход (с сохранением в budget.txt)                     ║\n");
        printf("╚═════════════════════════════════════════════════════════════╝\n");

        if (!read_int("  Ваш выбор: ", &choice)) {
            printf("  ✘ Введите число.\n");
            continue;
        }

        switch (choice) {
        case 1: ui_add(st, lim);          break;
        case 2: ui_show_summary(st, lim); break;
        case 3: ui_set_limit(lim, st);    break;
        case 4:
            printf("\n  Лимиты:\n");
            limits_check_all(lim, st);
            break;
        case 0: printf("  До свидания!\n"); break;
        default: printf("  ✘ Нет такого пункта.\n");
        }
    } while (choice != 0);
}