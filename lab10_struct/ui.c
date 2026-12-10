#include <stdio.h>
#include <string.h>

#define MAX_RECORDS 1000
#define MAX_CATEGORY 32
#define MAX_DATE 16
#define MAX_CATS 64
#define MAX_CAT_NAME 32

typedef struct {
    char date[MAX_DATE];
    char category[MAX_CATEGORY];
    double amount;
} Record;

typedef struct {
    char name[MAX_CAT_NAME];
    double total;
} CategoryTotal;

extern Record records[MAX_RECORDS];
extern int record_count;

/* прототипы функций из других .c */
int  storage_add(const char *date, const char *category, double amount);
double stats_balance(void);
int  stats_by_category(CategoryTotal out[], int max);
int  stats_largest_expense(void);
void limits_set(const char *category, double limit);
double limits_remaining(const char *category);
void limits_check_all(void);

static void ui_print_summary(void)
{
    printf("\n===== СВОДКА =====\n");
    printf("Всего трат: %d\n", record_count);
    printf("Баланс (сумма трат): %.2f\n\n", stats_balance());

    CategoryTotal cats[MAX_CATS];
    int n = stats_by_category(cats, MAX_CATS);

    printf("По категориям:\n");
    for (int i = 0; i < n; i++)
        printf("  %-15s %10.2f\n", cats[i].name, cats[i].total);

    int big = stats_largest_expense();
    if (big >= 0)
        printf("\nСамая крупная трата: %s | %s | %.2f\n",
               records[big].date, records[big].category, records[big].amount);

    printf("\nРасходы по категориям (столбики):\n");
    double max_total = 0.0;
    for (int i = 0; i < n; i++)
        if (cats[i].total > max_total) max_total = cats[i].total;

    const int BAR_WIDTH = 40;
    for (int i = 0; i < n; i++) {
        int len = max_total > 0 ? (int)(cats[i].total / max_total * BAR_WIDTH) : 0;
        if (len == 0 && cats[i].total > 0) len = 1;
        printf("  %-12s | ", cats[i].name);
        for (int k = 0; k < len; k++) putchar('#');
        printf(" %.2f\n", cats[i].total);
    }

    printf("\n");
    limits_check_all();
    printf("\n");
}

static void ui_add_expense(void)
{
    char date[MAX_DATE], category[MAX_CATEGORY];
    double amount;
    printf("Дата (YYYY-MM-DD): ");
    if (scanf("%15s", date) != 1) return;
    printf("Категория: ");
    if (scanf("%31s", category) != 1) return;
    printf("Сумма: ");
    if (scanf("%lf", &amount) != 1) return;
    if (amount <= 0) { printf("Сумма должна быть положительной.\n"); return; }
    if (storage_add(date, category, amount) != 0) { printf("Хранилище переполнено!\n"); return; }
    printf("Запись добавлена.\n");
    limits_check_all();
}

static void ui_set_limit(void)
{
    char category[MAX_CATEGORY];
    double limit;
    printf("Категория: ");
    if (scanf("%31s", category) != 1) return;
    printf("Лимит: ");
    if (scanf("%lf", &limit) != 1) return;
    limits_set(category, limit);
    printf("Лимит для '%s' = %.2f, остаток %.2f\n",
           category, limit, limits_remaining(category));
}

void ui_run(void)
{
    int choice;
    do {
        printf("\n===== ЛИЧНЫЕ ФИНАНСЫ =====\n");
        printf("1. Добавить трату\n");
        printf("2. Показать сводку\n");
        printf("3. Задать лимит на категорию\n");
        printf("4. Проверить лимиты\n");
        printf("0. Выход\n");
        printf("Выбор: ");
        if (scanf("%d", &choice) != 1) { while (getchar() != '\n'); continue; }
        switch (choice) {
        case 1: ui_add_expense(); break;
        case 2: ui_print_summary(); break;
        case 3: ui_set_limit(); break;
        case 4: limits_check_all(); break;
        case 0: printf("Выход...\n"); break;
        default: printf("Неверный выбор.\n");
        }
    } while (choice != 0);
}