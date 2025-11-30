#define _CRT_SECURE_NO_WARNINGS 
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_NAME_LEN 50
#define MAX_LINE_LEN 200
#define ITERATIONS 1000
#define FILENAME "dataset_id_ascending.csv"

// --- 구조체 정의 ---
typedef struct {
    int id;
    char name[MAX_NAME_LEN];
    char gender;
    int korean;
    int english;
    int math;
    long long gradeProduct;
} Student;

// --- 트리 정렬용 노드 ---
typedef struct Node {
    Student data;
    struct Node* left;
    struct Node* right;
} Node;

// 전역 변수
long long comparison_count = 0;

// 정렬 기준 Enum
typedef enum {
    CRITERIA_ID = 0,
    CRITERIA_NAME,
    CRITERIA_GENDER,
    CRITERIA_GRADES
} Criteria;

// --- 함수 선언 ---
int compare_students(Student a, Student b, Criteria criteria, int ascending);
void copy_array(Student* dest, Student* src, int count);
void print_metrics(const char* algo_name, double avg_time, long long comparisons, long long memory);
void swap(Student* a, Student* b);
void shuffle_array(Student* arr, int n); // 새로 추가된 셔플 함수

// 정렬 함수들 선언
void bubble_sort(Student* arr, int n, Criteria c, int asc);
void selection_sort(Student* arr, int n, Criteria c, int asc);
void insertion_sort(Student* arr, int n, Criteria c, int asc);
void shell_sort(Student* arr, int n, Criteria c, int asc);
void quick_sort(Student* arr, int low, int high, Criteria c, int asc);
void heap_sort(Student* arr, int n, Criteria c, int asc);
void merge_sort(Student* arr, int left, int right, Criteria c, int asc);
void radix_sort(Student* arr, int n, Criteria c, int asc);
void tree_sort(Student* arr, int n, Criteria c, int asc);

// --- 파일 읽기 함수 ---
Student* load_students(const char* filename, int* out_count) {
    FILE* fp = fopen(filename, "r");
    if (!fp) {
        printf("Error: 파일을 열 수 없습니다. 파일명(%s)을 확인하세요.\n", filename);
        return NULL;
    }

    char line[MAX_LINE_LEN];
    int capacity = 10;
    int count = 0;

    Student* arr = (Student*)malloc(sizeof(Student) * capacity);

    if (!arr) {
        perror("Memory allocation failed");
        fclose(fp);
        return NULL;
    }

    fgets(line, sizeof(line), fp);

    while (fgets(line, sizeof(line), fp)) {
        if (count >= capacity) {
            capacity *= 2;
            Student* temp = (Student*)realloc(arr, sizeof(Student) * capacity);
            if (!temp) {
                perror("Reallocation failed");
                free(arr);
                fclose(fp);
                return NULL;
            }
            arr = temp;
        }

        Student s;
        memset(&s, 0, sizeof(Student));

        char* token = strtok(line, ",");
        if (token) s.id = atoi(token);

        token = strtok(NULL, ",");
        if (token) strncpy(s.name, token, MAX_NAME_LEN - 1);

        token = strtok(NULL, ",");
        if (token) s.gender = token[0];

        token = strtok(NULL, ",");
        if (token) s.korean = atoi(token);

        token = strtok(NULL, ",");
        if (token) s.english = atoi(token);

        token = strtok(NULL, ",");
        if (token) s.math = atoi(token);

        s.gradeProduct = (long long)s.korean * s.english * s.math;
        arr[count++] = s;
    }

    fclose(fp);

    Student* tight = (Student*)realloc(arr, sizeof(Student) * count);
    if (!tight) {
        *out_count = count;
        return arr;
    }

    arr = tight;
    *out_count = count;
    return arr;
}

