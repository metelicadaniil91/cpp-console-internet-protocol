#include <iostream>
#include <iomanip>

using namespace std;

#include "internet_protocol.h"
#include "file_reader.h"
#include "constants.h"

int main()
{
    cout << "Laboratory work #8. GIT\n";
    cout << "Variant #5. Internet Usage Protocol\n";
    cout << "Author: Daniil Metelitsa\n";
    cout << "Group: 26pinzh\n\n";
    internet_protocol* records[MAX_FILE_ROWS_COUNT];
    int size;
    try
    {
        read("data.txt", records, size);
        cout << "***** Internet Usage Protocol *****\n\n";
        for (int i = 0; i < size; i++)
        {
            cout << "Program...: " << records[i]->program << '\n';
            cout << "Start.....: "
                << setw(2) << setfill('0') << records[i]->start.hour << ':'
                << setw(2) << setfill('0') << records[i]->start.minute << ':'
                << setw(2) << setfill('0') << records[i]->start.second << '\n';
            cout << "Finish....: "
                << setw(2) << setfill('0') << records[i]->finish.hour << ':'
                << setw(2) << setfill('0') << records[i]->finish.minute << ':'
                << setw(2) << setfill('0') << records[i]->finish.second << '\n';
            cout << "Received..: " << records[i]->received << " bytes\n";
            cout << "Sent......: " << records[i]->sent << " bytes\n\n";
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