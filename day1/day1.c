#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

#define ARR_MAX 2000

#define COUNT_PAIR_PATTERN(cl) "Number: %i Count: %i\n", cl.number, cl.count

typedef struct {
    int number;
    int count;
} countpair_t;


int find_rep(int target, int numbers[], int numbers_len);
void remove_duplicates(int arr_out[], int *arr_out_len, int arr[], int size);
int comp(const void *a, const void *b);
int find_top_3_stack(int numbers[], int numbers_len);
static bool contains(const int arr[], int len, int target);

int main(int argc, char** argv) {
    FILE *fptr = fopen(argv[1], "r");
    if (fptr == NULL) {
        perror("Could not open file");
        return -1;
    }

    char linebuf[16];
    int numbers[ARR_MAX], numbers_len = 0;

    while (fgets(linebuf, 16, fptr)) {
        if (numbers_len < ARR_MAX)
            numbers[numbers_len++] = atoi(linebuf);
        printf("String: %s", linebuf);
        printf("Int: %i\n", atoi(linebuf)); 
        printf("Array: %i\n\n", numbers[numbers_len - 1]); 
    }

    fclose(fptr);


    // printf("DONE\n");

    printf("%i", find_top_3_stack(numbers, numbers_len));

    return 0;
}

int find_top_3_stack(int numbers[], int numbers_len) {
    int acc = 0;
    int compare_list[1024], compare_list_len;
    countpair_t count_list[1024];
    int count_list_len;

    remove_duplicates(compare_list, &compare_list_len, numbers, numbers_len);

    for(int i = 0; i < compare_list_len; i++) {
        printf("%i \n", compare_list[i]);
    }

    for (int i = 0; i < compare_list_len; i++) {
        count_list[i].number = compare_list[i];
        count_list[i].count = find_rep(compare_list[i], numbers, numbers_len);
        count_list_len++;

        printf(COUNT_PAIR_PATTERN(count_list[i]));
    }

    printf("\n");

    qsort(count_list, count_list_len, sizeof(countpair_t), comp);
    
    for (int i = 0; i < compare_list_len; i++) {
        printf(COUNT_PAIR_PATTERN(count_list[i]));
    }

    return  count_list[0].number * count_list[1].number * count_list[2].number;
}

// check if an array contains target between arr[0..len-1]
static bool contains(const int arr[], int len, int target) {
    for (int i = 0; i < len; i++) {
        if (arr[i] == target) {
            return true;
        }
    }
    return false;
}

void remove_duplicates(int arr_out[], int *arr_out_len, int arr[], int size) {
    *arr_out_len = 0;
    if (size <= 0) {
        return;
    }

    // check output array if it contains the current number
    for (int i = 0; i < size; i++) {
        if (!contains(arr_out, *arr_out_len, arr[i])) {
            arr_out[*arr_out_len] = arr[i];
            (*arr_out_len)++;
        }
    }
}


int find_rep(int target, int numbers[], int numbers_len) {
    int repeat_count = 0;
    for (int i = 0; i < numbers_len; i++) {
        if (target == numbers[i])
            repeat_count++;
    }
    return repeat_count;
}

// Custom comparator (GeeksforGeeks)
int comp(const void *a, const void *b) {

    // If a is smaller, positive value will be returned
    return (((countpair_t *)a)->count - ((countpair_t *)b)->count);
}
