#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

#include "service.h"


static int print_record(const Record* record) {
    if (record == NULL) return 1;

    printf("| %-5d | %-20s | %5d |\n", 
           record->id, 
           record->name, 
           record->value);
        
    return 0;
}

Record* service_generate_data(const size_t number) {
    Record* records = malloc(number * sizeof(Record));
    if (records == NULL) return NULL;

    for (size_t id = 0; id < number; id++) {
        records[id].id = id + 1;
        snprintf(records[id].name, sizeof(records[id].name), "sensor_%zu", id + 1);
        records[id].value = rand() % 251 + 50;
    }

    return records;
}

int service_sort_by_name(Record* records, const size_t records_size) {
    if (records == NULL) return 1;
    if (records_size < 2) return 0;

    Record temp;

    for (size_t i = 0; i < records_size - 1; i++) {
        for (size_t j = 0; j < records_size - i - 1; j++) {
            if (strcmp(records[j].name, records[j + 1].name) > 0) {         // s[j] > [j + 1]
                temp = records[j];
                records[j] = records[j + 1];
                records[j + 1] = temp;
            }
        }
    }
    return 0;
}

int service_sort_by_value(Record* records, const size_t records_size) {
    if (records == NULL) return 1;
    if (records_size < 2) return 0;

    Record temp;

    for (size_t i = 0; i < records_size - 1; i++) {
        for (size_t j = 0; j < records_size - i - 1; j++) {
            if (records[j].value > records[j + 1].value) {
                temp = records[j];
                records[j] = records[j + 1];
                records[j + 1] = temp;
            }
        }
    }
    return 0;
}

int service_linear_search_by_name(char* searching_name, const Record *records, const size_t records_size) {
    if (records == NULL || searching_name == NULL) return -1;

    size_t i;
    for (i = 0; i < records_size; i++) {
        if (strcmp(records[i].name, searching_name) == 0) {
            print_record(&records[i]);
            return i + 1;
        }
    }
    printf("Such name `%s` doesn't exist\n", searching_name);
    return i;
}

int service_binary_search_by_name(char* searching_name, const Record* records, const size_t records_size) {
    if (records == NULL || searching_name == NULL) return -1;

    unsigned short kol = 0;
    int l = 0, r = records_size - 1, mid, cmp;

    while (l <= r) {
        mid = (int)(l + r) / 2;
        kol++;

        cmp = strcmp(records[mid].name, searching_name);

        if (cmp == 0) {
            print_record(&records[mid]);
            return kol;
        }

        if (cmp > 0) {
            r = mid - 1;
        } else {
            l = mid + 1;
        }
    }

    printf("Such name `%s` doesn't exist\n", searching_name);
    return kol;
}

int service_linear_search_by_value(const int searching_value, const Record* records, const size_t records_size) {
    if (records == NULL) return -1;

    bool is_found = false;

    size_t i;
    for (i = 0; i < records_size; i++) 
        if (records[i].value == searching_value) {
            print_record(&records[i]);
            is_found = true;
        }
        
    if (!is_found) {
        printf("Records with value: `%d` wasn't found\n", searching_value);
    }
    return i;
}

int service_binary_search_by_value(const int searching_value, const Record* records, const size_t records_size) {
    if (records == NULL) return -1;

    unsigned short kol = 0;
    int l = 0, r = records_size - 1, mid, cmp, found_idx = -1;

    while (l <= r) {
        mid = (int)(l + r) / 2;
        kol++;

        if (records[mid].value == searching_value) {
            found_idx = mid;
            break;
        }

        if (records[mid].value > searching_value) {
            r = mid - 1;
        } else {
            l = mid + 1;
        }
    }

    if (found_idx == -1) {
        printf("Records with value: `%d` wasn't found\n", searching_value);
        return kol;
    } 

    int first = found_idx, last = found_idx;
    while (first > 0 && records[first - 1].value == searching_value) {kol++; first--;}
    while (last < records_size - 1 && records[last + 1].value == searching_value) {kol++; last++;}

    for (size_t i = first; i <= last; i++) print_record(&records[i]);
    return kol;
}

int service_write_record_in_file(const Record *records, size_t records_size) {
    if (records == NULL) return 1;

    FILE *file = fopen("records.txt", "w");
    if (file == NULL) return 1;

    for (size_t i = 0; i < records_size; i++) fprintf(file, "%-5d %-20s %5d\n", records[i].id, records[i].name, records[i].value);

    fclose(file);
    return 0;
}

int service_free_records(Record* records) {
    free(records);
    return 0;
}