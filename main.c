#define _CRT_SECURE_NO_WARNINGS

#include <stdio.h>
#include <stdlib.h>
#include <locale.h>
#include <stdint.h>

#include "arrays.h"

int main(void)
{
    setlocale(LC_ALL, "");

    int size;
    int n;
    int value;
    int y;
    int result_size = 0;
    int index;

    double* ptr_array = NULL;
    double* new_array = NULL;

    int* a = NULL;
    int* result = NULL;





    printf("Введите размер вещественного массива: ");

    if (scanf("%d", &size) != 1 || size <= 0)
    {
        puts("Ошибка ввода размера.");
        return 1;
    }

    if ((size_t)size > SIZE_MAX / sizeof(double))
    {
        puts("Слишком большой размер массива.");
        return 1;
    }

    ptr_array = malloc((size_t)size * sizeof(double));

    if (ptr_array == NULL)
    {
        puts("Ошибка выделения памяти.");
        return 1;
    }

    full_elements(ptr_array, size);

    printf("\nМассив значений функции:\n");
    put_elements(ptr_array, size);

    double sum = 0.0;

    for (int i = 0; i < size; i++)
    {
        sum += ptr_array[i];
    }

    printf("Сумма элементов: %.4f\n", sum);





    new_array = calc_elements(ptr_array, size);

    if (new_array == NULL)
    {
        puts("Ошибка создания нового массива.");
        free(ptr_array);
        return 1;
    }

    printf("Массив после преобразования:\n");
    put_elements(new_array, size);

    printf("\nВведите размер целочисленного массива: ");

    if (scanf("%d", &n) != 1 || n <= 0)
    {
        puts("Ошибка ввода размера.");
        free(ptr_array);
        free(new_array);
        return 1;
    }

    if ((size_t)n > SIZE_MAX / sizeof(int))
    {
        puts("Слишком большой размер массива.");
        free(ptr_array);
        free(new_array);
        return 1;
    }

    a = malloc((size_t)n * sizeof(int));

    if (a == NULL)
    {
        puts("Ошибка выделения памяти.");
        free(ptr_array);
        free(new_array);
        return 1;
    }

    printf("Введите целые числа:\n");

    if (!input_array(a, n))
    {
        puts("Ошибка ввода элементов.");
        free(a);
        free(ptr_array);
        free(new_array);
        return 1;
    }

    printf("\nИсходный массив:\n");
    print_array(a, n);

    printf("Сумма элементов: %lld\n", sum_array(a, n));

    printf("Введите искомое значение a: ");

    if (scanf("%d", &value) != 1)
    {
        puts("Ошибка ввода.");
        free(a);
        free(ptr_array);
        free(new_array);
        return 1;
    }

    index = find_element(a, n, value);

    if (index != -1)
    {
        printf("Первое вхождение найдено по индексу %d\n",
            index);
    }
    else
    {
        puts("Значение не найдено.");
    }



    index = find_last_negative_multiple_of_3(a, n);

    if (index != -1)
    {
        printf("Последний отрицательный элемент, кратный 3:\n");
        printf("Индекс: %d, значение: %d\n", index, a[index]);
    }
    else
    {
        puts("Таких элементов нет.");
    }




    printf("Введите значение Y: ");

    if (scanf("%d", &y) != 1)
    {
        puts("Ошибка ввода Y.");
        free(a);
        free(ptr_array);
        free(new_array);
        return 1;
    }

    result = copy_until_y(a, n, y, &result_size);

    if (result != NULL)
    {
        printf("Массив до первого Y:\n");
        print_array(result, result_size);
        printf("Размер результата: %d\n", result_size);
    }
    else if (a[0] == y)
    {
        puts("Подходящих элементов нет.");
        printf("Размер результата: %d\n", result_size);
    }
    else
    {
        puts("Ошибка выделения памяти.");
        free(a);
        free(ptr_array);
        free(new_array);
        return 1;
    }



    printf("\n=== Вычитание минимума ===\n");

    printf("Массив до преобразования:\n");
    print_array(a, n);

    subtractMinimum(a, n);

    printf("Массив после преобразования:\n");
    print_array(a, n);



    free(result);
    free(a);
    free(ptr_array);
    free(new_array);

    return 0;
}