
#include <stdlib.h>

int* arrayChange(int* nums, int numsSize,
                 int** operations, int operationsSize,
                 int* operationsColSize, int* returnSize) {

    int maxVal = 1000000;

    // Store the index of each number
    int* pos = (int*)malloc((maxVal + 1) * sizeof(int));

    for (int i = 0; i <= maxVal; i++) {
        pos[i] = -1;
    }

    for (int i = 0; i < numsSize; i++) {
        pos[nums[i]] = i;
    }

    // Apply operations
    for (int i = 0; i < operationsSize; i++) {
        int oldVal = operations[i][0];
        int newVal = operations[i][1];

        int index = pos[oldVal];

        nums[index] = newVal;

        pos[oldVal] = -1;
        pos[newVal] = index;
    }

    free(pos);

    *returnSize = numsSize;
    return nums;
}
