#define _CRT_RAND_S
#include <stdio.h>
#include <time.h>
#include <stdlib.h>
#include <string.h>

#define small_to_big 0
#define big_to_small 1

void swap(int *a, int *b)
{
    int c = *a;
    *a = *b;
    *b = c;
}

static void _qsort(int data[], size_t length)
{
    const size_t length_save = length;
    size_t divide_index = length / 2;
    const int base_value = data[divide_index];
    for (size_t i = 0; i < length;)
    {
        if (data[i] > base_value && i < divide_index)
        {
            swap(&data[i], &data[length - 1]);
            length--;
            if (length == divide_index) // divied_index被换了就要更新一下
                divide_index = i;
        }
        else if (data[i] < base_value && i > divide_index)
        {
            swap(&data[i], &data[divide_index]);
            size_t old_divide_index = divide_index;
            divide_index = i;
            i = old_divide_index + 1;
        }
        else
            i++;
    }

    if (divide_index >= 2)
        _qsort(data, divide_index);
    if (divide_index < length_save - 2)
        _qsort(data + divide_index + 1, length_save - divide_index - 1);
}

void my_qsort(int data[], size_t length)
{
    if (length <= 1)
        return;
    _qsort(data, length);
}

static int check(int data[], size_t length)
{
    if (!length)
        return 0;
    for (size_t i = 0; i < length - 1; i++)
    {
        if (data[i] > data[i + 1])
            return 1;
    }
    return 0;
}

static void print_array(int data[], size_t length)
{
    for (size_t i = 0; i < length; i++)
        printf("%d ", data[i]);
    putchar('\n');
}

int main(void)
{
    int *test_array;
    int *backup;
    for (size_t i = 1; i < 1024; i++)
    {
        unsigned int length = i;
        test_array = malloc(sizeof(int) * length);
        backup = malloc(sizeof(int) * length);
        if (!test_array || !backup)
        {
            printf("fatal error\n");
            return 1;
        }
        for (size_t j = 0; j < length; j++)
        {
            rand_s((unsigned int *)&test_array[j]);
            test_array[j] %= 1024;
        }
        memcpy(backup, test_array, sizeof(int) * length);
        my_qsort(test_array, length);

        if (check(test_array, length))
        {
            for (size_t j = 2; j <= length; j++)
            {
                memcpy(test_array, backup, sizeof(int) * j);
                my_qsort(test_array, j);
                if (check(test_array, j))
                {
                    printf("error case: ");
                    print_array(backup, j);
                    print_array(test_array, j);
                    return 1;
                }
            }
            return 1;
        }
        else
        {
            free(test_array);
            free(backup);
        }
    }
    // test limit
    test_array = malloc(1024 * 1024 * sizeof(int));

    for (size_t i = 0; i < 1024 * 1024; i++) // 从小到大
        test_array[i] = i;
    my_qsort(test_array, 1024 * 1024);
    if (!check(test_array, 1024 * 1024))
        printf("OK\n");

    for (size_t i = 0; i < 1024 * 1024; i++) // 从大到小
        test_array[i] = 1024 * 1024 - i;
    my_qsort(test_array, 1024 * 1024);
    if (!check(test_array, 1024 * 1024))
        printf("OK\n");

    for (size_t i = 0; i < 1024 * 1024 / 2; i++) // 大小大小
        test_array[i] = 1024 * 1024 - i;
    for (size_t i = 0; i < 1024 * 1024 / 2; i++)
        test_array[i + 1024 * 1024 / 2] = 1024 * 1024 - i;
    my_qsort(test_array, 1024 * 1024);
    if (!check(test_array, 1024 * 1024))
        printf("OK\n");

    for (size_t i = 0; i < 1024 * 1024 / 2; i++) // 小大小大
        test_array[i] = i;
    for (size_t i = 0; i < 1024 * 1024 / 2; i++)
        test_array[i + 1024 * 1024 / 2] = i;
    my_qsort(test_array, 1024 * 1024);
    if (!check(test_array, 1024 * 1024))
        printf("OK\n");

    for (size_t i = 0; i < 1024 * 1024 / 2; i++) // 大小小大
        test_array[i] = 1024 * 1024 - i;
    for (size_t i = 0; i < 1024 * 1024 / 2; i++)
        test_array[i + 1024 * 1024 / 2] = i;
    my_qsort(test_array, 1024 * 1024);
    if (!check(test_array, 1024 * 1024))
        printf("OK\n");

    for (size_t i = 0; i < 1024 * 1024 / 2; i++) // 小大大小
        test_array[i] = i;
    for (size_t i = 0; i < 1024 * 1024 / 2; i++)
        test_array[i + 1024 * 1024 / 2] = 1024 * 1024 - i;
    my_qsort(test_array, 1024 * 1024);
    if (!check(test_array, 1024 * 1024))
        printf("OK\n");
    return 0;
}
