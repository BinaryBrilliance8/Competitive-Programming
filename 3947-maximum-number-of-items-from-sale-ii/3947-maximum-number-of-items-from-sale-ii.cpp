class Solution {
public:
    int maximumSaleItems(vector<vector<int>>& items, int budget) {
        int n = items.size();

        // 1. Count frequencies of each factor (1 <= factor_i <= n)
        vector<int> cnt(n + 1, 0);
        long long minPrice = LLONG_MAX;
        for (const auto& item : items) {
            cnt[item[0]]++;
            minPrice = min(minPrice, (long long)item[1]);
        }

        // 2. Count how many items have a factor divisible by f
        vector<int> mult(n + 1, 0);
        for (int f = 1; f <= n; ++f) {
            if (cnt[f] == 0) continue;
            for (int m = f; m <= n; m += f) {
                mult[f] += cnt[m];
            }
        }

        // 3. Sort items by price ascending
        sort(items.begin(), items.end(), [](const vector<int>& a, const vector<int>& b) {
            return a[1] < b[1];
        });

        // 4. Greedily buy 2-for-1 copies while price <= 2 * minPrice
        long long remBudget = budget;
        long long totalItems = 0;

        for (const auto& item : items) {
            int factor = item[0];
            long long price = item[1];

            if (price > 2 * minPrice || remBudget < price) {
                break;
            }

            long long maxFreebies = mult[factor] - 1;
            if (maxFreebies <= 0) continue;

            long long canBuy = min(maxFreebies, remBudget / price);
            totalItems += canBuy * 2;
            remBudget -= canBuy * price;
        }

        // 5. Spend remaining budget on the globally cheapest item (1-for-1)
        totalItems += remBudget / minPrice;

        return (int)totalItems;
    }
};