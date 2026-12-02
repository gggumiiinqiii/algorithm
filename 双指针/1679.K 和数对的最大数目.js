/**
 * @param {number[]} nums
 * @param {number} k
 * @return {number}
 */
var maxOperations = function (nums, k) {
  let n = nums.length;
  let left = 0;
  let right = n - 1;
  let count = 0;
  nums = nums.sort((a, b) => a - b);
  console.log(nums, k);
  while (left < right) {
    if (nums[left] + nums[right] == k) {
      left++;
      right--;
      count++;
      continue;
    } else if (nums[left] + nums[right] < k) {
      left++;
      continue;
    } else if (nums[left] + nums[right] > k) {
      right--;
      continue;
    }
  }
  console.log(count);
  return count;
};
maxOperations([1, 2, 3, 4], 5);
maxOperations([3, 1, 3, 4, 3], 6);
maxOperations([4, 4, 1, 3, 1, 3, 2, 2, 5, 5, 1, 5, 2, 1, 2, 3, 5, 4], 2);
