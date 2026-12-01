/**
 * 贪吃蛇 (Snake) —— C++ 控制台字符版
 * 核心：用二维列表 vector<vector<char>> 作为画布，每个元素是一个要显示的字符
 *
 * 编译：
 *   Linux / macOS : g++ snake.cpp -o snake -std=c++17
 *   Windows(MinGW): g++ snake.cpp -o snake.exe -std=c++17
 *
 * 运行：./snake   或   snake.exe
 *
 * 操作：W/A/S/D 或 方向键 移动，Q 退出
 */

#include <iostream>
#include <vector>
#include <deque>
#include <string>
#include <algorithm>
#include <thread>
#include <chrono>
#include <random>
#include <cctype>

#ifdef _WIN32
#include <conio.h>
#include <windows.h>
#else
#include <termios.h>
#include <unistd.h>
#include <fcntl.h>
#endif

using namespace std;

// ===================== 常量 =====================
const int W = 40;   // 画布宽度（列数，含左右边框）
const int H = 20;   // 画布高度（行数，含上下边框）

enum Dir { UP, DOWN, LEFT, RIGHT };
enum Key { K_NONE, K_UP, K_DOWN, K_LEFT, K_RIGHT, K_QUIT };

// ===================== 游戏状态 =====================
struct Game {
    vector<vector<char>> grid;    // 二维字符列表：画布 grid[y][x]
    deque<pair<int,int>> snake;   // 蛇身坐标 (x,y)，front 是蛇头
    pair<int,int>        food;    // 食物坐标
    Dir   dir     = RIGHT;        // 当前方向
    bool  over    = false;        // 是否结束
    int   score   = 0;            // 分数
    int   speedMs = 130;          // 每帧间隔（毫秒），越小越快
    mt19937 rng{random_device{}()};
};

// ===================== 食物生成 =====================
void placeFood(Game& g) {
    // 收集所有空格子，从中随机挑一个，保证食物不会刷在蛇身上
    vector<pair<int,int>> empty;
    for (int y = 1; y < H - 1; ++y)
        for (int x = 1; x < W - 1; ++x) {
            bool occupied = false;
            for (auto& p : g.snake)
                if (p.first == x && p.second == y) { occupied = true; break; }
            if (!occupied) empty.push_back({x, y});
        }
    if (empty.empty()) { g.over = true; return; }  // 蛇占满全屏 => 通关
    uniform_int_distribution<size_t> dist(0, empty.size() - 1);
    g.food = empty[dist(g.rng)];
}

// ===================== 初始化 =====================
void initGame(Game& g) {
    g.grid.assign(H, vector<char>(W, ' '));  // 二维列表：H 行 W 列，全填空格
    g.snake.clear();
    int cx = W / 2, cy = H / 2;
    g.snake.push_back({cx,     cy});  // 头
    g.snake.push_back({cx - 1, cy});  // 身
    g.snake.push_back({cx - 2, cy});  // 尾
    g.dir     = RIGHT;
    g.over    = false;
    g.score   = 0;
    g.speedMs = 130;
    placeFood(g);
}

// ===================== 按键 -> 方向 =====================
void applyKey(Game& g, Key k) {
    switch (k) {
        case K_UP:    if (g.dir != DOWN)  g.dir = UP;    break;
        case K_DOWN:  if (g.dir != UP)    g.dir = DOWN;  break;
        case K_LEFT:  if (g.dir != RIGHT) g.dir = LEFT;  break;
        case K_RIGHT: if (g.dir != LEFT)  g.dir = RIGHT; break;
        default: break;
    }
}

// ===================== 前进一帧 =====================
void step(Game& g) {
    int hx = g.snake.front().first;
    int hy = g.snake.front().second;
    switch (g.dir) {
        case UP:    --hy; break;
        case DOWN:  ++hy; break;
        case LEFT:  --hx; break;
        case RIGHT: ++hx; break;
    }

    // 1) 撞墙判定（边框内缩 1 格）
    if (hx <= 0 || hx >= W - 1 || hy <= 0 || hy >= H - 1) { g.over = true; return; }

    // 2) 是否吃到食物
    bool eat = (hx == g.food.first && hy == g.food.second);

    // 3) 撞自己判定：若本帧不吃食物，尾巴会移走，所以尾节点不算障碍
    size_t limit = g.snake.size() - (eat ? 0 : 1);
    for (size_t i = 0; i < limit; ++i)
        if (g.snake[i].first == hx && g.snake[i].second == hy) { g.over = true; return; }

    // 4) 移动
    g.snake.push_front({hx, hy});
    if (eat) {
        g.score += 10;
        if (g.speedMs > 55) g.speedMs -= 4;   // 吃一个加速一点
        placeFood(g);
    } else {
        g.snake.pop_back();
    }
}

