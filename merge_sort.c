static void merge(int a[], int temp[], int left, int mid, int right, SortStats *stats) {
    int i = left;
    int j = mid + 1;
    int k = left;

    while (i <= mid && j <= right) {
        stats->comparisons++;
        if (a[i] <= a[j]) {
            temp[k++] = a[i++];
        } else {
            temp[k++] = a[j++];
        }
    }

    while (i <= mid) temp[k++] = a[i++];
    while (j <= right) temp[k++] = a[j++];

    for (i = left; i <= right; i++) {
        a[i] = temp[i];
    }
}

static void mergeSortRec(int a[], int temp[], int left, int right, SortStats *stats) {
    int size = right - left + 1;
    recordSubSize(stats, size);
    if (left >= right) return;

    int mid = left + (right - left) / 2;
    mergeSortRec(a, temp, left, mid, stats);
    mergeSortRec(a, temp, mid + 1, right, stats);
    merge(a, temp, left, mid, right, stats);
}

static void mergeSort(int a[], int n, SortStats *stats) {
    int *temp = (int *)malloc(sizeof(int) * n);
    if (temp == NULL) {
        printf("内存分配失败\n");
        exit(1);
    }
    mergeSortRec(a, temp, 0, n - 1, stats);
    free(temp);
}
