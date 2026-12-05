#define WIN32_LEAN_AND_MEAN
#define NOMINMAX
#include <windows.h>
#include <dwmapi.h>
#include <cmath>
#include <string>
#include <vector>

#pragma comment(lib, "dwmapi.lib")

namespace {
constexpr wchar_t kClassName[] = L"FreeFireADBOverlayDemo";
constexpr COLORREF kTransparent = RGB(1, 2, 3);
bool g_visible = true;
bool g_labels = true;
ULONGLONG g_started = 0;

struct DemoTarget { float x, y; const wchar_t* name; };

void line(HDC dc, int x1, int y1, int x2, int y2, COLORREF color, int width=2) {
    HPEN pen = CreatePen(PS_SOLID, width, color);
    HGDIOBJ old = SelectObject(dc, pen);
    MoveToEx(dc, x1, y1, nullptr); LineTo(dc, x2, y2);
    SelectObject(dc, old); DeleteObject(pen);
}
void text(HDC dc, int x, int y, const wchar_t* value, COLORREF color) {
    SetBkMode(dc, TRANSPARENT); SetTextColor(dc, color);
    HFONT font = CreateFontW(16,0,0,0,FW_SEMIBOLD,FALSE,FALSE,FALSE,DEFAULT_CHARSET,
        OUT_DEFAULT_PRECIS,CLIP_DEFAULT_PRECIS, CLEARTYPE_QUALITY, DEFAULT_PITCH, L"Segoe UI");
    HGDIOBJ old = SelectObject(dc, font); TextOutW(dc,x,y,value,(int)wcslen(value));
    SelectObject(dc,old); DeleteObject(font);
}
void draw(HDC dc, int w, int h) {
    RECT all{0,0,w,h}; FillRect(dc,&all,(HBRUSH)GetStockObject(BLACK_BRUSH));
    // Color-key background makes the desktop/game visible through the overlay.
    HBRUSH key = CreateSolidBrush(kTransparent); FillRect(dc,&all,key); DeleteObject(key);
    if (!g_visible) return;
    const int cx=w/2, cy=h-35;
    const COLORREF cyan=RGB(45,210,255), orange=RGB(255,190,65), white=RGB(245,245,245);
    line(dc,cx,cy,cx,cy-22,RGB(255,255,255),2);
    const double t=(GetTickCount64()-g_started)/1000.0;
    std::vector<DemoTarget> targets{
        {0.30f,0.38f,L"OBJETO DE PRUEBA 01"},
        {0.68f,0.33f,L"OBJETO DE PRUEBA 02"},
        {0.51f,0.57f,L"OBJETO DE PRUEBA 03"}
    };
    for (size_t i=0;i<targets.size();++i) {
        const auto& p=targets[i];
        int x=(int)(w*p.x + std::sin(t*0.7+i)*18.0), y=(int)(h*p.y + std::cos(t*0.6+i)*12.0);
        int boxW=76, boxH=150; int top=y-boxH/2;
        COLORREF c=(i%2)?orange:cyan;
        line(dc,cx,cy,x,top+boxH,c,2);
        HPEN pen=CreatePen(PS_SOLID,2,c); HGDIOBJ oldP=SelectObject(dc,pen);
        HGDIOBJ oldB=SelectObject(dc,GetStockObject(HOLLOW_BRUSH));
        Rectangle(dc,x-boxW/2,top,x+boxW/2,top+boxH);
        SelectObject(dc,oldB); SelectObject(dc,oldP); DeleteObject(pen);
        if(g_labels){ text(dc,x-boxW/2,top-22,p.name,white); text(dc,x-boxW/2,top+boxH+4,L"DEMO",c); }
    }
    text(dc,18,18,L"FreeFireADB - OVERLAY DE DEMOSTRACION",white);
    text(dc,18,42,L"F1: mostrar/ocultar   F2: etiquetas   ESC: salir",white);
    text(dc,18,66,L"Entidades ficticias: no lee memoria ni datos del juego",RGB(160,220,160));
}
LRESULT CALLBACK wndproc(HWND hwnd, UINT msg, WPARAM wp, LPARAM lp) {
    switch(msg) {
    case WM_CREATE: SetTimer(hwnd,1,16,nullptr); g_started=GetTickCount64(); return 0;
    case WM_TIMER: InvalidateRect(hwnd,nullptr,FALSE); return 0;
    case WM_KEYDOWN:
        if(wp==VK_ESCAPE){DestroyWindow(hwnd);return 0;}
        if(wp==VK_F1){g_visible=!g_visible;InvalidateRect(hwnd,nullptr,FALSE);return 0;}
        if(wp==VK_F2){g_labels=!g_labels;InvalidateRect(hwnd,nullptr,FALSE);return 0;}
        return 0;
    case WM_PAINT: {
        PAINTSTRUCT ps; HDC screen=BeginPaint(hwnd,&ps); RECT r; GetClientRect(hwnd,&r);
        int w=r.right,h=r.bottom; HDC mem=CreateCompatibleDC(screen); HBITMAP bmp=CreateCompatibleBitmap(screen,w,h);
        HGDIOBJ old=SelectObject(mem,bmp); draw(mem,w,h); BitBlt(screen,0,0,w,h,mem,0,0,SRCCOPY);
        SelectObject(mem,old);DeleteObject(bmp);DeleteDC(mem);EndPaint(hwnd,&ps);return 0;
    }
    case WM_DESTROY: KillTimer(hwnd,1);PostQuitMessage(0);return 0;
    }
    return DefWindowProcW(hwnd,msg,wp,lp);
}
}
int WINAPI wWinMain(HINSTANCE instance,HINSTANCE, PWSTR,int) {
    WNDCLASSW wc{}; wc.lpfnWndProc=wndproc;wc.hInstance=instance;wc.lpszClassName=kClassName;
    wc.hCursor=LoadCursor(nullptr,IDC_ARROW);RegisterClassW(&wc);
    int sw=GetSystemMetrics(SM_CXSCREEN),sh=GetSystemMetrics(SM_CYSCREEN);
    HWND hwnd=CreateWindowExW(WS_EX_TOPMOST|WS_EX_LAYERED|WS_EX_TRANSPARENT|WS_EX_TOOLWINDOW,
        kClassName,L"FreeFireADB Overlay Demo",WS_POPUP,0,0,sw,sh,nullptr,nullptr,instance,nullptr);
    if(!hwnd)return 1;
    SetLayeredWindowAttributes(hwnd,kTransparent,0,LWA_COLORKEY);
    ShowWindow(hwnd,SW_SHOW);UpdateWindow(hwnd);
    MSG msg;while(GetMessageW(&msg,nullptr,0,0)>0){TranslateMessage(&msg);DispatchMessageW(&msg);}return 0;
}
