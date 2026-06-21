#if defined(__has_include)
#  if __has_include(<graphics.h>)
#    define HAS_BGI 1
#  endif
#endif

#include <cstdlib>
#include <ctime>
#include <cmath>
#include <iostream>

#ifdef HAS_BGI
#include <graphics.h>
#include <conio.h>
#else

#include <chrono>
#include <thread>
static int g_bkColor = 0;
static int g_maxX = 640, g_maxY = 480;
inline void initgraph(int* /*gd*/, int* /*gm*/, const char* /*path*/) {
    std::cout << "[graphics] инициализация графического режима "
        << g_maxX << "x" << g_maxY << " (эмуляция)\n";
}
inline void closegraph() { std::cout << "[graphics] графический режим закрыт\n"; }
inline int  detectgraph(int* gd, int* gm) { *gd = 0; *gm = 0; return 0; }
inline void setbkcolor(int c) { g_bkColor = c; }
inline int  getbkcolor() { return g_bkColor; }
inline void setcolor(int /*c*/) {}
inline void setfillstyle(int /*style*/, int /*color*/) {}
inline void pieslice(int x, int y, int startA, int endA, int radius) {
    std::cout << "  [pieslice] центр(" << x << "," << y << ") r=" << radius
        << " угол[" << startA << ".." << endA << "]\n";
}
inline int  getmaxx() { return g_maxX; }
inline int  getmaxy() { return g_maxY; }
inline void delay(int ms) { std::this_thread::sleep_for(std::chrono::milliseconds(ms / 50 + 1)); }
static int  g_frameCounter = 0;
inline int  kbhit() { return (++g_frameCounter > 12) ? 1 : 0; } 
inline int  getch() { return 0; }
#endif

using namespace std;

inline int roundi(double x) { return (int)std::lround(x); }
inline double frand() { return (double)rand() / RAND_MAX; } 

class Point
{
protected:
    int x, y;
    int cvet;
public:
    void Init(int xn, int yn, int color)
    {
        x = xn; y = yn; cvet = color;
    }

    virtual void Show() = 0;   
    virtual void Hide() = 0;   
    virtual ~Point() {}

    void Locat(int& xl, int& yl) const
    {
        xl = x; yl = y;
    }

    
    void Fly(int cost)
    {
        int xx, yy;
        do
        {
            Locat(xx, yy);
            do { xx = xx + roundi((frand() - 0.5) * cost); } while (!(xx > 0 && xx < getmaxx()));

            do { yy = yy + roundi((frand() - 0.5) * cost); } while (!(yy > 0 && yy < getmaxy()));

            Hide();
            x = xx; y = yy;
            Show();
            delay(300);              
        } while (!kbhit());
    }
};


class Krug : public Point
{
protected:
    int radius;
public:
    Krug(int xn, int yn, int r, int color)
    {
        Init(xn, yn, color);
        radius = r;
        Show();
    }

    void Show() override
    {
        setcolor(cvet);
        setfillstyle(1, cvet);
        pieslice(x, y, 0, 320, radius);   
    }
    void Hide() override
    {
        setcolor(getbkcolor());
        setfillstyle(1, getbkcolor());
        pieslice(x, y, 0, 320, radius);
    }
};


class Ring : public Krug
{
protected:
    int width;
public:
    Ring(int xn, int yn, int r, int color, int wid)
        : Krug(xn, yn, r, color)
    {
        width = wid;
        Show();
    }

    void Show() override
    {
        Krug::Show();
        setfillstyle(10, getbkcolor());
        pieslice(x, y, 90, 320, radius - width); 
    }

    
    void Pulse(int steps, int colorA, int colorB)
    {
        for (int i = 0; i < steps; i++)
        {
            Hide();
            cvet = (i % 2 == 0) ? colorA : colorB;     
            width = 2 + (i % 5);                        
            delay(200);
        }
    }
};

int main()
{
    srand((unsigned)time(nullptr)); 

    int gd = 0, gm = 0;
#ifdef HAS_BGI
    gd = DETECT;
    initgraph(&gd, &gm, (char*)"c:\\bp\\bgi");
#else
    initgraph(&gd, &gm, "");
#endif
    setbkcolor(0);

    cout << "===== Демонстрация: Лабораторная работа 7 =====\n";

    Krug testKrug(150, 40, 50, 1);
    Ring testRing(450, 80, 90, 50, 10);

    cout << "\n-- Перемещение круга (Fly) --\n";
    testKrug.Fly(100);

    cout << "\n-- Перемещение кольца (Fly) --\n";
    testRing.Fly(60);

    cout << "\n-- Доп. задание: пульсация сектора и цвета кольца --\n";
    testRing.Pulse(6, 2, 4);

    testKrug.Hide();
    testRing.Hide();

    closegraph();
    cout << "\nГотово.\n";
    return 0;
}
