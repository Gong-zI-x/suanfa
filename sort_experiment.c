#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#ifdef _WIN32
#include <windows.h>
#endif

#define SAMPLE_COUNT 10
#define MAX_RECURSION_LOG 200000
#define BUBBLE_RUN_LIMIT 10000

typedef long long ll;

typedef struct {
    ll comparisons;
    ll recursionCount;
    int *subSizes;
    int subSizeCount;
    int subSizeCapacity;
} SortStats;

static void initStats(SortStats *stats) {
    stats->comparisons = 0;
    stats->recursionCount = 0;
    stats->subSizeCapacity = MAX_RECURSION_LOG;
    stats->subSizeCount = 0;
    stats->subSizes = (int *)malloc(sizeof(int) * stats->subSizeCapacity);
    if (stats->subSizes == NULL) {
        printf("内存分配失败\n");
        exit(1);
    }
}

static void freeStats(SortStats *stats) {
    free(stats->subSizes);
    stats->subSizes = NULL;
}

static void recordSubSize(SortStats *stats, int size) {
    stats->recursionCount++;
    if (stats->subSizeCount < stats->subSizeCapacity) {
        stats->subSizes[stats->subSizeCount++] = size;
    }
}

#include "bubble_sort.c"
#include "merge_sort.c"
#include "quick_sort.c"

static const int DATA_SIZES[] = {10, 100, 1000, 2000, 5000, 10000, 100000};
static const int DATA_SIZE_COUNT = sizeof(DATA_SIZES) / sizeof(DATA_SIZES[0]);

static double nowMs(void) {
    return (double)clock() * 1000.0 / CLOCKS_PER_SEC;
}

static int randomInt(int maxValue) {
    return ((rand() << 15) ^ rand()) % maxValue;
}

static void generateRandomArray(int a[], int n) {
    for (int i = 0; i < n; i++) {
        a[i] = randomInt(1000000);
    }
}

static void copyArray(int dest[], const int src[], int n) {
    memcpy(dest, src, sizeof(int) * n);
}

static int isSorted(const int a[], int n) {
    for (int i = 1; i < n; i++) {
        if (a[i - 1] > a[i]) {
            return 0;
        }
    }
    return 1;
}

static void printArraySample(const char *title, const int a[], int n) {
    printf("%s", title);
    if (n <= SAMPLE_COUNT * 2) {
        printf("[");
        for (int i = 0; i < n; i++) {
            printf("%d", a[i]);
            if (i != n - 1) printf(", ");
        }
        printf("]\n");
        return;
    }

    printf("前%d个[", SAMPLE_COUNT);
    for (int i = 0; i < SAMPLE_COUNT; i++) {
        printf("%d", a[i]);
        if (i != SAMPLE_COUNT - 1) printf(", ");
    }
    printf("] ... 后%d个[", SAMPLE_COUNT);
    for (int i = n - SAMPLE_COUNT; i < n; i++) {
        printf("%d", a[i]);
        if (i != n - 1) printf(", ");
    }
    printf("]\n");
}

static void printSubSizeSample(const char *name, const SortStats *stats) {
    printf("%s递归子问题规模记录：递归调用次数=%lld，已记录=%d", name, stats->recursionCount, stats->subSizeCount);
    if (stats->recursionCount > stats->subSizeCount) {
        printf("（仅显示前%d个）", stats->subSizeCapacity);
    }
    printf("\n");

    int count = stats->subSizeCount;
    if (count == 0) return;

    printf("  子问题规模样例：");
    int limit = count < 30 ? count : 30;
    for (int i = 0; i < limit; i++) {
        printf("%d", stats->subSizes[i]);
        if (i != limit - 1) printf(", ");
    }
    if (count > limit) printf(", ...");
    printf("\n");
}

static void runOneAlgorithm(const char *name, void (*sortFunc)(int *, int, SortStats *), const int original[], int n) {
    int *work = (int *)malloc(sizeof(int) * n);
    if (work == NULL) {
        printf("内存分配失败\n");
        exit(1);
    }
    copyArray(work, original, n);

    SortStats stats;
    initStats(&stats);

    double start = nowMs();
    sortFunc(work, n, &stats);
    double end = nowMs();

    printf("数据规模 n=%d | %-8s | 比较次数=%14lld | 时间=%10.3f ms | 正确性=%s\n",
           n, name, stats.comparisons, end - start, isSorted(work, n) ? "通过" : "失败");
    printArraySample("  输出样例：", work, n);

    if (strcmp(name, "合并排序") == 0 || strcmp(name, "快速排序") == 0) {
        printSubSizeSample(name, &stats);
    }

    freeStats(&stats);
    free(work);
}

static void runExperiment(int n) {
    int *original = (int *)malloc(sizeof(int) * n);
    if (original == NULL) {
        printf("内存分配失败\n");
        exit(1);
    }

    generateRandomArray(original, n);

    printf("\n============================================================\n");
    printf("当前数据规模：n = %d\n", n);
    printArraySample("输入样例：", original, n);

    if (n <= BUBBLE_RUN_LIMIT) {
        runOneAlgorithm("冒泡排序", bubbleSort, original, n);
    } else {
        printf("数据规模 n=%d | %-8s | 超过默认运行上限%d，避免执行时间过长，本次跳过。\n", n, "冒泡排序", BUBBLE_RUN_LIMIT);
    }

    runOneAlgorithm("合并排序", mergeSort, original, n);
    runOneAlgorithm("快速排序", quickSort, original, n);

    free(original);
}

static void runEquivalenceClassTest(void) {
    printf("\n================ 100个随机数两次测试：输入等价类观察 ================\n");
    for (int t = 1; t <= 2; t++) {
        int n = 100;
        int *original = (int *)malloc(sizeof(int) * n);
        if (original == NULL) {
            printf("内存分配失败\n");
            exit(1);
        }
        generateRandomArray(original, n);
        printf("\n第%d次生成100个随机数，数据规模 n=%d：\n", t, n);
        printArraySample("输入数据：", original, n);
        runOneAlgorithm("冒泡排序", bubbleSort, original, n);
        runOneAlgorithm("合并排序", mergeSort, original, n);
        runOneAlgorithm("快速排序", quickSort, original, n);
        free(original);
    }
}

int main(void) {
#ifdef _WIN32
    SetConsoleOutputCP(CP_UTF8);
#endif
    srand((unsigned int)time(NULL));

    runEquivalenceClassTest();

    printf("\n================ 不同数据规模排序实验 ================\n");
    printf("顶层文件中固定写入的数据规模：");
    for (int i = 0; i < DATA_SIZE_COUNT; i++) {
        printf("%d", DATA_SIZES[i]);
        if (i != DATA_SIZE_COUNT - 1) printf(", ");
    }
    printf("\n");
    printf("说明：每一组结果前都会显示当前数据规模 n。\n");
    printf("说明：大规模数据仅展示前后各%d个输入/输出样例。\n", SAMPLE_COUNT);
    printf("说明：冒泡排序时间复杂度为O(n^2)，n超过%d时默认跳过，防止实验运行过久。\n", BUBBLE_RUN_LIMIT);

    for (int i = 0; i < DATA_SIZE_COUNT; i++) {
        runExperiment(DATA_SIZES[i]);
    }

    return 0;
}
