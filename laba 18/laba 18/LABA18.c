#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>
#include <locale.h>
#include <time.h>
#include <math.h>
#include <string.h>

#define MAXN 10

typedef struct
{
    char name;
    double x;
    double y;
} Point;

typedef struct
{
    char title[100];
    char date[20];
    int hour;
    int minute;
    int duration;
    char genre[30];
    double budget;
} Cinema;

void put_point(Point z);
double dist(Point z, Point w);
Point middle(Point z, Point w);
void quadrant(Point z);

void task1();
void task2();
void task3();
void task4();

void put_cinema(Cinema c);
void input_cinema(Cinema* c);

int main()
{
    int choice;

    setlocale(LC_ALL, ".UTF-8");

    do
    {
        printf("\n========== ЛАБОРАТОРНАЯ РАБОТА 18 ==========\n");
        printf("1 - Задание 1 (Точки на плоскости)\n");
        printf("2 - Задание 2 (Текущее время)\n");
        printf("3 - Задание 3 (Работа со структурой)\n");
        printf("4 - Индивидуальное задание (Киносеансы)\n");
        printf("0 - Выход\n");
        printf("Выберите пункт: ");
        scanf("%d", &choice);

        switch (choice)
        {
        case 1:
            task1();
            break;

        case 2:
            task2();
            break;

        case 3:
            task3();
            break;

        case 4:
            task4();
            break;

        case 0:
            printf("Завершение работы.\n");
            break;

        default:
            printf("Ошибка: неверный пункт меню.\n");
            break;
        }

    } while (choice != 0);

    return 0;
}

// Задание 1. Вывод точки
void put_point(Point z)
{
    printf("Точка %c (%.1lf, %.1lf)\n", z.name, z.x, z.y);
}

// Вычисление расстояния между точками
double dist(Point z, Point w)
{
    return sqrt(pow(w.x - z.x, 2) + pow(w.y - z.y, 2));
}

// Нахождение середины отрезка
Point middle(Point z, Point w)
{
    Point m;

    m.name = 'M';
    m.x = (z.x + w.x) / 2;
    m.y = (z.y + w.y) / 2;

    return m;
}

// Определение координатной четверти
void quadrant(Point z)
{
    if (z.x > 0 && z.y > 0)
    {
        printf("Точка находится в первой четверти.\n");
    }
    else if (z.x < 0 && z.y > 0)
    {
        printf("Точка находится во второй четверти.\n");
    }
    else if (z.x < 0 && z.y < 0)
    {
        printf("Точка находится в третьей четверти.\n");
    }
    else if (z.x > 0 && z.y < 0)
    {
        printf("Точка находится в четвертой четверти.\n");
    }
    else
    {
        printf("Точка находится на одной из координатных осей.\n");
    }
}

// Задание 1. Работа с точками
void task1()
{
    Point a, b, m;

    printf("\nВведите имя первой точки: ");
    scanf(" %c", &a.name);

    printf("Введите координаты первой точки x и y: ");
    scanf("%lf %lf", &a.x, &a.y);

    printf("\nВведите имя второй точки: ");
    scanf(" %c", &b.name);

    printf("Введите координаты второй точки x и y: ");
    scanf("%lf %lf", &b.x, &b.y);

    printf("\nПервая точка:\n");
    put_point(a);

    printf("Вторая точка:\n");
    put_point(b);

    printf("\nРасстояние между точками: %.2lf\n", dist(a, b));

    m = middle(a, b);

    printf("\nСередина отрезка:\n");
    put_point(m);

    printf("\nРасположение первой точки:\n");
    quadrant(a);

    printf("\nРасположение второй точки:\n");
    quadrant(b);
}

// Задание 2. Вывод текущего времени
void task2()
{
    time_t t;
    struct tm* mytime;

    char* days[] =
    {
        "воскресенье",
        "понедельник",
        "вторник",
        "среда",
        "четверг",
        "пятница",
        "суббота"
    };

    char* months[] =
    {
        "января",
        "февраля",
        "марта",
        "апреля",
        "мая",
        "июня",
        "июля",
        "августа",
        "сентября",
        "октября",
        "ноября",
        "декабря"
    };

    t = time(NULL);
    mytime = localtime(&t);

    printf("\nТекущее время:\n");

    printf("%02d:%02d:%02d\n",
        mytime->tm_hour,
        mytime->tm_min,
        mytime->tm_sec);

    printf("\nТекущая дата:\n");

    printf("%02d %s %d года\n",
        mytime->tm_mday,
        months[mytime->tm_mon],
        mytime->tm_year + 1900);

    printf("\nДень недели: %s\n", days[mytime->tm_wday]);

    printf("Сегодня %d-й день года.\n", mytime->tm_yday + 1);
}

// Задание 3. Создание и вывод структуры
void put_cinema(Cinema c)
{
    printf("\nНазвание фильма: %s\n", c.title);
    printf("Дата сеанса: %s\n", c.date);
    printf("Время сеанса: %02d:%02d\n", c.hour, c.minute);
    printf("Продолжительность: %d минут\n", c.duration);
    printf("Жанр: %s\n", c.genre);
    printf("Бюджет: %.2lf\n", c.budget);
}

// Ввод данных о киносеансе
void input_cinema(Cinema* c)
{
    printf("\nВведите название фильма: ");
    scanf(" %99[^\n]", c->title);

    printf("Введите дату сеанса: ");
    scanf(" %19[^\n]", c->date);

    printf("Введите время сеанса (часы и минуты): ");
    scanf("%d %d", &c->hour, &c->minute);

    printf("Введите продолжительность сеанса в минутах: ");
    scanf("%d", &c->duration);

    printf("Введите жанр фильма: ");
    scanf(" %29[^\n]", c->genre);

    printf("Введите бюджет фильма: ");
    scanf("%lf", &c->budget);
}

// Задание 3. Работа с одной структурой
void task3()
{
    Cinema c;

    printf("\nЗаполнение информации о киносеансе:\n");

    input_cinema(&c);

    printf("\nИнформация о киносеансе:\n");

    put_cinema(c);
}

// Индивидуальное задание №4
void task4()
{
    Cinema arr[MAXN];
    int n, i, found = 0;

    printf("\nВведите количество киносеансов (5..10): ");
    scanf("%d", &n);

    if (n < 5 || n > MAXN)
    {
        printf("Ошибка: количество записей должно быть от 5 до 10.\n");
        return;
    }

    // Ввод массива структур
    for (i = 0; i < n; i++)
    {
        printf("\n========== КИНОСЕАНС %d ==========\n", i + 1);
        input_cinema(&arr[i]);
    }

    // Поиск боевиков с 12 до 18 часов
    printf("\n===== БОЕВИКИ С 12:00 ДО 18:00 =====\n");

    for (i = 0; i < n; i++)
    {
        if (strcmp(arr[i].genre, "боевик") == 0 &&
            arr[i].hour >= 12 &&
            (arr[i].hour < 18 ||
                (arr[i].hour == 18 && arr[i].minute == 0)))
        {
            put_cinema(arr[i]);
            found = 1;
        }
    }

    if (found == 0)
    {
        printf("Подходящие киносеансы не найдены.\n");
    }
}