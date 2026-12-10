#include <stdio.h>

int  storage_load(const char *filename);
int  storage_save(const char *filename);
void ui_run(void);

int main(void)
{
    const char *filename = "budget.txt";
    storage_load(filename);
    ui_run();
    if (storage_save(filename) == 0)
        printf("Данные сохранены в %s\n", filename);
    else
        printf("Ошибка сохранения %s\n", filename);
    return 0;
}