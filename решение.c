#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <locale.h>
#include <math.h>
#include <time.h>
#include <stdlib.h>
#include <string.h>

#define MAXPLAYERS 10

typedef struct
{
    char fam[30];
    int den;
    int mes;
    int god;
    char club[30];
    char amplua[30];
    int games;
    char place[30];
} Footballer;

double fun(double x);
int checkdata(int d, int m, int y, int tekyear);
int writefile(const char* fname, Footballer* arr, int size);

int main()
{
    int choice, mode, i, n, ty;
    double a, b, h, x;
    FILE* out;
    time_t t;
    struct tm* mytime = NULL;
    Footballer team[MAXPLAYERS];

    system("chcp 1251 > nul");
    setlocale(LC_CTYPE, "RUS");

    do
    {
        printf("\n===== ЛАБОРАТОРНАЯ РАБОТА №19 (ФАЙЛЫ) =====\n");
        printf("1 - Задание 1 (Дозапись числа 12.56 в number.txt)\n");
        printf("2 - Задание 2 (Табулирование функции в temp.txt)\n");
        printf("3 - Задание 3 (Запись структуры «Футболист» в footballers.txt)\n");
        printf("0 - Выход\n");
        printf("Выберите пункт: ");

        if (scanf("%d", &choice) != 1)
        {
            printf("Ошибка ввода. Программа завершена.\n");
            return 0;
        }

        switch (choice)
        {
        case 1:
            if ((out = fopen("number.txt", "at")) == NULL)
            {
                printf("Ошибка открытия файла number.txt\n");
                break;
            }
            fprintf(out, "%.2f\n", 12.56);
            fclose(out);
            printf("Число 12.56 добавлено в файл number.txt\n");
            break;

        case 2:
            printf("\nФункция: y = x^3 + 3*x^2 - 3 (вариант 9)\n");
            printf("Введите начало, конец интервала и шаг (a b h): ");
            if (scanf("%lf %lf %lf", &a, &b, &h) != 3 || a >= b || h <= 0.0)
            {
                printf("Ошибка: должно быть a < b и h > 0\n");
                break;
            }
            printf("Режим (1 - новый файл, 2 - дозапись): ");
            if (scanf("%d", &mode) != 1 || (mode != 1 && mode != 2))
            {
                printf("Ошибка: выберите 1 или 2\n");
                break;
            }

            if ((out = fopen("temp.txt", (mode == 1) ? "wt" : "at")) == NULL)
            {
                printf("Ошибка открытия файла temp.txt\n");
                break;
            }
            fprintf(out, "-----------------\n|   x   |  f(x) |\n-----------------\n");
            for (x = a; x <= b + h * 0.0001; x += h)
            {
                fprintf(out, "|%7.3lf|%7.3lf|\n", x, fun(x));
            }
            fprintf(out, "-----------------\n");
            fclose(out);
            printf("Таблица записана в файл temp.txt\n");
            break;

        case 3:
            t = time(NULL);
            mytime = localtime(&t);
            if (mytime == NULL)
            {
                printf("Не удалось определить текущую дату.\n");
                break;
            }
            ty = mytime->tm_year + 1900;

            printf("\nВведите количество записей (1..%d): ", MAXPLAYERS);
            if (scanf("%d", &n) != 1 || n < 1 || n > MAXPLAYERS)
            {
                printf("Ошибка: введите число от 1 до %d\n", MAXPLAYERS);
                break;
            }

            for (i = 0; i < n; i++)
            {
                printf("\nФутболист %d (строки без пробелов):\n", i + 1);
                printf("Фамилия: ");
                scanf("%29s", team[i].fam);
                printf("Дата рождения (день месяц год): ");
                if (scanf("%d %d %d", &team[i].den, &team[i].mes, &team[i].god) != 3 ||
                    checkdata(team[i].den, team[i].mes, team[i].god, ty) == 0)
                {
                    printf("Некорректная дата рождения.\n");
                    break;
                }
                printf("Клуб: ");
                scanf("%29s", team[i].club);
                printf("Амплуа: ");
                scanf("%29s", team[i].amplua);
                printf("Количество игр: ");
                if (scanf("%d", &team[i].games) != 1 || team[i].games < 0) { printf("Ошибка ввода игр\n"); break; }
                printf("Место рождения: ");
                scanf("%29s", team[i].place);
            }
            if (i < n)
            {
                break;
            }

            if (writefile("footballers.txt", team, n) == 0)
            {
                printf("Ошибка открытия файла footballers.txt\n");
            }
            else
            {
                printf("Данные записаны в файл footballers.txt\n");
            }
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

double fun(double x)
{
    return pow(x, 3) + 3.0 * pow(x, 2) - 3.0;
}

int checkdata(int d, int m, int y, int tekyear)
{
    return (m >= 1 && m <= 12 && d >= 1 && d <= 31 && y >= 1900 && y <= tekyear);
}

int writefile(const char* fname, Footballer* arr, int size)
{
    FILE* out;
    int i;

    if ((out = fopen(fname, "wt")) == NULL)
    {
        return 0;
    }
    for (i = 0; i < size; i++)
    {
        fprintf(out, "Фамилия: %s ; Дата: %02d.%02d.%04d ; Клуб: %s ; Амплуа: %s ; Игр: %d ; Место: %s\n",
            arr[i].fam, arr[i].den, arr[i].mes, arr[i].god, arr[i].club,
            arr[i].amplua, arr[i].games, arr[i].place);
    }
    fclose(out);
    return 1;
}