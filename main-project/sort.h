#ifndef SORT_H
#define SORT_H

#include "internet_protocol.h"

int cmp_by_duration_desc(internet_protocol* a, internet_protocol* b);
int cmp_by_program_and_bytes(internet_protocol* a, internet_protocol* b);

void sort_insertion(
    internet_protocol* array[],
    int size,
    int (*cmp)(internet_protocol*, internet_protocol*)
);

void sort_quick(
    internet_protocol* array[],
    int size,
    int (*cmp)(internet_protocol*, internet_protocol*)
);

#endif