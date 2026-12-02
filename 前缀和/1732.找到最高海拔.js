/**
 * @param {number[]} gain
 * @return {number}
 */
var largestAltitude = function (gain) {
  let n = gain.length;
  let pre = new Array(n + 1).fill(0);
  let sum = 0;

  for (let i = 0; i < n; i++) {
    sum += gain[i];
    pre[i + 1] = sum;
  }

  return Math.max(...pre);
};
largestAltitude([-4, -3, -2, -1, 4, 3, 2]);
