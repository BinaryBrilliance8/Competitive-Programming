class Solution {
public:
    long long subArrayRanges(vector<int>& nums) {
        int n = nums.size();
        vector<int> left(n), right(n);
        stack<int> st;
        long long sumMin = 0, sumMax = 0;

        // Sum of subarray minimums
        for (int i = 0; i < n; i++) {
            while (!st.empty() && nums[st.top()] >= nums[i])
                st.pop();

            left[i] = st.empty() ? i + 1 : i - st.top();
            st.push(i);
        }

        while (!st.empty()) st.pop();

        for (int i = n - 1; i >= 0; i--) {
            while (!st.empty() && nums[st.top()] > nums[i])
                st.pop();

            right[i] = st.empty() ? n - i : st.top() - i;
            st.push(i);

            sumMin += 1LL * nums[i] * left[i] * right[i];
        }

        while (!st.empty()) st.pop();

        // Sum of subarray maximums: previous strictly greater
        for (int i = 0; i < n; i++) {
            while (!st.empty() && nums[st.top()] <= nums[i])
                st.pop();

            left[i] = st.empty() ? i + 1 : i - st.top();
            st.push(i);
        }

        while (!st.empty()) st.pop();

        // Next greater or equal
        for (int i = n - 1; i >= 0; i--) {
            while (!st.empty() && nums[st.top()] < nums[i])
                st.pop();

            right[i] = st.empty() ? n - i : st.top() - i;
            st.push(i);

            sumMax += 1LL * nums[i] * left[i] * right[i];
        }

        return sumMax - sumMin;
    }
};