// ===================== 渲染（把状态写进二维列表再输出）=====================
void render(Game& g) {
    // (1) 先把二维列表清空
    for (auto& row : g.grid) fill(row.begin(), row.end(), ' ');

    // (2) 画边框
    for (int x = 0; x < W; ++x) { g.grid[0][x] = '#'; g.grid[H - 1][x] = '#'; }
    for (int y = 0; y < H; ++y) { g.grid[y][0] = '#'; g.grid[y][W - 1] = '#'; }

    // (3) 放食物
    g.grid[g.food.second][g.food.first] = '*';

    // (4) 放蛇（头 '@'，身 'o'）
    for (size_t i = 0; i < g.snake.size(); ++i) {
        int x = g.snake[i].first, y = g.snake[i].second;
        g.grid[y][x] = (i == 0) ? '@' : 'o';
    }

    // (5) 一次性拼字符串输出，避免逐字符打印造成的闪烁
    string out;
    out.reserve((W + 1) * H + 80);
    out += "\x1b[H";                       // ANSI：光标移到左上角，实现"原地重绘"
    for (int y = 0; y < H; ++y) {
        for (int x = 0; x < W; ++x) out += g.grid[y][x];
        out += '\n';
    }
    out += "Score: " + to_string(g.score) +
           "   Len: " + to_string(g.snake.size()) +
           "   [WASD/Arrows] Move   [Q] Quit\x1b[K\n";  // \x1b[K 擦除行尾残留
    cout << out;
    cout.flush();
}

// ===================== 非阻塞按键读取 =====================
#ifdef _WIN32
// ---- Windows ----
Key readKey() {
    if (!_kbhit()) return K_NONE;
    int c = _getch();
    if (c == 0 || c == 224) {          // 方向键前缀
        int c2 = _getch();
        switch (c2) {
            case 72: return K_UP;
            case 80: return K_DOWN;
            case 75: return K_LEFT;
            case 77: return K_RIGHT;
            default: return K_NONE;
        }
    }
    switch (tolower(static_cast<unsigned char>(c))) {
        case 'w': return K_UP;
        case 's': return K_DOWN;
        case 'a': return K_LEFT;
        case 'd': return K_RIGHT;
        case 'q': return K_QUIT;
        default:  return K_NONE;
    }
}
#else
// ---- Linux / macOS ----
static struct termios g_oldTerm;
static bool g_rawMode = false;

void enableRawMode() {                       // 关闭行缓冲和回显，实现"按键即响应"
    if (g_rawMode) return;
    tcgetattr(STDIN_FILENO, &g_oldTerm);
    struct termios raw = g_oldTerm;
    raw.c_lflag &= ~(ICANON | ECHO);
    raw.c_cc[VMIN]  = 0;                     // 非阻塞
    raw.c_cc[VTIME] = 0;
    tcsetattr(STDIN_FILENO, TCSANOW, &raw);
    g_rawMode = true;
}
void disableRawMode() {
    if (!g_rawMode) return;
    tcsetattr(STDIN_FILENO, TCSANOW, &g_oldTerm);
    g_rawMode = false;
}

Key readKey() {
    unsigned char c;
    if (read(STDIN_FILENO, &c, 1) != 1) return K_NONE;
    if (c == 0x1b) {                         // ESC 开头的转义序列（方向键）
        unsigned char s0, s1;
        if (read(STDIN_FILENO, &s0, 1) != 1) return K_NONE;
        if (read(STDIN_FILENO, &s1, 1) != 1) return K_NONE;
        if (s0 == '[') {
            switch (s1) {
                case 'A': return K_UP;
                case 'B': return K_DOWN;
                case 'C': return K_RIGHT;
                case 'D': return K_LEFT;
            }
        }
        return K_NONE;
    }
    switch (tolower(c)) {
        case 'w': return K_UP;
        case 's': return K_DOWN;
        case 'a': return K_LEFT;
        case 'd': return K_RIGHT;
        case 'q': return K_QUIT;
        default:  return K_NONE;
    }
}
#endif

// ===================== 主函数 =====================
int main() {
#ifdef _WIN32
    // 打开 Windows 控制台的 ANSI 转义序列支持
    HANDLE hOut = GetStdHandle(STD_OUTPUT_HANDLE);
    DWORD mode = 0;
    GetConsoleMode(hOut, &mode);
    SetConsoleMode(hOut, mode | ENABLE_VIRTUAL_TERMINAL_PROCESSING);
#else
    enableRawMode();
#endif

    cout << "\x1b[2J\x1b[?25l";   // 清屏 + 隐藏光标

    Game g;
    initGame(g);

    bool quit = false;
    while (!quit && !g.over) {
        // 先消化掉所有待处理按键
        Key k;
        while ((k = readKey()) != K_NONE) {
            if (k == K_QUIT) { quit = true; break; }
            applyKey(g, k);
        }
        if (quit) break;

        step(g);      // 逻辑推进
        render(g);    // 重绘

        // 帧间隔内继续轮询按键，保证操作跟手
        int waited = 0;
        while (waited < g.speedMs && !quit && !g.over) {
            Key k2 = readKey();
            if (k2 == K_QUIT) quit = true;
            else if (k2 != K_NONE) applyKey(g, k2);
            this_thread::sleep_for(chrono::milliseconds(5));
            waited += 5;
        }
    }

    render(g);
    if (g.over) {
        cout << "\n=== GAME OVER ===   Final Score: " << g.score
             << "   Length: " << g.snake.size() << "\n";
    } else {
        cout << "\nBye!\n";
    }

    cout << "\x1b[?25h";          // 恢复光标
#ifndef _WIN32
    disableRawMode();             // 恢复终端模式
#endif
    return 0;
}