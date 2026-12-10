#include "processing.h"
#include <cstring>

int process(internet_protocol* array[], int size, const char* program_name)
{
    int total_seconds = 0;
    for (int i = 0; i < size; i++)
    {
        if (strcmp(array[i]->program, program_name) == 0)
        {
            int start_s = array[i]->start.hour * 3600
                + array[i]->start.minute * 60
                + array[i]->start.second;
            int finish_s = array[i]->finish.hour * 3600
                + array[i]->finish.minute * 60
                + array[i]->finish.second;
            int diff = finish_s - start_s;
            if (diff < 0)
            {
                diff += 24 * 3600;
            }
            total_seconds += diff;
        }
    }
    return total_seconds;
}