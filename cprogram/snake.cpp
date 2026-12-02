/*
 * 贪吃蛇 Snake —— 纯控制台版（Windows / MinGW / Dev-C++ 均可直接编译）
 *
 * 编译：g++ snake.cpp -o snake.exe
 * 运行：双击 snake.exe，或在命令行里执行 ./snake.exe
 *
 * 画面全部使用 ASCII 字符，不涉及中文输出，因此不会出现控制台乱码。
 * 代码注释是中文，注释乱码不会影响编译和运行。
 */

#include <iostream>
#include <deque>
#include <vector>
#include <string>
#include <sstream>
#include <iomanip>
#include <cstdlib>
#include <ctime>
#include <cctype>
#include <conio.h>      // kbhit() / getch()：非阻塞读键盘
#include <windows.h>    // Sleep() / 光标定位 / 隐藏光标
using namespace std;

/* -------------------- 一、常量与数据结构 -------------------- */

const int W = 28;                 // 地图宽（逻辑格子数）
const int H = 18;                 // 地图高（逻辑格子数）
const int CELL = 2;               // 每个格子画 2 个字符宽，看起来更接近正方形
const int INNER_W = W * CELL;     // 地图内部宽度
const int FRAME_W = INNER_W + 4;  // 加上左右各 2 个字符的边框

struct Point {
    int x, y;
    bool operator==(const Point& o) const { return x == o.x && y == o.y; }
};

/*
 * 蛇身用 deque（双端队列）保存，约定：队首 = 蛇头，队尾 = 蛇尾。
 * 每走一步只需要：push_front(新头) + pop_back(旧尾)，两头都是 O(1)。
 * 这是这题最自然的数据结构，比数组搬移简单得多。
 */
deque<Point> snake;
Point food;
int dx = 1, dy = 0;              // 当前前进方向，初始向右
int score = 0, level = 1;
bool paused = false;             // 暂停
bool over = false;                // 本局是否结束
bool win = false;                 // 是否通关（蛇占满全图）
bool exitFlag = false;            // 是否退出整个程序

/* -------------------- 二、控制台小工具 -------------------- */

// 把光标移到 (x, y)。配合「整屏一次性重绘」，比 system("cls") 稳定、不闪烁
void gotoxy(int x, int y) {
    COORD pos;
    pos.X = (SHORT)x;
    pos.Y = (SHORT)y;
    SetConsoleCursorPosition(GetStdHandle(STD_OUTPUT_HANDLE), pos);
}

// 隐藏光标，否则重绘时会看到一个闪烁的光标在乱跑
void hideCursor() {
    CONSOLE_CURSOR_INFO ci;
    ci.dwSize = 1;
    ci.bVisible = FALSE;
    SetConsoleCursorInfo(GetStdHandle(STD_OUTPUT_HANDLE), &ci);
}

// 退出前把光标还回来，免得控制台一直没光标
void showCursor() {
    CONSOLE_CURSOR_INFO ci;
    ci.dwSize = 1;
    ci.bVisible = TRUE;
    SetConsoleCursorInfo(GetStdHandle(STD_OUTPUT_HANDLE), &ci);
}

// 把一行补空格到固定宽度。每帧行长一致，才能把上一帧完整盖住、不留残影
string pad(const string& s) {
    if ((int)s.size() >= FRAME_W) return s.substr(0, FRAME_W);
    return s + string(FRAME_W - s.size(), ' ');
}

/* -------------------- 三、游戏逻辑 -------------------- */

// 重新随机放一个食物。做法：先收集所有空格子，再随机挑一个。
// 好处是绝对均匀、且永远不会像「随机重试」那样卡在死循环里。
// 返回 false 表示已经没有空格子（蛇占满全图 = 通关）。
bool spawnFood() {
    vector<Point> empty;
    for (int y = 0; y < H; ++y) {
        for (int x = 0; x < W; ++x) {
            Point p; p.x = x; p.y = y;
            bool occupied = false;
            for (size_t i = 0; i < snake.size(); ++i) {
                if (snake[i] == p) { occupied = true; break; }
            }
            if (!occupied) empty.push_back(p);
        }
    }
    if (empty.empty()) return false;
    food = empty[rand() % empty.size()];
    return true;
}

// 开新的一局：蛇放在地图中间，长度 4，头朝右
void reset() {
    snake.clear();
    int sy = H / 2;
    for (int i = 0; i < 4; ++i) {
        Point p; p.x = W / 2 - i; p.y = sy;
        snake.push_back(p);
    }
    dx = 1; dy = 0;
    score = 0; level = 1;
    paused = false; over = false; win = false;
    spawnFood();
}

// 当前等级对应的每步延时（毫秒），等级越高越快，但设个下限免得快到没法玩
int delayMs() {
    int d = 150 - (level - 1) * 12;
    return d < 45 ? 45 : d;
}

