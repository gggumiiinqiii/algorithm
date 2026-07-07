/**
 * @param {number[]} nums
 * @return {boolean}
 * 递增的三元子序列 怎么做?贪心
 */
var increasingTriplet = function (nums) {
  let n = nums.length;
  if (n < 3) return false;
  let mina = Infinity;
  let minb = Infinity;

  for (let i = 0; i < n; i++) {
    //最小a
    if (nums[i] <= mina) {
      mina = nums[i];
      //比a大的数
    } else if (nums[i] <= minb) {
      minb = nums[i];
      //比b打的数
    } else {
      return true;
    }
  }

  return false;
};
increasingTriplet([2, 1, 5, 0, 4, 6]);
