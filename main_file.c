#include <stdio.h>
#include <string.h> 
#include <stdlib.h>
#include <time.h>

// меняет местами элементы
void swap(int *x, int *y);

// разбивает массив, нужно для быстрой сортировки
int partition(int arr[], int low, int high, int len, int *cnt_p, int *cnt_s);

// сама быстрая сортировка
void quick_sort(int arr[], int low, int high, int len, int *cnt_p, int *cnt_s);

// сортировка выбором. на каждой итерации находит минимальный
// элемент в неотсортированной части массива и меняет его местами с первым элементом этой части
void selection_sort(int arr[], int low, int high, int len, int *cnt_p, int *cnt_s);

// возвращает минимальный элемент массива на участке от low до high
// включительно. в ind_min записывается индекс этого элемента
int min(int arr[], int low, int high, int* ind_min, int *cnt_s);

// сортировка вставками. сначала берем один эелемент и соседний, сравниваем, 
// если левый больше правого — меняем местами. затем переходим к треьему элементу, сравниваем его с 
// двумя предыдущими и так далее 
void insert_sort(int arr[], int len, int *cnt_p, int *cnt_s);

// сортировка Шелла, берем длину, делим на два - это наш шаг, с которым мы выбираем элементы и сортируем их
// каждый раз шаг уменьшается на 2, таким образом мы приходим к сортировке вставками (когда шаг = 1)
void shell_sort(int arr[], int len, int *cnt_p, int *cnt_s);

// создает рандомный массив
int* create_random_array(int *len);

// из файла создает массив и заносит туда числа
int* load_array_from_file(int *len);

//выбор способа создания массива
int* input_array(int *len);

int main(void)
{
    int len = 0, count_permutations = 0, count_comparisons = 0;
    double result_qs, result_shs, result_ss;
    clock_t start_time, end_time;
    srand(time(NULL));

    int *arr = input_array(&len);
    int *arr_quick_sort = (int*)malloc((size_t)(len) * sizeof(int));
    int *arr_shell_sort = (int*)malloc((size_t)(len) * sizeof(int));
    int *arr_selection_sort = (int*)malloc((size_t)(len) * sizeof(int));

    // копии списка arr для каждой из сортировок
    memcpy(arr_quick_sort, arr, len * sizeof(int));
    memcpy(arr_shell_sort, arr, len * sizeof(int));
    memcpy(arr_selection_sort, arr, len * sizeof(int));

    // БЫСТРАЯ СОРТИРОВКА
    start_time = clock();
    quick_sort(arr_quick_sort, 0, len - 1, len, &count_permutations, &count_comparisons);
    end_time = clock();

    result_qs = (double)(end_time - start_time) / CLOCKS_PER_SEC;

    printf("\nQUICK SORT\n");
    printf("Time: %f\n", result_qs);
    printf("The number of permutations: %d\n", count_permutations);
    printf("The number of comparisons %d\n", count_comparisons);


    // СОРТИРОВКА ШЕЛЛА
    count_permutations = 0;
    count_comparisons = 0;
    start_time = clock();
    shell_sort(arr_shell_sort, len, &count_permutations, &count_comparisons);
    end_time = clock();

    result_shs = (double)(end_time - start_time) / CLOCKS_PER_SEC;

    printf("\nSHELL SORT\n");
    printf("Time: %f\n", result_shs);
    printf("The number of permutations: %d\n", count_permutations);
    printf("The number of comparisons %d\n", count_comparisons);

    // СОРТИРОВКА ВЫБОРОМ (по минимальному элементу)
    count_permutations = 0;
    count_comparisons = 0;
    start_time = clock();
    selection_sort(arr_selection_sort, 0, len - 1, len, &count_permutations, &count_comparisons);
    end_time = clock();

    result_ss = (double)(end_time - start_time) / CLOCKS_PER_SEC;

    printf("\nSELECTION SORT\n");
    printf("Time: %f\n", result_ss);
    printf("The number of permutations: %d\n", count_permutations);
    printf("The number of comparisons %d\n", count_comparisons);

    free(arr);
    free(arr_quick_sort);
    free(arr_shell_sort);
    free(arr_selection_sort);
    return 0;
}

void swap(int *x, int *y)
{
    int temp = *x;
    *x = *y;
    *y = temp;
}

