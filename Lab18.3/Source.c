#include <stdio.h>
#include <time.h>

int main(void) {
    /* Шаг 1. Объявление служебных переменных */
    struct tm *mytime;
    time_t t;

    /* Шаг 2. Получение системного времени */
    t = time(NULL);

    /* Шаг 3. Трансформация его в структуру tm */
    mytime = localtime(&t);

    if (mytime == NULL) {
        printf("Ошибка получения локального времени.\n");
        return 1;
    }

    /* Шаг 4. Вывод текущего времени */
    printf("Текущее время: %02d:%02d:%02d\n",
           mytime->tm_hour, mytime->tm_min, mytime->tm_sec);

    /* Массив римских названий месяцев (индексы 0..11) */
    const char *roman_months[] = {
        "I", "II", "III", "IV", "V", "VI",
        "VII", "VIII", "IX", "X", "XI", "XII"
    };

   
    int month_roman_index = mytime->tm_mon;      
    int year = mytime->tm_year + 1900;           

    printf("Месяц: %s, Год: %d\n", roman_months[month_roman_index], year);

    return 0;
}
