#include "file_reader.h"
#include "constants.h"

#include <fstream>
#include <cstring>
#include <cstdlib>

time_hms convert(char* str)
{
    time_hms result;
    char* context = NULL;
    char* str_number = strtok_s(str, ":", &context);
    result.hour = atoi(str_number);
    str_number = strtok_s(NULL, ":", &context);
    result.minute = atoi(str_number);
    str_number = strtok_s(NULL, ":", &context);
    result.second = atoi(str_number);
    return result;
}

void read(const char* file_name, internet_protocol* array[], int& size)
{
    std::ifstream file(file_name);
    if (file.is_open())
    {
        size = 0;
        char tmp_buffer[MAX_STRING_SIZE];
        while (file >> tmp_buffer)
        {
            if (size >= MAX_FILE_ROWS_COUNT) break;
            internet_protocol* item = new internet_protocol;
            item->start = convert(tmp_buffer);
            file >> tmp_buffer;
            item->finish = convert(tmp_buffer);
            file >> item->received;
            file >> item->sent;
            file.read(tmp_buffer, 1);
            file.getline(item->program, MAX_STRING_SIZE);
            array[size++] = item;
        }
        file.close();
    }
    else
    {
        throw "Ошибка открытия файла";
    }
}