#include <bits/stdc++.h>

#ifdef _WIN32
#include <conio.h>
#include <windows.h>
#else
#include <termios.h>
#include <unistd.h>
#include <fcntl.h>
#endif


using namespace std;

const int W = 40;
const int H = 20;

enum Dir { UP, DOWN, LEFT, RIGHT };
enum Key { K_NONE, K_UP, K_DOWN, K_LEFT, K_RIGHT, K_QUIT };

struct Game {
    vector<vector<char>> grid;
    deque<pair<int,int>> snake;
    pair<int,int>        food;
    Dir     dir     = RIGHT;
    bool    over    = false;
    int     score   = 0;
    int     speedMs = 130;
    mt19937 rng{random_device{}()};
};

void placeFood(Game& g) {
    vector<pair<int,int>> empty;
    for(int y = 1; y < H - 1; ++y)
        for(int x = 1; x < W - 1; ++x) {
            bool occupied = false;
            for(auto& p : g.snake)
                if(p.first == x && p.second == y) { occupied = true; break;}
            if(!occupied) empty.push_back({x,y});
        }
    if(empty.empty()) { g.over = true; return;}
    uniform_int_distribution<size_t> dist(0, empty.size() - 1);
    g.food = empty[dist(g.rng)];
}

void initGame(Game& g) {
    g.grid.assign(H, vector<char>(W, ' '));
    g.snake.clear();
    int cx = W / 2, cy = H / 2;
    g.snake.push_back({cx, cy});
    g.snake.push_back({cx - 1, cy});
    g.snake.push_back({cx - 2, cy});
    g.dir       = RIGHT;
    g.over      = false;
    g.score     = 0;
    g.speedMs   = 130;
    placeFood(g);
}
void applyKey(Game& g, Key k) {
    switch (k) {
        case K_UP:    if (g.dir != DOWN)  g.dir = UP;    break;
        case K_DOWN:  if (g.dir != UP)    g.dir = DOWN;  break;
        case K_LEFT:  if (g.dir != RIGHT) g.dir = LEFT;  break;
        case K_RIGHT: if (g.dir != LEFT)  g.dir = RIGHT; break;
        default: break;
    }
}

void step(Game& g) {
    int hx = g.snake.front().first;
    int hy = g.snake.front().second;
    switch (g.dir) {
        case UP:    --hy; break;
        case DOWN:  ++hy; break;
        case LEFT:  --hx; break;
        case RIGHT: ++hx; break;
    }

    if (hx <= 0 || hx >= W - 1 || hy <= 0 || hy >= H - 1) {g.over = true; return; }
    bool eat = (hx == g.food.first && hy == g.food.second);

    size_t limit = g.snake.size() - (eat ? 0 : 1);
    for(size_t i = 0; i < limit; ++i) {
        if (g.snake[i].first == hx && g.snake[i].second == hy) {g.over = true; return; }
    }
    g.snake.push_front({hx,hy});
    if (eat) {
        g.score += 10;
        if (g.speedMs > 55) g.speedMs -= 4;
        placeFood(g);
    } else {
        g.snake.pop_back();
    }
}  

void render (Game& g) {
    for (auto& row : g.grid) fill(row.begin(),row.end(), ' ');

    for (int x = 0; x < W; ++x) { g.grid[0][x] = '#';g.grid[H - 1][x] = '#';}
    for (int y = 0; y < H; ++y) { g.grid[y][0] = '#';g.grid[y][W - 1] = '#';}

    g.grid[g.food.second][g.food.first] = '*';

    for (size_t i = 0; i < g.snake.size(); ++i) {
        int x = g.snake[i].first, y = g.snake[i].second;
        g.grid[y][x] = (i==0) ? '@' : 'o';
    }
    
    string out;
    out.reserve((W + 1) * H + 80);
    out += "\x1b[H";
    for(int y = 0; y < H; ++y) {
        for(int x = 0; x < W; ++x) {
            out += g.grid[y][x];
        }
        out += '\n';
    }
    out +=  "Score:" + to_string(g.score) +
            "   Len:" + to_string(g.snake.size()) +
            "   [WASD/ARROWS] Move   [Q] Quit\x1b[K\n";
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
    cout << "\x1b[2J\x1b[?25l";

    Game g;
    initGame(g);

    bool quit = false;
    while (!quit && !g.over) {
        Key k;
        while ((k = readKey()) !=  K_NONE) {
            if (k == K_QUIT) {quit = true;break;}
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