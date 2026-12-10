#include <iostream>
#include <iomanip>

using namespace std;

#include "internet_protocol.h"
#include "file_reader.h"
#include "constants.h"

int main()
{
    cout << "l8\n";
    cout << "v5\n";
    cout << "d m\n\n";
    internet_protocol* records[MAX_FILE_ROWS_COUNT];
    int size;
    try
    {
        read("data.txt", records, size);
        cout << "***** Протокол работы в Интернет *****\n\n";
        for (int i = 0; i < size; i++)
        {
            cout << "Программа......: " << records[i]->program << '\n';
            cout << "Начало сеанса..: "
                << setw(2) << setfill('0') << records[i]->start.hour << ':'
                << setw(2) << setfill('0') << records[i]->start.minute << ':'
                << setw(2) << setfill('0') << records[i]->start.second << '\n';
            cout << "Конец сеанса...: "
                << setw(2) << setfill('0') << records[i]->finish.hour << ':'
                << setw(2) << setfill('0') << records[i]->finish.minute << ':'
                << setw(2) << setfill('0') << records[i]->finish.second << '\n';
            cout << "Получено.......: " << records[i]->received << " байт\n";
            cout << "Отправлено.....: " << records[i]->sent << " байт\n";
            cout << '\n';
        }
        for (int i = 0; i < size; i++)
        {
            delete records[i];
        }
    }
    catch (const char* error)
    {
        cout << error << '\n';
    }
    return 0;
}