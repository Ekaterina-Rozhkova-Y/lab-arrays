#define _CRT_SECURE_NO_WARNINGS

#include "arrays.h"

#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <limits.h>
#include <stdint.h>

double func(double x)
{
    return log10(x) - (x - 2.0) * (x - 2.0);
}

double* full_elements(double* ptr_array, int size)
{
    if (ptr_array == NULL || size <= 0)
    {
        return NULL;
    }

    double A = 1.0;
    double B = 4.0;
    double h = 0.0;

    if (size > 1)
    {
        h = (B - A) / (size - 1);
    }

    for (int i = 0; i < size; i++)
    {
        ptr_array[i] = func(A + i * h);
    }

    return ptr_array;
}

double* calc_elements(const double* ptr_array, int size)
{
    if (ptr_array == NULL || size <= 0)
    {
        return NULL;
    }

    if ((size_t)size > SIZE_MAX / sizeof(double))
    {
        return NULL;
    }

    double* new_array = malloc((size_t)size * sizeof(double));

    if (new_array == NULL)
    {
        return NULL;
    }

    double last = ptr_array[size - 1];

    for (int i = 0; i < size; i++)
    {
        new_array[i] = ptr_array[i] + last;
    }

    return new_array;
}

void put_elements(const double* ptr_array, int size)
{
    for (int i = 0; i < size; i++)
    {
        printf("array[%d] = %.4f\n", i, ptr_array[i]);
    }
}

int input_array(int* a, int n)
{
    if (a == NULL || n <= 0)
    {
        return 0;
    }

    for (int i = 0; i < n; i++)
    {
        printf("a[%d] = ", i);

        if (scanf("%d", &a[i]) != 1)
        {
            return 0;
        }
    }

    return 1;
}

void print_array(const int* a, int n)
{
    for (int i = 0; i < n; i++)
    {
        printf("%d ", a[i]);
    }

    printf("\n");
}

long long sum_array(const int* a, int n)
{
    long long sum = 0;

    for (int i = 0; i < n; i++)
    {
        sum += a[i];
    }

    return sum;
}

int find_element(const int* a, int n, int value)
{
    for (int i = 0; i < n; i++)
    {
        if (a[i] == value)
        {
            return i;
        }
    }

    return -1;
}

int find_last_negative_multiple_of_3(const int* a, int n)
{
    for (int i = n - 1; i >= 0; i--)
    {
        if (a[i] < 0 && a[i] % 3 == 0)
        {
            return i;
        }
    }

    return -1;
}

int findMinimum(const int* a, int n)
{
    int min = a[0];

    for (int i = 1; i < n; i++)
    {
        if (a[i] < min)
        {
            min = a[i];
        }
    }

    return min;
}

void subtractMinimum(int* a, int n)
{
    if (a == NULL || n <= 0)
    {
        return;
    }

    int min = findMinimum(a, n);

    for (int i = 0; i < n; i++)
    {
        a[i] = a[i] - min;
    }
}

int* copy_until_y(const int* a, int n, int y, int* result_size)
{
    if (result_size == NULL)
    {
        return NULL;
    }

    *result_size = 0;

    if (a == NULL || n <= 0)
    {
        return NULL;
    }

    int* result = NULL;
    int size = 0;
    int capacity = 0;

    for (int i = 0; i < n; i++)
    {
        if (a[i] == y)
        {
            break;
        }

        if (size == capacity)
        {
            if (capacity > INT_MAX / 2)
            {
                free(result);
                return NULL;
            }

            int new_capacity = (capacity == 0)
                ? 1 : capacity * 2;

            if ((size_t)new_capacity > SIZE_MAX / sizeof(int))
            {
                free(result);
                return NULL;
            }

            int* temp = realloc(
                result,
                (size_t)new_capacity * sizeof(int)
            );

            if (temp == NULL)
            {
                free(result);
                return NULL;
            }

            result = temp;
            capacity = new_capacity;
        }

        result[size] = a[i];
        size++;
    }

    if (size == 0)
    {
        free(result);
        return NULL;
    }


    if (size < capacity)
    {
        int* temp = realloc(
            result,
            (size_t)size * sizeof(int)
        );

        if (temp != NULL)
        {
            result = temp;
        }
    }

    *result_size = size;

    return result;
}