// 走一步。这是整个游戏最核心的函数
void update() {
    Point head = snake.front();
    Point nh;                       // next head，下一个蛇头位置
    nh.x = head.x + dx;
    nh.y = head.y + dy;

    // 1) 撞墙：游戏结束
    if (nh.x < 0 || nh.x >= W || nh.y < 0 || nh.y >= H) {
        over = true;
        return;
    }

    bool eating = (nh == food);

    /*
     * 2) 撞到自己：注意一个容易踩的坑。
     * 如果这一步没吃到食物，蛇尾会同时移走，所以「撞到当前尾巴」
     * 其实是安全的。因此检查碰撞时，不吃食物的情况下要跳过最后一节。
     */
    size_t limit = eating ? snake.size() : snake.size() - 1;
    for (size_t i = 1; i < limit; ++i) {
        if (snake[i] == nh) { over = true; return; }
    }

    // 3) 移动：加新头；没吃到食物就去掉旧尾（长度不变）
    snake.push_front(nh);
    if (!eating) {
        snake.pop_back();
        return;
    }

    // 4) 吃到食物：加分、升级、再放一个食物
    score += 10;
    level = 1 + score / 50;         // 每 50 分（5 个食物）升一级
    if (!spawnFood()) {             // 没地方放了 → 通关
        win = true;
        over = true;
    }
}

/* -------------------- 四、键盘输入 -------------------- */

// 设置方向，但禁止 180° 直接掉头（否则会一头撞进自己身体）
void setDir(int nx, int ny) {
    if (dx == -nx && dy == -ny) return;
    dx = nx; dy = ny;
}

void handleKey(int c) {
    // Windows 下方向键会先返回一个 0 或 224，第二次才是真正的键码
    if (c == 0 || c == 224) {
        int c2 = getch();
        if (c2 == 72) setDir(0, -1);   // ↑
        else if (c2 == 80) setDir(0, 1);   // ↓
        else if (c2 == 75) setDir(-1, 0);  // ←
        else if (c2 == 77) setDir(1, 0);   // →
        return;
    }

    c = tolower(c);
    if (c == 'w') setDir(0, -1);
    else if (c == 's') setDir(0, 1);
    else if (c == 'a') setDir(-1, 0);
    else if (c == 'd') setDir(1, 0);
    else if (c == 'p') paused = !paused;      // 暂停 / 继续
    else if (c == 'q' || c == 27) {            // Q 或 ESC 退出
        over = true;
        exitFlag = true;
    }
}

/* -------------------- 五、画面绘制 -------------------- */

// 把整屏内容拼成一个大字符串，再一次性输出到 (0,0)。
// 这样每帧只有一次光标跳转，几乎看不到闪烁。
void draw() {
    vector<string> grid(H, string(INNER_W, ' '));

    // 先画食物
    grid[food.y].replace(food.x * CELL, CELL, string(CELL, '*'));
    // 再画蛇（后画，保证蛇头能盖住食物位置）
    for (size_t i = 0; i < snake.size(); ++i) {
        char ch = (i == 0) ? '@' : 'o';
        grid[snake[i].y].replace(snake[i].x * CELL, CELL, string(CELL, ch));
    }

    ostringstream os;
    ostringstream info;
    info << "  SNAKE  | Score: " << setw(4) << setfill('0') << score
         << " | Level: " << level << " | Len: " << snake.size()
         << (paused ? "  [PAUSED]" : "");
    os << pad(info.str()) << "\n";
    os << string(FRAME_W, '#') << "\n";
    for (int y = 0; y < H; ++y) os << pad("##" + grid[y] + "##") << "\n";
    os << string(FRAME_W, '#') << "\n";
    os << pad("  *:food  @:head  o:body  |  WASD/Arrows  P:pause  Q:quit") << "\n";

    gotoxy(0, 0);
    cout << os.str() << flush;
}

// 开始菜单，按任意键开局
void showMenu() {
    system("cls");
    gotoxy(0, 0);
    cout << pad("  ==================== SNAKE ====================") << "\n";
    cout << pad("") << "\n";
    cout << pad("  Eat the food (*), grow as long as you can.") << "\n";
    cout << pad("  Do NOT hit the wall (#) or your own body (o).") << "\n";
    cout << pad("") << "\n";
    cout << pad("  Move   : W A S D   or   Arrow keys") << "\n";
    cout << pad("  Pause  : P          Quit : Q / ESC") << "\n";
    cout << pad("  Speed increases every 5 foods.") << "\n";
    cout << pad("") << "\n";
    cout << pad("  Press any key to START, Q to QUIT.") << "\n" << flush;

    int c = getch();
    if (tolower(c) == 'q' || c == 27) exitFlag = true;
}

// 本局结束后，在画面下方补两行提示，然后等玩家按 R 或 Q
void drawEnd() {
    ostringstream os;
    os << pad(win ? "  >>> YOU WIN! ALL BOARD FILLED <<<"
                  : "  >>> GAME OVER <<<") << "\n";
    ostringstream s;
    s << "  Final score: " << score << "   Press R to restart, Q to quit.";
    os << pad(s.str()) << "\n";
    gotoxy(0, 22);
    cout << os.str() << flush;
}

/* -------------------- 六、主循环 -------------------- */

int main() {
    srand((unsigned)time(NULL));
    hideCursor();
    SetConsoleTitle("Snake Game");

    // 外层循环 = 一局接一局；内层循环 = 一局里的每一帧
    while (!exitFlag) {
        showMenu();
        if (exitFlag) break;

        reset();
        system("cls");

        while (!over) {
            // kbhit() 不阻塞：有键才读，没键就继续跑，游戏不会卡住等你输入
            if (kbhit()) handleKey(getch());
            if (!paused) update();
            draw();
            Sleep(delayMs());
        }

        drawEnd();
        while (true) {
            int c = getch();               // 这里改成阻塞读，等玩家决定
            if (tolower(c) == 'r') break;
            if (tolower(c) == 'q' || c == 27) { exitFlag = true; break; }
        }
    }

    showCursor();
    gotoxy(0, 24);
    cout << "  Bye! Thanks for playing." << endl;
    return 0;
}
