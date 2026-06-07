static void knapsackBruteforce(const Item items[], int n, int capacity, KnapsackResult *result) {
    initKnapsackResult(result, n, "蛮力法");

    if (n > BRUTE_FORCE_LIMIT) {
        result->skipped = 1;
        snprintf(result->message, sizeof(result->message), "n=%d 超过蛮力法上限%d，2^n 枚举不可行", n, BRUTE_FORCE_LIMIT);
        return;
    }

    long long totalStates = 1LL << n;
    for (long long mask = 0; mask < totalStates; mask++) {
        int totalWeight = 0;
        double totalValue = 0.0;

        for (int i = 0; i < n; i++) {
            if ((mask >> i) & 1LL) {
                totalWeight += items[i].weight;
                totalValue += items[i].value;
            }
        }

        if (totalWeight <= capacity && totalValue > result->totalValue) {
            result->totalWeight = totalWeight;
            result->totalValue = totalValue;
            result->selectedCount = 0;
            for (int i = 0; i < n; i++) {
                if ((mask >> i) & 1LL) {
                    result->selected[result->selectedCount++] = items[i].id;
                }
            }
        }
    }
}
