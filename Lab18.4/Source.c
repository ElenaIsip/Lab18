#include <stdio.h>
#include <string.h>
#include <time.h>

#define SCREEN_WIDTH 80

#define PADDING 10

void print_centered(const char *text) {
    int len = (int)strlen(text);
    int left_padding = (SCREEN_WIDTH - len) / 2;
    if (left_padding < 0) left_padding = 0;
    printf("%*s%s\n", left_padding, "", text);
}

int main(void) {
 
    time_t t = time(NULL);
    struct tm *mytime = localtime(&t);
    if (mytime == NULL) {
        printf("Ошибка получения времени.\n");
        return 1;
    }

    /* Формирование строк с данными */
    char line_time[128];
    char line_date[128];

    sprintf(line_time, "Текущее время: %02d:%02d:%02d",
            mytime->tm_hour, mytime->tm_min, mytime->tm_sec);

    const char *roman_months[] = {
        "I", "II", "III", "IV", "V", "VI",
        "VII", "VIII", "IX", "X", "XI", "XII"
    };
    int month_idx = mytime->tm_mon;
    int year = mytime->tm_year + 1900;

    sprintf(line_date, "Месяц: %s, Год: %d",
            roman_months[month_idx], year);

    int inner_width = SCREEN_WIDTH - 2 * PADDING;   /* = 60 */


    char border[SCREEN_WIDTH + 1];
    for (int i = 0; i < inner_width; i++) border[i] = '*';
    border[inner_width] = '\0';


    char blank[SCREEN_WIDTH + 1];
    for (int i = 0; i < inner_width; i++) blank[i] = ' ';
    blank[inner_width] = '\0';


    char window_time[SCREEN_WIDTH + 1];
    char window_date[SCREEN_WIDTH + 1];


    int len_time = (int)strlen(line_time);
    int len_date = (int)strlen(line_date);

    int pad_time = (inner_width - len_time) / 2;
    int pad_date = (inner_width - len_date) / 2;
    if (pad_time < 0) pad_time = 0;
    if (pad_date < 0) pad_date = 0;


    sprintf(window_time, "%*s%s%*s",
            pad_time, "", line_time,
            inner_width - pad_time - len_time, "");
    sprintf(window_date, "%*s%s%*s",
            pad_date, "", line_date,
            inner_width - pad_date - len_date, "");



    printf("%*s%s\n", PADDING, "", border);
  
    printf("%*s*%*s*\n", PADDING, "", inner_width - 2, "", "");

    printf("%*s*%s*\n", PADDING, "", window_time);
 
    printf("%*s*%s*\n", PADDING, "", window_date);
  
    printf("%*s*%*s*\n", PADDING, "", inner_width - 2, "", "");

    printf("%*s%s\n", PADDING, "", border);

    return 0;
}
