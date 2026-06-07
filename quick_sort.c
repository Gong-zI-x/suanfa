static int partitionArray(int a[], int low, int high, SortStats *stats) {
    int pivot = a[high];
    int i = low - 1;

    for (int j = low; j < high; j++) {
        stats->comparisons++;
        if (a[j] <= pivot) {
            i++;
            int temp = a[i];
            a[i] = a[j];
            a[j] = temp;
        }
    }

    int temp = a[i + 1];
    a[i + 1] = a[high];
    a[high] = temp;
    return i + 1;
}

static void quickSortRec(int a[], int low, int high, SortStats *stats) {
    int size = high - low + 1;
    if (size > 0) recordSubSize(stats, size);
    if (low >= high) return;

    int pivotIndex = partitionArray(a, low, high, stats);
    quickSortRec(a, low, pivotIndex - 1, stats);
    quickSortRec(a, pivotIndex + 1, high, stats);
}

static void quickSort(int a[], int n, SortStats *stats) {
    quickSortRec(a, 0, n - 1, stats);
}