int partition(int arr[], int low, int high, int len, int *cnt_p, int *cnt_s)
{
    int pivot;
    int i, j;

    pivot = arr[(low + high) / 2];

    i = low;
    j = high;

    while (i <= j)
    {
        while (arr[i] < pivot)
        {
            i++;
            (*cnt_s)++;
        }
        (*cnt_s)++;
        while (arr[j] > pivot)
        {
            j--;
            (*cnt_s)++;
        }
        (*cnt_s)++;
        if (i <= j)
        {
            if (i != j)
            {
                swap(&arr[i], &arr[j]);
                (*cnt_p)++;
            }

            i++;
            j--;
        }

    }

    return i;
}

void quick_sort(int arr[], int low, int high, int len, int *cnt_p, int *cnt_s)
{
    int p;

    if (low >= high)
    {
        return;
    }

    p = partition(arr, low, high, len, cnt_p, cnt_s);

    quick_sort(arr, low, p - 1, len, cnt_p, cnt_s);
    quick_sort(arr, p, high, len, cnt_p, cnt_s);
}

void selection_sort(int arr[], int low, int high, int len, int *cnt_p, int *cnt_s) 
{
    for (int i = low; i < high; i++) 
    {
        int ind_min;
        (*cnt_s)++;
        if (arr[i] > min(arr, i + 1, high, &ind_min, cnt_s)) 
        {
            swap(&arr[ind_min], &arr[i]);
            (*cnt_p)++;
        }
    }
}

int min(int arr[], int low, int high, int* ind_min, int *cnt_s) 
{
    int result = arr[low];
    *ind_min = low;
    for (int i = low + 1; i <= high; i++) 
    {
        (*cnt_s)++;
        if (arr[i] < result) 
        {
            result = arr[i];
            *ind_min = i;
        }

    }
    return result;
}

void insert_sort(int arr[], int len, int *cnt_p, int *cnt_s) {
    for (int i = 1; i < len; i++) {
        int temp = i;
        int j = i - 1;
        while (j >= 0) {
            (*cnt_s)++;
            if (arr[j] > arr[temp])
            {
                swap(&arr[j], &arr[temp]);
                (*cnt_p)++;
                temp = j;
                j--;
            }
            else
            {
                break;
            }
        }
    }
    return;
} 

void shell_sort(int arr[], int len, int *cnt_p, int *cnt_s)
{
    int current = len / 2;
    while (current > 1)
    {
        for (int i = 0; i < current; i++) 
        {
            for (int j = i + current; j < len; j += current) 
            {
                int temp = j;
                int k = j - current;
                while (k >= 0) 
                {
                    (*cnt_s)++;
                    if (arr[k] > arr[temp])
                    {
                        swap(&arr[k], &arr[temp]);
                        (*cnt_p)++;
                        temp = k;
                        k -= current;
                    }
                    else
                    {
                        break;
                    }
                }
            }
        }
        current /= 2;
    }
    if (current <= 1)
    {
        insert_sort(arr, len, cnt_p, cnt_s);
    }
}

int* create_random_array(int *len)
{
    printf("enter array size (at least 5000): ");

    scanf("%d", len);

    int *arr = (int*)malloc((size_t)(*len) * sizeof(int));

    for (int i = 0; i < *len; i++)
    {
        arr[i] = rand() % 200001 - 100000;
    }

    return arr;
}

int* load_array_from_file(int *len)
{
    char filename[256];
    int value;
    int count = 0;

    printf("enter filename: ");

    scanf("%255s", filename);

    FILE *file = fopen(filename, "r");

    if (file == NULL)
    {
        printf("file opening error\n");
        return NULL;
    }

    // подсчет количества элементов в файле
    while (fscanf(file, "%d", &value) == 1)
    {
        count++;
    }

    
    // if (!feof(file) || count == 0)
    // {
    //     printf("incorrect file data\n");
    //     fclose(file);
    //     return NULL;
    // }

    *len = count;
    
    // выделение памяти под массив
    int *arr = (int*)malloc((size_t)(*len) * sizeof(int));

    // возврат к началу файла
    rewind(file);

    // чтение элементов массива
    for (int i = 0; i < *len; i++)
    {
        fscanf(file, "%d", &arr[i]);
    }

    fclose(file);

    return arr;
}

int* input_array(int *len)
{
    int choice;

    printf("choose array input method:\n");
    printf("1 - generate random array\n");
    printf("2 - load array from file\n");
    printf("your choice: ");

    scanf("%d", &choice);

    switch (choice)
    {
        case 1:
            return create_random_array(len);

        case 2:
            return load_array_from_file(len);

        default:
            printf("incorrect choice\n");
            return NULL;
    }
}
