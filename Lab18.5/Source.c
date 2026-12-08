#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* 1. Создание структуры для хранения записи «Рейс» */
struct Flight {
    int flight_number;      /* № Авиарейса */
    char departure_time[6]; /* Время вылета (формат ЧЧ:ММ) */
    char arrival_time[6];   /* Время прилета (формат ЧЧ:ММ) */
    char destination[50];   /* Направление */
    char aircraft_model[50];/* Марка самолета */
    int distance;           /* Расстояние (км) */
};

/* Вспомогательная функция для перевода времени "ЧЧ:ММ" в минуты от начала суток */
int time_to_minutes(const char* time_str) {
    int hours, minutes;
    if (sscanf(time_str, "%d:%d", &hours, &minutes) != 2) {
        return 0; // В случае ошибки формата
    }
    return hours * 60 + minutes;
}

/* Вывод одной записи на экран */
void print_flight(struct Flight f) {
    printf("--------------------------------------------------\n");
    printf("Рейс №:         %d\n", f.flight_number);
    printf("Время вылета:   %s\n", f.departure_time);
    printf("Время прилета:  %s\n", f.arrival_time);
    printf("Направление:    %s\n", f.destination);
    printf("Марка самолета: %s\n", f.aircraft_model);
    printf("Расстояние:     %d км\n", f.distance);
    printf("--------------------------------------------------\n");
}

int main(void) {
    int n;
    
   
    do {
        printf("Введите количество рейсов для добавления (от 5 до 10): ");
        if (scanf("%d", &n) != 1) {
            while (getchar() != '\n'); // Очистка буфера ввода при ошибке
            n = 0;
        }
    } while (n < 5 || n > 10);

    struct Flight* flights = (struct Flight*)malloc(n * sizeof(struct Flight));
    if (flights == NULL) {
        printf("Ошибка выделения памяти!\n");
        return 1;
    }

    /* Ввод данных */
    for (int i = 0; i < n; i++) {
        printf("\n=== Ввод данных для рейса #%d ===\n", i + 1);
        
        printf("Номер авиарейса: ");
        scanf("%d", &flights[i].flight_number);
        
        printf("Время вылета (ЧЧ:ММ): ");
        scanf("%5s", flights[i].departure_time);
        
        printf("Время прилета (ЧЧ:ММ): ");
        scanf("%5s", flights[i].arrival_time);
        
        printf("Направление: ");
        scanf(" %[^\n]", flights[i].destination); // Чтение строки с пробелами
        
        printf("Марка самолета: ");
        scanf(" %[^\n]", flights[i].aircraft_model);
        
        printf("Расстояние (км): ");
        scanf("%d", &flights[i].distance);
    }

    printf("\n\n================ СПИСОК ВСЕХ РЕЙСОВ ================\n");
    for (int i = 0; i < n; i++) {
        print_flight(flights[i]);
    }

    
    int max_duration_idx = 0;
    int max_duration = -1;

    for (int i = 0; i < n; i++) {
        int dep_min = time_to_minutes(flights[i].departure_time);
        int arr_min = time_to_minutes(flights[i].arrival_time);
        
        int duration = arr_min - dep_min;
        
        
        if (duration < 0) {
            duration += 24 * 60; // Добавляем сутки в минутах
        }

       
        if (duration > max_duration) {
            max_duration = duration;
            max_duration_idx = i;
        }
    }

  
    printf("\n============ РЕЙС С МАКСИМАЛЬНОЙ ДЛИТЕЛЬНОСТЬЮ ============\n");
    printf("Длительность полета: %d ч. %d мин.\n", max_duration / 60, max_duration % 60);
    print_flight(flights[max_duration_idx]);

   
    free(flights);

    return 0;
}
