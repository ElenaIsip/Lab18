#include <stdio.h>
#include <time.h>

int main(void) {

    struct tm *mytime;  
    time_t t;          

  
    t = time(NULL);

   
    mytime = localtime(&t);

  
    if (mytime == NULL) {
        printf("Ошибка получения локального времени.\n");
        return 1;
    }

    printf("Текущее время: %02d:%02d:%02d\n", 
           mytime->tm_hour, mytime->tm_min, mytime->tm_sec);

    // Дополнительно можно вывести дату
    printf("Дата: %02d.%02d.%d\n", 
           mytime->tm_mday, 
           mytime->tm_mon + 1,   // tm_mon от 0 до 11
           mytime->tm_year + 1900); // tm_year от 1900

    return 0;
}
