#include <iostream>
#include <iomanip>

using namespace std;

#include "internet_protocol.h"
#include "file_reader.h"
#include "constants.h"
#include "filter.h"

void output(internet_protocol* record)
{
    cout << "Program...: " << record->program << '\n';
    cout << "Start.....: "
        << setw(2) << setfill('0') << record->start.hour << ':'
        << setw(2) << setfill('0') << record->start.minute << ':'
        << setw(2) << setfill('0') << record->start.second << '\n';
    cout << "Finish....: "
        << setw(2) << setfill('0') << record->finish.hour << ':'
        << setw(2) << setfill('0') << record->finish.minute << ':'
        << setw(2) << setfill('0') << record->finish.second << '\n';
    cout << "Received..: " << record->received << " bytes\n";
    cout << "Sent......: " << record->sent << " bytes\n\n";
}

int main()
{
    cout << "l 8\n";
    cout << "v 5\n";
    cout << "d m\n";
    cout << "26pinzh\n\n";

    internet_protocol* records[MAX_FILE_ROWS_COUNT];
    int size;
    try
    {
        read("data.txt", records, size);

        cout << "Select action:\n";
        cout << "1 - Show all records\n";
        cout << "2 - Filter: Skype program\n";
        cout << "3 - Filter: After 08:00:00\n";
        cout << "Enter item: ";
        int item;
        cin >> item;
        cout << '\n';

        bool (*check_function)(internet_protocol*) = NULL;
        switch (item)
        {
        case 1:
            for (int i = 0; i < size; i++)
            {
                output(records[i]);
            }
            break;
        case 2:
            check_function = check_by_program_skype;
            cout << "***** Skype sessions *****\n\n";
            break;
        case 3:
            check_function = check_after_8am;
            cout << "***** Sessions after 08:00:00 *****\n\n";
            break;
        default:
            throw "Invalid menu item";
        }

        if (check_function != NULL)
        {
            int filtered_size = 0;
            internet_protocol** filtered = filter(records, size, check_function, filtered_size);
            for (int i = 0; i < filtered_size; i++)
            {
                output(filtered[i]);
            }
            delete[] filtered;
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