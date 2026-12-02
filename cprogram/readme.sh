gcc add.c   -o add.exe     -finput-charset=UTF-8 -fexec-charset=GBK
g++ add.cpp -o add_cpp.exe -finput-charset=UTF-8 -fexec-charset=GBK
# 贪吃蛇：画面是纯 ASCII，不需要转码参数
g++ snake.cpp -o snake.exe