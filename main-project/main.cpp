#include <iostream>

using namespace std;

#include "internet_protocol.h"
#include "file_reader.h"
#include "constants.h"

int main()
{
    cout << "l 8\n";
    cout << "v 5\n";
    cout << "d m\n\n";
    internet_protocol* records[MAX_FILE_ROWS_COUNT];
    int size;
    try
    {
        read("data.txt", records, size);
        for (int i = 0; i < size; i++)
        {
            cout << records[i]->start.hour << ':'
                << records[i]->start.minute << ':'
                << records[i]->start.second << '\n';
            cout << records[i]->finish.hour << ':'
                << records[i]->finish.minute << ':'
                << records[i]->finish.second << '\n';
            cout << records[i]->received << '\n';
            cout << records[i]->sent << '\n';
            cout << records[i]->program << "\n\n";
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