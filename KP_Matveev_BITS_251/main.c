#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <locale.h>
#define MAX_ITERATIONS 100
#define EPSILON 1e-10
#define SERIES_TERMS 7  // берём ряд только до n = 7


double f(double x);
double f_derivative(double x);
int check_domain(double x);
void calculate_at_point();
void calculate_table();
void calculate_integral();
void find_root();
void calculate_derivative();
void print_menu();

int main() {
    setlocale(LC_ALL, "Russian");
    setlocale(LC_NUMERIC, "C");
    int choice;
    printf("=================================================================\n");
    printf("|  Курсовая работа: Конструирование программы анализа функции   |\n");
    printf("=================================================================\n");

    while (1) {
        print_menu();
        if (scanf("%d", &choice) != 1) {
            printf("\nОшибка ввода! Введите число от 0 до 5.\n");
            while (getchar() != '\n');
            continue;
        }
        switch (choice) {
        case 1:
            calculate_at_point();
            break;
        case 2:
            calculate_table();
            break;
        case 3:
            calculate_integral();
            break;
        case 4:
            find_root();
            break;
        case 5:
            calculate_derivative();
            break;
        case 0:
            printf("\nРабота завершена. До свидания!\n");
            return 0;
        default:
            printf("\nНеверный выбор! Попробуйте снова.\n");
        }
        printf("\nНажмите Enter для продолжения...");
        while (getchar() != '\n');
        getchar();
    }
    return 0;
}

/**
* Вычисление значения функции f(x) в зависимости от области определения
* @param x - аргумент функции (вещественное число)
* @return значение функции f(x):
*         sin(x)+cos(x) при x<0,
*         (x²-1)/(x-1) при 0<=x<2 (устранимый разрыв в x=1),
*         сумма ряда Σ(n=0..7) x^(2n)/(2n+1)! при x>=2
*/
double f(double x) {
    double Y;
    if (x < 0) {
        // Первый кусок: тригонометрическая функция
        return sin(x) + cos(x);
    }
    else if (x >= 0 && x < 2) {
        // Второй кусок: рациональная функция, упрощается до x+1 при x≠1
        if (fabs(x - 1.0) < EPSILON) {
            return 2.0; // значение по пределу (устранимый разрыв)
        }
        return (x * x - 1.0) / (x - 1.0);
    }
    else { // x >= 2
        // Третий кусок: сумма ряда (частичная сумма ряда для sinh(x)/x)
        double sum = 0.0;
        for (int n = 0; n <= SERIES_TERMS; n++) {
            double numerator = pow(x, 2.0 * n);
            // вычисление факториала (2n+1)!
            double denominator = 1.0;
            for (int k = 1; k <= 2 * n + 1; k++) {
                denominator *= k;
            }
            sum += numerator / denominator;
        }
        Y = sum;
        return Y;
    }
}

/**
* Вычисление производной функции f(x)
* @param x - аргумент функции (вещественное число)
* @return значение производной f'(x):
*         cos(x)-sin(x) при x<0,
*         1 при 0<=x<2 (кроме x=1, где предел равен 1),
*         производная суммы ряда при x>=2
*/
double f_derivative(double x) {
    if (x < 0) {
        // Производная от sin(x)+cos(x)
        return cos(x) - sin(x);
    }
    else if (x >= 0 && x < 2) {
        // На этом кусочке функция равна x+1, производная = 1
        if (fabs(x - 1.0) < EPSILON) {
            return 1.0;
        }
        // Альтернативная формула через производную дроби
        return (2 * x * (x - 1) - (x * x - 1)) / ((x - 1) * (x - 1));
    }
    else { // x >= 2
        // Производная от суммы ряда (член с n=0 — константа, производная 0)
        double sum = 0.0;
        for (int n = 1; n <= SERIES_TERMS; n++) {
            double numerator = 2.0 * n * pow(x, 2.0 * n - 1.0);
            double denominator = 1.0;
            for (int k = 1; k <= 2 * n + 1; k++) {
                denominator *= k;
            }
            sum += numerator / denominator;
        }
        return sum;
    }
}

/**
* Проверка принадлежности точки области определения функции
* @param x - проверяемая точка
* @return 1 если функция определена в точке x, 0 если не определена (x=1)
*/
int check_domain(double x) {
    if (fabs(x - 1.0) < EPSILON) {
        return 0;  // точка x=1 — функция не определена
    }
    return 1;      // функция определена
}

/**
* Вычисление и вывод значения функции в заданной пользователем точке
* @note Ввод значения x выполняется с клавиатуры
* @note Выполняется проверка области определения
*/
void calculate_at_point() {
    double x;
    printf("\n=== Вычисление f(x) в точке ===\n");
    printf("Введите значение x: ");
    if (scanf("%lf", &x) != 1) {
        printf("Ошибка ввода!\n");
        while (getchar() != '\n');
        return;
    }

    if (!check_domain(x)) {
        printf("Функция не определена в точке x = %.10f\n", x);
        return;
    }
    printf("f(%.10f) = %.10f\n", x, f(x));
}

