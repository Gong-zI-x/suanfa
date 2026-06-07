static int compareByRatioDesc(const void *a, const void *b) {
    const Item *x = (const Item *)a;
    const Item *y = (const Item *)b;
    double rx = x->value / x->weight;
    double ry = y->value / y->weight;
    if (rx < ry) return 1;
    if (rx > ry) return -1;
    return x->id - y->id;
}

static void knapsackGreedy(const Item items[], int n, int capacity, KnapsackResult *result) {
    initKnapsackResult(result, n, "贪心法");

    Item *sorted = (Item *)malloc(sizeof(Item) * n);
    if (sorted == NULL) {
        result->skipped = 1;
        snprintf(result->message, sizeof(result->message), "贪心法内存分配失败");
        return;
    }

    memcpy(sorted, items, sizeof(Item) * n);
    qsort(sorted, n, sizeof(Item), compareByRatioDesc);

    int remaining = capacity;
    for (int i = 0; i < n; i++) {
        if (sorted[i].weight <= remaining) {
            result->selected[result->selectedCount++] = sorted[i].id;
            result->totalWeight += sorted[i].weight;
            result->totalValue += sorted[i].value;
            remaining -= sorted[i].weight;
        }
    }

    free(sorted);
}
