#ifndef SERVICE_H
#define SERVICE_H

#include <stdlib.h>

typedef struct Record {
    int id;
    char name[50];
    int value;
} Record;


// Work with records array
Record* service_generate_data(const size_t number);

int service_sort_by_name(Record* records, const size_t records_size);
int service_sort_by_value(Record* records, const size_t records_size);

int service_linear_search_by_name(char* searching_name, const Record* records, const size_t records_size);
int service_binary_search_by_name(char* searching_name, const Record* records, const size_t records_size);

int service_linear_search_by_value(const int searching_value, const Record* records, const size_t records_size);
int service_binary_search_by_value(const int searching_value, const Record* records, const size_t records_size);

// Work with data presentation
int service_write_record_in_file(const Record *records, size_t records_size);


// Free memory
int service_free_records(Record* records);

#endif