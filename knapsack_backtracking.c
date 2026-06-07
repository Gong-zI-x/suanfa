static Item *btItems = NULL;
static int btN = 0;
static int btCapacity = 0;
static double btBestValue = 0.0;
static int btBestWeight = 0;
static int *btCurrent = NULL;
static int *btBest = NULL;
static int btCurrentCount = 0;
static int btBestCount = 0;
static double *btSuffixValue = NULL;

static int compareByValueDesc(const void *a, const void *b) {
    const Item *x = (const Item *)a;
    const Item *y = (const Item *)b;
    if (x->value < y->value) return 1;
    if (x->value > y->value) return -1;
    return x->id - y->id;
}

static void backtrackSearch(int index, int currentWeight, double currentValue) {
    if (index == btN) {
        if (currentValue > btBestValue) {
            btBestValue = currentValue;
            btBestWeight = currentWeight;
            btBestCount = btCurrentCount;
            for (int i = 0; i < btCurrentCount; i++) {
                btBest[i] = btCurrent[i];
            }
        }
        return;
    }

    if (currentValue + btSuffixValue[index] <= btBestValue) {
        return;
    }

    if (currentWeight + btItems[index].weight <= btCapacity) {
        btCurrent[btCurrentCount++] = btItems[index].id;
        backtrackSearch(index + 1, currentWeight + btItems[index].weight, currentValue + btItems[index].value);
        btCurrentCount--;
    }

    backtrackSearch(index + 1, currentWeight, currentValue);
}

static void knapsackBacktracking(const Item items[], int n, int capacity, KnapsackResult *result) {
    initKnapsackResult(result, n, "回溯法");

    if (n > BACKTRACK_LIMIT) {
        result->skipped = 1;
        snprintf(result->message, sizeof(result->message), "n=%d 超过回溯法上限%d，搜索空间过大", n, BACKTRACK_LIMIT);
        return;
    }

    btItems = (Item *)malloc(sizeof(Item) * n);
    btCurrent = (int *)malloc(sizeof(int) * n);
    btBest = (int *)malloc(sizeof(int) * n);
    btSuffixValue = (double *)calloc(n + 1, sizeof(double));
    if (btItems == NULL || btCurrent == NULL || btBest == NULL || btSuffixValue == NULL) {
        free(btItems);
        free(btCurrent);
        free(btBest);
        free(btSuffixValue);
        result->skipped = 1;
        snprintf(result->message, sizeof(result->message), "回溯法内存分配失败");
        return;
    }

    memcpy(btItems, items, sizeof(Item) * n);
    qsort(btItems, n, sizeof(Item), compareByValueDesc);

    btN = n;
    btCapacity = capacity;
    btBestValue = 0.0;
    btBestWeight = 0;
    btCurrentCount = 0;
    btBestCount = 0;

    for (int i = n - 1; i >= 0; i--) {
        btSuffixValue[i] = btSuffixValue[i + 1] + btItems[i].value;
    }

    backtrackSearch(0, 0, 0.0);

    result->totalValue = btBestValue;
    result->totalWeight = btBestWeight;
    result->selectedCount = btBestCount;
    for (int i = 0; i < btBestCount; i++) {
        result->selected[i] = btBest[i];
    }

    free(btItems);
    free(btCurrent);
    free(btBest);
    free(btSuffixValue);
    btItems = NULL;
    btCurrent = NULL;
    btBest = NULL;
    btSuffixValue = NULL;
}
