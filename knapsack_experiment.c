#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#ifdef _WIN32
#include <windows.h>
#endif

#define VALUE_SCALE 100
#define RESULT_SAMPLE_COUNT 10
#define BRUTE_FORCE_LIMIT 24
#define BACKTRACK_LIMIT 28
#define DP_CELL_LIMIT 30000000LL

typedef struct {
    int id;
    int weight;
    double value;
} Item;

typedef struct {
    char algorithmName[32];
    int *selected;
    int selectedCount;
    int totalWeight;
    double totalValue;
    int skipped;
    char message[160];
} KnapsackResult;

static const int ITEM_COUNTS[] = {1000, 2000, 3000, 4000, 5000, 6000, 7000, 8000, 9000, 10000, 20000, 40000, 80000, 160000, 320000};
static const int ITEM_COUNT_SIZE = sizeof(ITEM_COUNTS) / sizeof(ITEM_COUNTS[0]);
static const int CAPACITIES[] = {10000, 100000, 1000000};
static const int CAPACITY_SIZE = sizeof(CAPACITIES) / sizeof(CAPACITIES[0]);

static void initKnapsackResult(KnapsackResult *result, int n, const char *algorithmName) {
    strncpy(result->algorithmName, algorithmName, sizeof(result->algorithmName) - 1);
    result->algorithmName[sizeof(result->algorithmName) - 1] = '\0';
    result->selected = (int *)malloc(sizeof(int) * n);
    if (result->selected == NULL) {
        printf("结果数组内存分配失败\n");
        exit(1);
    }
    result->selectedCount = 0;
    result->totalWeight = 0;
    result->totalValue = 0.0;
    result->skipped = 0;
    result->message[0] = '\0';
}

static void freeKnapsackResult(KnapsackResult *result) {
    free(result->selected);
    result->selected = NULL;
}

#include "knapsack_bruteforce.c"
#include "knapsack_dynamic.c"
#include "knapsack_greedy.c"
#include "knapsack_backtracking.c"

static double nowMs(void) {
    return (double)clock() * 1000.0 / CLOCKS_PER_SEC;
}

static int randomIntRange(int left, int right) {
    return left + (((rand() << 15) ^ rand()) % (right - left + 1));
}

static double randomValue(void) {
    int cents = randomIntRange(100 * VALUE_SCALE, 1000 * VALUE_SCALE);
    return cents / 100.0;
}

static void generateItems(Item items[], int n) {
    for (int i = 0; i < n; i++) {
        items[i].id = i + 1;
        items[i].weight = randomIntRange(1, 100);
        items[i].value = randomValue();
    }
}

static void printDatasetSample(const Item items[], int n, int capacity) {
    printf("\n============================================================\n");
    printf("当前数据集：物品数量 n=%d，背包容量 C=%d\n", n, capacity);
    printf("物品样例：");
    int limit = n < RESULT_SAMPLE_COUNT ? n : RESULT_SAMPLE_COUNT;
    for (int i = 0; i < limit; i++) {
        printf("[%d:重量=%d,价值=%.2f]", items[i].id, items[i].weight, items[i].value);
        if (i != limit - 1) printf(", ");
    }
    if (n > limit) printf(", ...");
    printf("\n");
}

static void printSelectedSample(const Item items[], int n, const KnapsackResult *result) {
    if (result->selectedCount == 0) {
        printf("  选择物品样例：无\n");
        return;
    }

    printf("  选择物品样例：");
    int limit = result->selectedCount < RESULT_SAMPLE_COUNT ? result->selectedCount : RESULT_SAMPLE_COUNT;
    for (int i = 0; i < limit; i++) {
        int id = result->selected[i];
        if (id >= 1 && id <= n) {
            const Item *item = &items[id - 1];
            printf("[%d:重量=%d,价值=%.2f]", item->id, item->weight, item->value);
        } else {
            printf("[%d]", id);
        }
        if (i != limit - 1) printf(", ");
    }
    if (result->selectedCount > limit) printf(", ...");
    printf("\n");
}

static void runOneAlgorithm(const char *name, void (*func)(const Item *, int, int, KnapsackResult *), const Item items[], int n, int capacity) {
    KnapsackResult result;
    double start = nowMs();
    func(items, n, capacity, &result);
    double end = nowMs();

    if (result.skipped) {
        printf("数据集 n=%d, C=%d | %-10s | 跳过 | 原因：%s\n", n, capacity, name, result.message);
    } else {
        printf("数据集 n=%d, C=%d | %-10s | 总价值=%12.2f | 总重量=%8d | 物品数=%6d | 时间=%10.3f ms\n",
               n, capacity, name, result.totalValue, result.totalWeight, result.selectedCount, end - start);
        printSelectedSample(items, n, &result);
    }

    freeKnapsackResult(&result);
}

static void runDataset(int n, int capacity) {
    Item *items = (Item *)malloc(sizeof(Item) * n);
    if (items == NULL) {
        printf("物品数组内存分配失败\n");
        exit(1);
    }

    generateItems(items, n);
    printDatasetSample(items, n, capacity);

    runOneAlgorithm("蛮力法", knapsackBruteforce, items, n, capacity);
    runOneAlgorithm("动态规划法", knapsackDynamicProgramming, items, n, capacity);
    runOneAlgorithm("贪心法", knapsackGreedy, items, n, capacity);
    runOneAlgorithm("回溯法", knapsackBacktracking, items, n, capacity);

    free(items);
}

int main(void) {
#ifdef _WIN32
    SetConsoleOutputCP(CP_UTF8);
#endif
    srand((unsigned int)time(NULL));

    printf("================ 0-1背包问题实验 ================\n");
    printf("顶层文件中固定写入的物品数量：");
    for (int i = 0; i < ITEM_COUNT_SIZE; i++) {
        printf("%d", ITEM_COUNTS[i]);
        if (i != ITEM_COUNT_SIZE - 1) printf(", ");
    }
    printf("\n");

    printf("顶层文件中固定写入的背包容量：");
    for (int i = 0; i < CAPACITY_SIZE; i++) {
        printf("%d", CAPACITIES[i]);
        if (i != CAPACITY_SIZE - 1) printf(", ");
    }
    printf("\n");
    printf("说明：物品重量随机为1~100，价值随机为100~1000并保留两位小数。\n");
    printf("说明：蛮力法、回溯法和大规模动态规划会按上限自动跳过，防止程序卡死或内存溢出。\n");

    for (int i = 0; i < ITEM_COUNT_SIZE; i++) {
        for (int j = 0; j < CAPACITY_SIZE; j++) {
            runDataset(ITEM_COUNTS[i], CAPACITIES[j]);
        }
    }

    return 0;
}