// --- 메인 함수 ---
int main() {
    // 랜덤 시드 초기화 (Tree Sort 셔플용)
    srand((unsigned int)time(NULL));

    Student* original_data = NULL;
    Student* sort_buffer = NULL;
    int count = 0;

    printf("[System] Reading CSV file...\n");
    original_data = load_students(FILENAME, &count);

    if (original_data == NULL || count == 0) {
        printf("데이터를 불러오지 못했습니다.\n");
        system("pause");
        return 1;
    }
    printf("[System] %d records loaded.\n\n", count);

    sort_buffer = (Student*)malloc(sizeof(Student) * count);

    Criteria criteria_list[] = { CRITERIA_ID, CRITERIA_NAME, CRITERIA_GENDER, CRITERIA_GRADES };
    const char* criteria_names[] = { "ID", "NAME", "GENDER", "GRADES_SUM" };

    for (int c_idx = 0; c_idx < 4; c_idx++) {
        Criteria crit = criteria_list[c_idx];

        for (int asc_idx = 0; asc_idx < 2; asc_idx++) {
            int asc = (asc_idx == 0) ? 1 : 0;

            printf("===== Sorting Criteria: %s (%s) =====\n",
                criteria_names[c_idx],
                asc ? "Ascending" : "Descending");

            const char* algo_names[] = {
                "Bubble Sort", "Selection Sort", "Insertion Sort",
                "Shell Sort", "Quick Sort", "Heap Sort",
                "Merge Sort", "Radix Sort", "Tree Sort"
            };

            for (int algo = 0; algo < 9; algo++) {
                if (crit == CRITERIA_GENDER) {
                    if (algo == 1 || algo == 3 || algo == 4 || algo == 5) {
                        continue;
                    }
                }

                if (algo == 7 && (crit == CRITERIA_NAME || crit == CRITERIA_GENDER)) {
                    continue;
                }

                double total_time = 0;
                long long final_comparisons = 0;
                long long estimated_memory = 0;

                int current_iterations = ITERATIONS;
                // [최적화 후] 버블 정렬 등도 최적화되었지만 안전을 위해 데이터 많으면 반복 횟수 조절
                if (count > 5000 && (algo == 0 || algo == 1)) {
                    current_iterations = 1;
                }

                for (int k = 0; k < current_iterations; k++) {
                    copy_array(sort_buffer, original_data, count);
                    comparison_count = 0;

                    clock_t start = clock();

                    switch (algo) {
                    case 0: bubble_sort(sort_buffer, count, crit, asc); break;
                    case 1: selection_sort(sort_buffer, count, crit, asc); break;
                    case 2: insertion_sort(sort_buffer, count, crit, asc); break;
                    case 3: shell_sort(sort_buffer, count, crit, asc); break;
                    case 4: quick_sort(sort_buffer, 0, count - 1, crit, asc); break;
                    case 5: heap_sort(sort_buffer, count, crit, asc); break;
                    case 6: merge_sort(sort_buffer, 0, count - 1, crit, asc);
                        estimated_memory = sizeof(Student) * count; break;
                    case 7: radix_sort(sort_buffer, count, crit, asc);
                        estimated_memory = sizeof(Student) * count; break;
                    case 8: tree_sort(sort_buffer, count, crit, asc);
                        estimated_memory = (sizeof(Node) * count); break;
                    }

                    clock_t end = clock();
                    total_time += (double)(end - start) / CLOCKS_PER_SEC;

                    if (k == 0) final_comparisons = comparison_count;
                }

                print_metrics(algo_names[algo], total_time / current_iterations, final_comparisons, estimated_memory);
            }
            printf("\n");
        }
    }

    free(sort_buffer);
    free(original_data);

    system("pause");
    return 0;
}

// --- Helper Functions ---

void copy_array(Student* dest, Student* src, int count) {
    memcpy(dest, src, sizeof(Student) * count);
}

void swap(Student* a, Student* b) {
    Student temp = *a;
    *a = *b;
    *b = temp;
}

// Fisher-Yates Shuffle for Tree Sort Optimization
void shuffle_array(Student* arr, int n) {
    for (int i = n - 1; i > 0; i--) {
        int j = rand() % (i + 1);
        swap(&arr[i], &arr[j]);
    }
}

void print_metrics(const char* algo_name, double avg_time, long long comparisons, long long memory) {
    printf("%-15s | Time: %.6f sec | Comp: %10lld | Mem: %10lld bytes\n",
        algo_name, avg_time, comparisons, memory);
}

int compare_students(Student a, Student b, Criteria criteria, int ascending) {
    comparison_count++;
    int result = 0;

    long long sum_a = (long long)a.korean + a.english + a.math;
    long long sum_b = (long long)b.korean + b.english + b.math;

    switch (criteria) {
    case CRITERIA_ID:
        if (a.id > b.id) result = 1;
        else if (a.id < b.id) result = -1;
        break;
    case CRITERIA_NAME:
        result = strcmp(a.name, b.name);
        break;
    case CRITERIA_GENDER:
        if (a.gender > b.gender) result = 1;
        else if (a.gender < b.gender) result = -1;
        break;
    case CRITERIA_GRADES:
        if (sum_a != sum_b)
            result = (sum_a > sum_b) ? 1 : -1;
        else if (a.korean != b.korean)
            result = (a.korean > b.korean) ? 1 : -1;
        else if (a.english != b.english)
            result = (a.english > b.english) ? 1 : -1;
        else if (a.math != b.math)
            result = (a.math > b.math) ? 1 : -1;
        break;
    }

    if (!ascending) result = -result;
    return result;
}

