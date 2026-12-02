/**
 * @param {number[]} height
 * @return {number}
 */
var maxArea = function (height) {
  let n = height.length;
  let left = 0;
  let right = n - 1;
  let nowResult = 0;
  let result = 0;
  while (left < right) {
    nowResult = Math.min(height[left], height[right]) * (right - left);
    result = Math.max(result, nowResult);
    if (height[left] < height[right]) {
      left++;
    } else {
      right--;
    }
  }
  return result;
};
module.exports = maxArea;
