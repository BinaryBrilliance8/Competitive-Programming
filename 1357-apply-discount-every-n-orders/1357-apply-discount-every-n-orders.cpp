class Cashier {
private:
    int n;
    int discount;
    int customerCount = 0;
    int priceMap[201] = {};

public:
    Cashier(int n, int discount, vector<int>& products, vector<int>& prices)
        : n(n), discount(discount) {
        for (size_t i = 0; i < products.size(); ++i) {
            priceMap[products[i]] = prices[i];
        }
    }

    double getBill(vector<int> product, vector<int> amount) {
        long long subtotal = 0;
        for (size_t i = 0; i < product.size(); ++i) {
            subtotal += 1LL * priceMap[product[i]] * amount[i];
        }

        if (++customerCount == n) {
            customerCount = 0;
            return subtotal * (100 - discount) / 100.0;
        }
        return static_cast<double>(subtotal);
    }
};