#include "sort.h"
#include <cstring>

int get_duration_seconds(internet_protocol* elem)
{
    int start_s = elem->start.hour * 3600 + elem->start.minute * 60 + elem->start.second;
    int finish_s = elem->finish.hour * 3600 + elem->finish.minute * 60 + elem->finish.second;
    int diff = finish_s - start_s;
    if (diff < 0)
    {
        diff += 24 * 3600;
    }
    return diff;
}

int cmp_by_duration_desc(internet_protocol* a, internet_protocol* b)
{
    return get_duration_seconds(b) - get_duration_seconds(a);
}

int cmp_by_program_and_bytes(internet_protocol* a, internet_protocol* b)
{
    int name_cmp = strcmp(a->program, b->program);
    if (name_cmp != 0)
    {
        return name_cmp;
    }
    long long total_a = a->received + a->sent;
    long long total_b = b->received + b->sent;
    if (total_a > total_b) return -1;
    if (total_a < total_b) return 1;
    return 0;
}

void sort_insertion(
    internet_protocol* array[],
    int size,
    int (*cmp)(internet_protocol*, internet_protocol*)
)
{
    for (int i = 1; i < size; i++)
    {
        internet_protocol* key = array[i];
        int j = i - 1;
        while (j >= 0 && cmp(array[j], key) > 0)
        {
            array[j + 1] = array[j];
            j--;
        }
        array[j + 1] = key;
    }
}

void quick_sort_rec(
    internet_protocol* array[],
    int left,
    int right,
    int (*cmp)(internet_protocol*, internet_protocol*)
)
{
    if (left >= right) return;
    int i = left;
    int j = right;
    internet_protocol* pivot = array[(left + right) / 2];

    while (i <= j)
    {
        while (cmp(array[i], pivot) < 0) i++;
        while (cmp(array[j], pivot) > 0) j--;
        if (i <= j)
        {
            internet_protocol* tmp = array[i];
            array[i] = array[j];
            array[j] = tmp;
            i++;
            j--;
        }
    }

    if (left < j) quick_sort_rec(array, left, j, cmp);
    if (i < right) quick_sort_rec(array, i, right, cmp);
}

void sort_quick(
    internet_protocol* array[],
    int size,
    int (*cmp)(internet_protocol*, internet_protocol*)
)
{
    if (size > 1)
    {
        quick_sort_rec(array, 0, size - 1, cmp);
    }
}