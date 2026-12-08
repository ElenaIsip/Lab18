#include <stdio.h>
#include <stdlib.h>
#include <math.h>

/* 1. Структура, содержащая запись о координатной точке */
struct point {
    float x;
    float y;
    char name;
};

// Объявление typedef для удобства
typedef struct point Point;

/* 2. Отображение точки в отдельной функции */
void put_point(Point z) {
    printf("point %c (%.1f, %.1f)", z.name, z.x, z.y);
}

/* 3. Вычисление декартова расстояния между двумя точками */
float dist(Point z, Point w) {
    float dx = z.x - w.x;
    float dy = z.y - w.y;
    return sqrtf(dx * dx + dy * dy);
}

/* 4. Получение новой точки — середины отрезка между двумя точками */
Point midpoint(Point z, Point w) {
    Point mid;
    mid.x = (z.x + w.x) / 2.0f;
    mid.y = (z.y + w.y) / 2.0f;
    mid.name = 'M'; // Середина (Midpoint)
    return mid;
}


int quadrant(Point z) {
    if (z.x == 0.0f && z.y == 0.0f) return -1;
    if (z.x == 0.0f || z.y == 0.0f) return 0;
    if (z.x > 0.0f && z.y > 0.0f) return 1;
    if (z.x < 0.0f && z.y > 0.0f) return 2;
    if (z.x < 0.0f && z.y < 0.0f) return 3;
    if (z.x > 0.0f && z.y < 0.0f) return 4;
    return 0; // на всякий случай
}

/* Вспомогательная функция для красивого вывода четверти */
void print_quadrant(Point z) {
    int q = quadrant(z);
    printf("Точка %c ", z.name);
    switch (q) {
        case 1: printf("находится в I четверти"); break;
        case 2: printf("находится во II четверти"); break;
        case 3: printf("находится в III четверти"); break;
        case 4: printf("находится в IV четверти"); break;
        case 0: printf("лежит на координатной оси"); break;
        case -1: printf("находится в начале координат"); break;
        default: printf("— ошибка определения");
    }
    printf("\n");
}

int main(void) {
   
    Point a = { 1.0f, 2.0f, 'A' };  
    Point b;
    b.name = 'B'; b.x = 5.0f; b.y = -3.0f; 

    printf("--- Исходные точки ---\n");
    put_point(a); printf("\n");
    put_point(b); printf("\n\n");

    /* 3. Расстояние между точками a и b */
    printf("Расстояние между %c и %c: %.2f\n\n", a.name, b.name, dist(a, b));

    /* 4. Ввод двух точек пользователем и вычисление середины */
    Point u, v;
    printf("Введите первую точку (x y): ");
    if (scanf("%f %f", &u.x, &u.y) != 2) {
        printf("Ошибка ввода!\n");
        return 1;
    }
    u.name = 'U';

    printf("Введите вторую точку (x y): ");
    if (scanf("%f %f", &v.x, &v.y) != 2) {
        printf("Ошибка ввода!\n");
        return 1;
    }
    v.name = 'V';

    printf("\n--- Введённые точки ---\n");
    put_point(u); printf("\n");
    put_point(v); printf("\n\n");

    printf("Расстояние между %c и %c: %.2f\n\n", u.name, v.name, dist(u, v));

    Point mid = midpoint(u, v);
    printf("Середина отрезка между %c и %c:\n", u.name, v.name);
    put_point(mid); printf("\n\n");

    /* 5*. Определение четвертей */
    printf("--- Координатные четверти ---\n");
    print_quadrant(a);
    print_quadrant(b);
    print_quadrant(u);
    print_quadrant(v);
    print_quadrant(mid);

    system("pause"); 
    return 0;
}
