#include <iostream>
#include <iomanip>
#include "processing.h"
using namespace std;

#include "internet_protocol.h"
#include "file_reader.h"
#include "constants.h"
#include "filter.h"
#include "sort.h"

typedef int (*CompareFunc)(internet_protocol*, internet_protocol*);
typedef void (*SortFunc)(internet_protocol* [], int, CompareFunc);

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
        cout << "4 - Sort records\n";
        cout << "5 - Total time by program\n";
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
        case 4:
        {
            SortFunc sort_methods[] = { sort_insertion, sort_quick };
            CompareFunc compare_criteria[] = { cmp_by_duration_desc, cmp_by_program_and_bytes };

            cout << "Select sort method:\n";
            cout << "1 - Insertion sort\n";
            cout << "2 - Quick sort\n";
            cout << "Enter method: ";
            int method;
            cin >> method;
            if (method < 1 || method > 2) throw "Invalid sort method";

            cout << "\nSelect sort criteria:\n";
            cout << "1 - By session duration (descending)\n";
            cout << "2 - By program name (ascending), then total bytes (descending)\n";
            cout << "Enter criteria: ";
            int criteria;
            cin >> criteria;
            if (criteria < 1 || criteria > 2) throw "Invalid sort criteria";

            SortFunc selected_sort = sort_methods[method - 1];
            CompareFunc selected_cmp = compare_criteria[criteria - 1];
            selected_sort(records, size, selected_cmp);

            cout << "\n***** Sorted records *****\n\n";
            for (int i = 0; i < size; i++)
            {
                output(records[i]);
            }
            break;
        }
        case 5:
        {
            char target_program[MAX_STRING_SIZE];
            cout << "Enter full program path: ";
            cin.ignore();
            cin.getline(target_program, MAX_STRING_SIZE);
            int total = process(records, size, target_program);
            int h = total / 3600;
            int m = (total % 3600) / 60;
            int s = total % 60;
            cout << "\nTotal internet time: "
                << setw(2) << setfill('0') << h << ':'
                << setw(2) << setfill('0') << m << ':'
                << setw(2) << setfill('0') << s
                << " (" << total << " sec)\n";
            break;
        }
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