/**
* Построение и вывод таблицы значений функции на заданном интервале
* @note Ввод начала, конца интервала и шага выполняется с клавиатуры
* @note Шаг должен быть положительным, начало меньше конца
* @note Точка x=1 отмечается как "не определена"
*/
void calculate_table() {
    double x_start, x_end, step;
    printf("\n=== Таблица значений функции ===\n");
    printf("Введите начало интервала: ");
    if (scanf("%lf", &x_start) != 1) {
        printf("Ошибка ввода!\n");
        while (getchar() != '\n');
        return;
    }
    printf("Введите конец интервала: ");
    if (scanf("%lf", &x_end) != 1) {
        printf("Ошибка ввода!\n");
        while (getchar() != '\n');
        return;
    }
    printf("Введите шаг: ");
    if (scanf("%lf", &step) != 1) {
        printf("Ошибка ввода!\n");
        while (getchar() != '\n');
        return;
    }
    if (step <= 0) {
        printf("Шаг должен быть положительным!\n");
        return;
    }
    if (x_start >= x_end) {
        printf("Начало должно быть меньше конца интервала!\n");
        return;
    }

    printf("\n%15s | %15s\n", "x", "f(x)");
    printf("----------------+-----------------\n");

    for (double x = x_start; x <= x_end; x += step) {
        if (check_domain(x)) {
            printf("%15.6f | %15.10f\n", x, f(x));
        }
        else {
            printf("%15.6f | %15s\n", x, "не определена");
        }
    }
}

/**
* Вычисление определенного интеграла методом трапеций
* @note Ввод пределов интегрирования и числа разбиений с клавиатуры
* @note Выводится предупреждение при наличии точки разрыва x=1 в интервале
* @note Точка x=1 исключается из суммирования
*/
void calculate_integral() {
    double a, b;
    int n;
    printf("\n=== Определенный интеграл методом трапеций ===\n");
    printf("Введите нижний предел интегрирования: ");
    if (scanf("%lf", &a) != 1) {
        printf("Ошибка ввода!\n");
        while (getchar() != '\n');
        return;
    }
    printf("Введите верхний предел интегрирования: ");
    if (scanf("%lf", &b) != 1) {
        printf("Ошибка ввода!\n");
        while (getchar() != '\n');
        return;
    }
    printf("Введите число разбиений (рекомендуется 1000-10000): ");
    if (scanf("%d", &n) != 1 || n <= 0) {
        printf("Ошибка ввода! Число разбиений должно быть положительным.\n");
        while (getchar() != '\n');
        return;
    }

    if (a >= b) {
        printf("Нижний предел должен быть меньше верхнего!\n");
        return;
    }
    // Предупреждение о точке разрыва внутри интервала
    if (a <= 1.0 && b >= 1.0) {
        printf("Внимание: точка x = 1 находится в интервале интегрирования!\n");
        printf("Функция не определена в этой точке. Интеграл может быть некорректным.\n");
    }
    double h = (b - a) / n;          // шаг интегрирования
    double sum = 0.5 * (f(a) + f(b)); // полусумма на концах
    // Суммирование значений во внутренних точках
    for (int i = 1; i < n; i++) {
        double x = a + i * h;
        if (check_domain(x)) {       // пропускаем точку x=1
            sum += f(x);
        }
    }

    double integral = h * sum;
    printf("\nИнтеграл от %.6f до %.6f = %.10f\n", a, b, integral);
    printf("Число разбиений: %d\n", n);
}

/**
* Нахождение корня уравнения f(x) = Y методом линейного перебора
* @note Ввод значения Y, интервала [start, finish] и точности с клавиатуры
* @note Используется последовательный перебор с шагом, равным точности
* @note При успехе выводится найденное значение x
*/
void find_root() {
    double Y, start, finish, prec;
    double found_x = 0;
    int found = 0;
    printf("Введите значение Y: ");
    scanf("%lf", &Y);
    printf("Введите интервал [start, finish]:\n ");
    printf("a = ");
    scanf("%lf", &start);
    printf("b = ");
    scanf("%lf", &finish);
    printf("Точность совпадения:\n ");
    scanf("%lf", &prec);
    if (prec <= 0) {
        printf("Ошибка: точность должна быть положительным числом!\n");
        return;
    }
    if (start >= finish) {
        printf("Ошибка: начало интервала должно быть меньше конца!\n");
        return;
    }
    // Линейный перебор с шагом prec
    for (double x = start; x <= finish; x += prec) {
        if (fabs(f(x) - Y) < prec) {
            found_x = x;
            found = 1;
            break;
        }
    }

    if (found) {
        printf("При Y=%.4f найден x=%.6f, f(x)=%.4f\n", Y, found_x, f(found_x));
    }
    else {
        printf("Не удалось найти x на интервале [%.2f, %.2f]\n", start, finish);
    }
}

/**
* Вычисление и вывод значения производной в заданной точке
* @note Ввод значения x выполняется с клавиатуры
* @note Выполняется проверка области определения
*/
void calculate_derivative() {
    double x;
    printf("\n=== Вычисление производной f'(x) в точке ===\n");
    printf("Введите значение x: ");
    if (scanf("%lf", &x) != 1) {
        printf("Ошибка ввода!\n");
        while (getchar() != '\n');
        return;
    }
    if (!check_domain(x)) {
        printf("Функция не определена в точке x = %.10f\n", x);
        return;
    }

    printf("f'(%.10f) = %.10f\n", x, f_derivative(x));
}

/**
* Вывод главного меню программы на экран
* @note Отображает описание функции и доступные операции
*/
void print_menu() {
    printf("\n========================================\n");
    printf("        МАТЕМАТИЧЕСКИЙ КАЛЬКУЛЯТОР\n");
    printf("========================================\n");
    printf("Функция:\n");
    printf("         | sin(x) + cos(x),             x < 0\n");
    printf("  f(x) = | (x²-1)/(x-1),                0 <= x < 2\n");
    printf("         | Σ(n=0 to 7) x^(2n)/(2n+1)!,  x => 2\n");
    printf("========================================\n");
    printf("1. Вычислить f(x) в точке\n");
    printf("2. Построить таблицу значений\n");
    printf("3. Вычислить определенный интеграл\n");
    printf("4. Найти корень уравнения f(x) = Y\n");
    printf("5. Вычислить производную f'(x)\n");
    printf("0. Выход\n");
    printf("========================================\n");
    printf("Выберите операцию: ");
}
