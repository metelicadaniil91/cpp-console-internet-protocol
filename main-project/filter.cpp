#include "filter.h"
#include <cstring>

internet_protocol** filter(
    internet_protocol* array[],
    int size,
    bool (*check)(internet_protocol* element),
    int& result_size
)
{
    internet_protocol** result = new internet_protocol * [size];
    result_size = 0;
    for (int i = 0; i < size; i++)
    {
        if (check(array[i]))
        {
            result[result_size++] = array[i];
        }
    }
    return result;
}

bool check_by_program_skype(internet_protocol* element)
{
    return strstr(element->program, "Skype") != NULL;
}

bool check_after_8am(internet_protocol* element)
{
    int start_seconds = element->start.hour * 3600
        + element->start.minute * 60
        + element->start.second;
    return start_seconds > 8 * 3600;
}