#include "common.c"

int main(void)
{
    const char *filename = "budget.txt";
    Storage st;
    Limits  lim;
    int bad_lines = 0;

    limits_init(&lim);

    int rc = storage_load(&st, filename, &bad_lines);
    if (rc == 1)
        printf("Файл %s не найден — начинаем с пустого хранилища.\n", filename);
    else if (rc < 0) {
        fprintf(stderr, "Ошибка открытия %s\n", filename);
        return 1;
    } else {
        printf("Загружено %d записей", st.count);
        if (bad_lines > 0) printf(" (пропущено битых: %d)", bad_lines);
        printf(".\n");
    }

    ui_run(&st, &lim);

    if (storage_save(&st, filename) == 0)
        printf("Данные сохранены в %s (%d записей).\n", filename, st.count);
    else
        fprintf(stderr, "Не удалось сохранить %s.\n", filename);

    return 0;
}