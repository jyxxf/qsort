#ifdef _WIN32
#define _CRT_RAND_S
#endif
#include <stdio.h>
#include <time.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>

#define small_to_big 0
#define big_to_small 1

void swap(int *a, int *b)
{
    int c = *a;
    *a = *b;
    *b = c;
}

#if 0
static void _qsort(int data[], size_t length)
{
    size_t tail = length;
    uint32_t divide_index = length / 2;
    const int base_value = data[divide_index];
    for (uint32_t i = 0; i < tail;)
    {
        if (data[i] > base_value && i < divide_index)
        {
            swap(&data[i], &data[tail - 1]);
            tail--;
            if (tail == divide_index) // divied_index被换了就要更新一下
                divide_index = i;
        }
        else if (data[i] < base_value && i > divide_index)
        {
            swap(&data[i], &data[divide_index]);
            swap(&i, &divide_index);
            i++;
        }
        else
            i++;
    }

    if (divide_index >= 2)
        _qsort(data, divide_index);
    if (divide_index < length - 2)
        _qsort(data + divide_index + 1, length - divide_index - 1);
}
#else

static void _qsort(int data[], size_t length)
{
    size_t tail = length - 1;
    size_t head = 0;
    const int base_value = data[length / 2];
    for (uint32_t i = 0; i <= tail;)
    {
        if (data[i] < base_value)
        {
            if (i != head)
                swap(&data[i], &data[head]);
            i++;
            head++;
        }
        else if (data[i] > base_value)
        {
            swap(&data[i], &data[tail]);
            tail--;
        }
        else
            i++;
    }

    if (head >= 2)
        _qsort(data, head);
    if (tail < length - 2)
        _qsort(data + tail + 1, length - tail - 1);
}
#endif

#if 0
static void _qsort_no_recursive(int data[], const size_t total_length)
{
    size_t sort_stack[1024];
    size_t *right_index = &sort_stack[1023];
    size_t left_index = 0;
    *right_index = total_length;
    while (1)
    {
        size_t divide_index = _qsort(data + left_index, *right_index - left_index);
        *--right_index = divide_index + left_index;
        if (right_index == sort_stack)
        {
            printf("stack overflow\n");
            return;
        }
        if (divide_index > 1) // 排左边
        {
        }
        else // 排右边
        {
            while (1)
            {
                if (*right_index == total_length)
                    return;
                else
                {
                    if (*(right_index + 1) - *right_index > 2)
                    {
                        left_index = *right_index + 1;
                        right_index++;
                        break;
                    }
                    else
                    {
                        right_index++;
                        left_index = *right_index + 1;
                    }
                }
            }
        }
    }
}
#endif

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
        printf("%d\t", data[i]);
    putchar('\n');
}

int main(void)
{
    int *test_array;
    int *backup;
#ifdef unix
    srand(time(NULL));
#endif
#ifdef _WIN32
    clock_t running_time = clock();
#endif
    for (size_t i = 1; i < 1024; i++)
    {
        uint32_t length = i;
        test_array = malloc(sizeof(int) * length);
        backup = malloc(sizeof(int) * length);
        if (!test_array || !backup)
        {
            printf("fatal error\n");
            return 0;
        }
        for (size_t j = 0; j < length; j++)
        {
#ifdef unix
            test_array[j] = rand();
#elif defined _WIN32
            rand_s((uint32_t *)&test_array[j]);
#endif
            test_array[j] %= 1024;
        }
        memcpy(backup, test_array, sizeof(int) * length);
        my_qsort(test_array, length);

        if (check(test_array, length))
        {
            printf("error case: \n");
            print_array(backup, length);
            for (size_t j = 2; j <= length; j++)
            {
                memcpy(test_array, backup, sizeof(int) * j);
                my_qsort(test_array, j);
                if (check(test_array, j))
                {
                    printf("shortest case: \n");
                    print_array(backup, j);
                    print_array(test_array, j);
                    return 0;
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
#ifdef _WIN32
    printf("%d\n", clock() - running_time);
#endif
#if 0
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
#endif
    return 0;
}
