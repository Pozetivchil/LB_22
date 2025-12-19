#include <stdio.h>
#include <locale.h>
#include <stdlib.h>
#define _USE_MATH_DEFINES
#include <math.h>

// Вариант 1

typedef double (*TFun)(double);
double (*f)(double);
double f1(double x);
double f2(double x);
double f3(double x);
void puts_table(TFun, double, double , double);
int create_file_and_math_func(char file_name);

int main()
{
	setlocale(LC_ALL, "RUS");
	system("chcp 1251");

    //double a, b, h;
    //puts("Input a, b, h");
    //scanf("%lf%lf%lf", &a, &b, &h);
    //puts("\n\t Function - pow(sin(x / 2), 2) * exp(-M_PI / x)");
    
    TFun funcs[] = {f1, f2, f3};

    int first_choise = 1, second_choise = -1, func_choise = -1;

    printf("Выбете функцию: \n1. S() \n2. V() \n3. Y() \n");
    scanf("%d", &func_choise);
    f = funcs[func_choise - 1];

    puts("Выберете действие (для этого введите порядковый номер команды ниже):");
    while (first_choise != 4 || second_choise != 4)
    {
        printf("\nМеню");
        printf("\n1. Вычислить значени выбранной функции");
        printf("\n2. Табилрировать выбранную функцию");
        printf("\n3. Записать значение выбранной функции в файл dat.txt с разделителем запятая");
        printf("\n4. Выход \n");

        scanf("%d", &first_choise);


        if (first_choise == 1)
        {
            printf("Введите значение аргумента функции: ");
            double x; 
            scanf("%lf", &x);
            printf("Функция равна: %lf", f(x));
        }

        if (first_choise == 2)
        {        
            double a, b, t;

            puts("Задайте значение левого края:");
            scanf("%lf", &a);
            puts("Задайте значение правого края:");
            scanf("%lf", &b);
            puts("Задайте значение табуляции:");
            scanf("%lf", &t);

            puts_table(f, a, b, t);
        }

        if (first_choise == 3)
        {
            char file_name[100];
            
            puts("Введите название файла");
            scanf("%s", &file_name);

            puts("Test 1");

            create_file_and_math_func(file_name);
        }

        if (first_choise == 4)
            return 4;
    }

    return 0;
}

double f1(double x)
{
	return pow(sin(x / 2), 2) * exp(-M_PI / x);
}

double f2(double x)
{
	if (x > 0.5)
		return 3 * x * x;
	if (x >= -1 && x <= 0.5)
		return exp(-x);
	else
		return -pow(cos(2 * x), 2);
}

double f3(double x)
{
	double var1 = (x - 1) / (x + 1);
	double var2 = (1.0 / 3) * pow(((x - 1) / (x + 1)), 3);
	double var3 = (1.0 / 5) * pow(((x - 1) / (x + 1)), 5);
	double var4 = (1.0 / 7) * pow((x - 1) / (x + 1), 7);
	 
	return (x - 1.0) / (x + 1.0) + (1.0 / 3.0) * pow((x - 1.0) / (x + 1.0), 3) + (1.0 / 5.0) * pow((x - 1.0) / (x + 1.0), 5) + (1.0 / 7.0) * pow((x - 1) / (x + 1), 7);
}

void puts_table(TFun f, double a, double b, double h)
{
    printf("Вычисляемая функция: y = x^3 + 3*x^2 - 3\n");
    printf("Интервал: [2; 4]\n");

    printf("\n------------------------------\n");
    printf("|    x     |       f(x)      |\n");
    printf("------------------------------\n");

    for (double x = a; x <= b; x += h)
    {
        double fx = (*f)(x);

        printf("| %.6lf |    %.6lf    |\n", x, fx);
        printf("------------------------------\n");
    }
}

int create_file_and_math_func(char* file_name)
{
    FILE* file;
    puts("Test 2");
    file = fopen(&file_name, "w");
    puts("Test 3");
    double x;

    if (file == NULL)
    {
        printf("Создать файл не удалось\n\n");
        return 5;
    }

    printf("\nВведите аргумент функции:");
    scanf("%lf", &x);

    fprintf(file, "%lf", f(x));
    printf("Записанное значение: %lf", f(x));

    fclose(file);

    return 0;
}