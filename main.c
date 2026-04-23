#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "service.h"

static const int NUMBER_OF_RECORDS = 1000;


int main(void) {
    short res;

    Record* records = service_generate_data(NUMBER_OF_RECORDS);
    if (records == NULL) {
        printf("An error occurred when allocating memory");
        return 1;
    }


    char searching_name[50];
    printf("Search name: ");
    fgets(searching_name, sizeof(searching_name), stdin);
    searching_name[strcspn(searching_name, "\n")] = '\0';

    res = service_linear_search_by_name(searching_name, records, NUMBER_OF_RECORDS);
    if (res == -1) printf("An error occurred during linear searching by name\n"); else printf("linear search -> count of operations: %d\n", res);
    printf("\n");

    
    res = service_sort_by_name(records, NUMBER_OF_RECORDS);
    if (res == 1) {
        printf("An error occurred when sorting array of records by name");
        return 1;
    }

    
    res = service_binary_search_by_name(searching_name, records, NUMBER_OF_RECORDS);
    if (res == -1) printf("An error occurred during binary searching by name\n"); else printf("binary search -> count of operations: %d\n", res);
    printf("\n");

    
    int searching_value;
    printf("Search value: ");
    scanf("%d", &searching_value);

    res = service_linear_search_by_value(searching_value, records, NUMBER_OF_RECORDS);
    if (res == -1) printf("An error occurred during linear searching by value\n"); else printf("linear search -> count of operations: %d\n", res);
    printf("\n");

    res = service_sort_by_value(records, NUMBER_OF_RECORDS);
    if (res == 1) {
        printf("An error occurred when sorting array of records by value");
        return 1;
    }

    res = service_binary_search_by_value(searching_value, records, NUMBER_OF_RECORDS);
    if (res == -1) printf("An error occurred during binary searching by value\n"); else printf("binary search -> count of operations: %d\n", res);
    printf("\n");

    res = service_write_record_in_file(records, NUMBER_OF_RECORDS);
    if (res == 1) {
        printf("An error occurred when writing in file");
        return 1;
    }


    service_free_records(records);
    return 0;
}