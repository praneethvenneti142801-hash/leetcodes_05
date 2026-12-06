class Solution {
public:
    int divide(int dividend, int divisor) {
        bool negative = (dividend < 0) != (divisor < 0);

        long long remaining = dividend;
        long long chunk = divisor;

        if (remaining < 0) remaining = -remaining;
        if (chunk < 0) chunk = -chunk;

        long long quotient = 0;

        while (remaining >= chunk) {
            long long value = chunk;
            long long count = 1;

            while (value <= remaining - value) {
                value += value;
                count += count;
            }

            remaining -= value;
            quotient += count;
        }

        if (negative) {
            if (quotient >= (1LL << 31)) return INT_MIN;
            return -static_cast<int>(quotient);
        }

        if (quotient > INT_MAX) return INT_MAX;
        return static_cast<int>(quotient);
    }
};