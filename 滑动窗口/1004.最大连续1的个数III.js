/**
 * @param {number[]} nums
 * @param {number} k
 * @return {number}
 */
var longestOnes = function (nums, k) {
  let left = 0;
  let zeroCount = 0;
  let maxLength = 0;

  for (let right = 0; right < nums.length; right++) {
    // 1. 把 nums[right] 纳入窗口，更新 zeroCount
    if (nums[right] == 0) {
      zeroCount++;
    }
    // 2. while (窗口内 0 的个数 > k) {
    //      nums[left] 移出窗口，更新 zeroCount
    //      left++
    //    }
    while (zeroCount > k) {
      if (nums[left] == 0) {
        zeroCount--;
      }
      left++;
    }
    // 3. 更新 maxLength
    maxLength = Math.max(maxLength, right - left + 1);
  }

  return maxLength;
};
console.log(longestOnes([1, 1, 1, 0, 0, 0, 1, 1, 1, 1, 0], 2));
console.log(
  longestOnes([0, 0, 1, 1, 0, 0, 1, 1, 1, 0, 1, 1, 0, 0, 0, 1, 1, 1, 1], 3),
);