// --- Sort Implementations (Fully Optimized) ---

// 1. Bubble Sort (Early Exit Optimization)
void bubble_sort(Student* arr, int n, Criteria c, int asc) {
    for (int i = 0; i < n - 1; i++) {
        int swapped = 0;
        for (int j = 0; j < n - i - 1; j++) {
            if (compare_students(arr[j], arr[j + 1], c, asc) > 0) {
                swap(&arr[j], &arr[j + 1]);
                swapped = 1;
            }
        }
        if (!swapped) break;
    }
}

// 2. Selection Sort (Standard - cannot optimize comparisons easily)
void selection_sort(Student* arr, int n, Criteria c, int asc) {
    for (int i = 0; i < n - 1; i++) {
        int min_idx = i;
        for (int j = i + 1; j < n; j++) {
            if (compare_students(arr[j], arr[min_idx], c, asc) < 0) {
                min_idx = j;
            }
        }
        if (min_idx != i) swap(&arr[i], &arr[min_idx]);
    }
}

// 3. Insertion Sort (Binary Insertion Sort Optimization)
void insertion_sort(Student* arr, int n, Criteria c, int asc) {
    for (int i = 1; i < n; i++) {
        Student key = arr[i];
        int left = 0;
        int right = i - 1;
        int pos;

        // Binary search for position
        while (left <= right) {
            int mid = left + (right - left) / 2;
            if (compare_students(key, arr[mid], c, asc) < 0) {
                right = mid - 1;
            }
            else {
                left = mid + 1;
            }
        }
        pos = left;

        // Shift elements
        if (pos != i) {
            for (int k = i; k > pos; k--) {
                arr[k] = arr[k - 1];
            }
            arr[pos] = key;
        }
    }
}

// 4. Shell Sort (Knuth Sequence Optimization)
void shell_sort(Student* arr, int n, Criteria c, int asc) {
    int h = 1;
    while (h < n / 3) h = 3 * h + 1;

    while (h >= 1) {
        for (int i = h; i < n; i++) {
            Student temp = arr[i];
            int j;
            for (j = i; j >= h; j -= h) {
                comparison_count++;
                if (compare_students(arr[j - h], temp, c, asc) > 0) {
                    arr[j] = arr[j - h];
                }
                else {
                    break;
                }
            }
            arr[j] = temp;
        }
        h /= 3;
    }
}

// 5. Quick Sort (Median-of-Three Optimization)
void quick_sort(Student* arr, int low, int high, Criteria c, int asc) {
    if (low < high) {
        // Median of Three
        int mid = low + (high - low) / 2;
        if (compare_students(arr[low], arr[mid], c, asc) > 0) swap(&arr[low], &arr[mid]);
        if (compare_students(arr[low], arr[high], c, asc) > 0) swap(&arr[low], &arr[high]);
        if (compare_students(arr[mid], arr[high], c, asc) > 0) swap(&arr[mid], &arr[high]);

        swap(&arr[mid], &arr[high]); // Pivot to end
        Student pivot = arr[high];

        int i = (low - 1);
        for (int j = low; j <= high - 1; j++) {
            if (compare_students(arr[j], pivot, c, asc) < 0) {
                i++;
                swap(&arr[i], &arr[j]);
            }
        }
        swap(&arr[i + 1], &arr[high]);
        int pi = i + 1;

        quick_sort(arr, low, pi - 1, c, asc);
        quick_sort(arr, pi + 1, high, c, asc);
    }
}

void heapify(Student* arr, int n, int i, Criteria c, int asc) {
    int largest = i;
    int left = 2 * i + 1;
    int right = 2 * i + 2;

    if (left < n && compare_students(arr[left], arr[largest], c, asc) > 0)
        largest = left;

    if (right < n && compare_students(arr[right], arr[largest], c, asc) > 0)
        largest = right;

    if (largest != i) {
        swap(&arr[i], &arr[largest]);
        heapify(arr, n, largest, c, asc);
    }
}

