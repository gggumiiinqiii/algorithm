/**
 * @param {character[]} chars
 * @return {number}
 * 压缩成a2b2c3
 */
/**
 * @param {character[]} chars
 * @return {number}
 */
var compress = function (chars) {
  let write = 0;
  let read = 0;
  const n = chars.length;
  let s = "";
  while (read < n) {
    // 1. 记录当前字符
    let currentChar = chars[read];
    let count = 0;

    // 2. 统计连续相同字符的个数
    while (read < n && chars[read] === currentChar) {
      read++;
      count++;
    }

    // 3. 将字符写入数组
    chars[write++] = currentChar;

    // 4. 如果个数大于1，将数字按位写入数组
    if (count > 1) {
      // 将数字转为字符串，逐个字符写入（处理 >= 10 的情况）
      const countStr = count.toString();
      s += currentChar + countStr;
      for (let i = 0; i < countStr.length; i++) {
        chars[write++] = countStr[i];
      }
    } else {
      s += currentChar;
    }
  }
  console.log(s);
  return write;
};
compress(["a", "a", "b", "b", "c", "c", "c"]);
