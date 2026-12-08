
#include <stdlib.h>
#include <limits.h>

int minimumAverageDifference(int* nums, int numsSize) {
    long long total = 0;
    long long prefixSum = 0;
    long long minDiff = LLONG_MAX;
    int answer = 0;

    // Calculate total sum
    for (int i = 0; i < numsSize; i++) {
        total += nums[i];
    }

    // Calculate average differences
    for (int i = 0; i < numsSize; i++) {
        prefixSum += nums[i];

        long long leftAvg = prefixSum / (i + 1);

        int rightCount = numsSize - i - 1;
        long long rightAvg = 0;

        if (rightCount > 0) {
            rightAvg = (total - prefixSum) / rightCount;
        }

        long long diff = llabs(leftAvg - rightAvg);

        if (diff < minDiff) {
            minDiff = diff;
            answer = i;
        }
    }

    return answer;
}