void heap_sort(Student* arr, int n, Criteria c, int asc) {
    for (int i = n / 2 - 1; i >= 0; i--)
        heapify(arr, n, i, c, asc);

    for (int i = n - 1; i > 0; i--) {
        swap(&arr[0], &arr[i]);
        heapify(arr, i, 0, c, asc);
    }
}

void merge(Student* arr, int l, int m, int r, Criteria c, int asc) {
    int n1 = m - l + 1;
    int n2 = r - m;

    Student* L = (Student*)malloc(n1 * sizeof(Student));
    Student* R = (Student*)malloc(n2 * sizeof(Student));

    for (int i = 0; i < n1; i++) L[i] = arr[l + i];
    for (int j = 0; j < n2; j++) R[j] = arr[m + 1 + j];

    int i = 0, j = 0, k = l;
    while (i < n1 && j < n2) {
        if (compare_students(L[i], R[j], c, asc) <= 0) {
            arr[k] = L[i];
            i++;
        }
        else {
            arr[k] = R[j];
            j++;
        }
        k++;
    }

    while (i < n1) arr[k++] = L[i++];
    while (j < n2) arr[k++] = R[j++];

    free(L);
    free(R);
}

void merge_sort(Student* arr, int left, int right, Criteria c, int asc) {
    if (left < right) {
        int m = left + (right - left) / 2;
        merge_sort(arr, left, m, c, asc);
        merge_sort(arr, m + 1, right, c, asc);

        // Skip merge if already sorted
        if (compare_students(arr[m], arr[m + 1], c, asc) <= 0) {
            return;
        }
        merge(arr, left, m, right, c, asc);
    }
}

long long get_radix_value(Student s, Criteria c) {
    if (c == CRITERIA_ID) return s.id;
    if (c == CRITERIA_GRADES) {
        long long sum = (long long)s.korean + s.english + s.math;
        return sum * 1000 + s.korean;
    }
    return 0;
}

void count_sort_radix(Student* arr, int n, long long exp, Criteria c, int asc) {
    Student* output = (Student*)malloc(n * sizeof(Student));
    int count[10] = { 0 };

    for (int i = 0; i < n; i++) {
        long long val = get_radix_value(arr[i], c);
        count[(val / exp) % 10]++;
    }

    for (int i = 1; i < 10; i++) count[i] += count[i - 1];

    for (int i = n - 1; i >= 0; i--) {
        long long val = get_radix_value(arr[i], c);
        output[count[(val / exp) % 10] - 1] = arr[i];
        count[(val / exp) % 10]--;
    }

    for (int i = 0; i < n; i++) arr[i] = output[i];
    free(output);
}

void radix_sort(Student* arr, int n, Criteria c, int asc) {
    long long max_val = 0;
    for (int i = 0; i < n; i++) {
        long long val = get_radix_value(arr[i], c);
        if (val > max_val) max_val = val;
    }

    for (long long exp = 1; max_val / exp > 0; exp *= 10)
        count_sort_radix(arr, n, exp, c, asc);

    if (!asc) {
        for (int i = 0; i < n / 2; i++) swap(&arr[i], &arr[n - 1 - i]);
    }
}

// 9. Tree Sort (Optimized: Randomize array before insertion)
void insert_node(Node** root, Student data, Criteria c, int asc) {
    Node* new_node = (Node*)malloc(sizeof(Node));
    new_node->data = data;
    new_node->left = new_node->right = NULL;

    if (*root == NULL) {
        *root = new_node;
        return;
    }

    Node* current = *root;
    while (1) {
        comparison_count++;
        int cmp = compare_students(data, current->data, c, asc);

        if (cmp < 0) {
            if (current->left == NULL) {
                current->left = new_node;
                break;
            }
            current = current->left;
        }
        else {
            if (current->right == NULL) {
                current->right = new_node;
                break;
            }
            current = current->right;
        }
    }
}

void tree_sort(Student* arr, int n, Criteria c, int asc) {
    // [Optimization] Shuffle first to ensure balanced tree
    shuffle_array(arr, n);

    Node* root = NULL;
    for (int i = 0; i < n; i++) {
        insert_node(&root, arr[i], c, asc);
    }

    Node** stack = (Node**)malloc(sizeof(Node*) * n);
    int top = -1;
    int index = 0;
    Node* current = root;

    while (current != NULL || top != -1) {
        while (current != NULL) {
            stack[++top] = current;
            current = current->left;
        }
        current = stack[top--];
        arr[index++] = current->data;
        Node* temp = current;
        current = current->right;
        free(temp);
    }
    free(stack);
}
