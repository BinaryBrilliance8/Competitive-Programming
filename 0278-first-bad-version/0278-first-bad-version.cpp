// The API isBadVersion is defined for you.
// bool isBadVersion(int version);

class Solution {
public:
    int firstBadVersion(int n) {
        int left = 1;
        int right = n;
        
        while (left < right) {
            int mid = left + (right - left) / 2;
            if (isBadVersion(mid)) {
                right = mid;       // First bad version is at mid or to the left
            } else {
                left = mid + 1;    // First bad version is strictly to the right
            }
        }
        
        return left;
    }
};