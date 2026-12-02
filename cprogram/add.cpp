#include <iostream>
#include <cstdlib>  // 为了用 system()
using namespace std;

int main() {
    // 定义两个变量，用来存数字
    int a, b;

    // 提示用户输入
    cout << "请输入第一个数字：";
    cin >> a;  // 读取你输入的数字

    cout << "请输入第二个数字：";
    cin >> b;  // 读取第二个数字

    // 计算并输出结果
    cout << "它们的和是：" << a + b << endl;

    // 双击运行时，程序一结束窗口就会关闭；加这一行让窗口停住等你按任意键
    system("pause");

    return 0;
}
