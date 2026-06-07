static void knapsackDynamicProgramming(const Item items[], int n, int capacity, KnapsackResult *result) {
    initKnapsackResult(result, n, "动态规划法");

    long long cellCount = (long long)(n + 1) * (capacity + 1);
    if (cellCount > DP_CELL_LIMIT) {
        result->skipped = 1;
        snprintf(result->message, sizeof(result->message), "DP表规模=%lld，超过上限%lld，内存占用过大", cellCount, (long long)DP_CELL_LIMIT);
        return;
    }

    double *dp = (double *)calloc((n + 1) * (capacity + 1), sizeof(double));
    unsigned char *take = (unsigned char *)calloc((n + 1) * (capacity + 1), sizeof(unsigned char));
    if (dp == NULL || take == NULL) {
        free(dp);
        free(take);
        result->skipped = 1;
        snprintf(result->message, sizeof(result->message), "动态规划内存分配失败");
        return;
    }

    for (int i = 1; i <= n; i++) {
        int weight = items[i - 1].weight;
        double value = items[i - 1].value;
        for (int c = 0; c <= capacity; c++) {
            double notTake = dp[(i - 1) * (capacity + 1) + c];
            double best = notTake;
            if (weight <= c) {
                double takeValue = dp[(i - 1) * (capacity + 1) + c - weight] + value;
                if (takeValue > best) {
                    best = takeValue;
                    take[i * (capacity + 1) + c] = 1;
                }
            }
            dp[i * (capacity + 1) + c] = best;
        }
    }

    int c = capacity;
    for (int i = n; i >= 1; i--) {
        if (take[i * (capacity + 1) + c]) {
            result->selected[result->selectedCount++] = items[i - 1].id;
            result->totalWeight += items[i - 1].weight;
            c -= items[i - 1].weight;
        }
    }
    result->totalValue = dp[n * (capacity + 1) + capacity];

    free(dp);
    free(take);
}
