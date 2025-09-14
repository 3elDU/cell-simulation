#include <windows.h>
#include <strsafe.h>
#include "cells.h"
#include "defines.h"
#include "util.h"

ATOM register_class(HINSTANCE hInstance);
HWND init_window(HINSTANCE hInstance);
LRESULT CALLBACK WndProc(HWND hWnd, UINT message, WPARAM wParam, LPARAM lParam);

struct cells_state *cellState;

INT WINAPI wWinMain(HINSTANCE hInstance, HINSTANCE hPrevInstance, PWSTR lpCmdLine, INT nCmdShow)
{
  SetProcessDpiAwarenessContext(DPI_AWARENESS_CONTEXT_PER_MONITOR_AWARE_V2);

  cellState = cells_init();

  ATOM class = register_class(hInstance);
  if (!class)
  {
    util_show_error(L"Registering class failed.");
  }

  HWND hWnd = init_window(hInstance);
  if (!hWnd)
  {
    util_show_error(L"Creating window failed.");
  }

  ShowWindow(hWnd, nCmdShow);

  MSG message;
  while (GetMessage(&message, hWnd, 0, 0))
  {
    TranslateMessage(&message);
    DispatchMessage(&message);
  }

  return 0;
}

ATOM register_class(HINSTANCE hInstance)
{
  WNDCLASSEXW wcex = {0};

  wcex.cbSize = sizeof(WNDCLASSEXW);
  wcex.style = CS_VREDRAW | CS_HREDRAW;
  wcex.lpfnWndProc = WndProc;
  wcex.hInstance = hInstance;
  wcex.hIcon = LoadIcon(0, IDI_APPLICATION);
  wcex.hCursor = LoadCursor(0, IDC_ARROW);
  wcex.hbrBackground = (HBRUSH)(COLOR_WINDOW + 1);
  wcex.lpszClassName = CLASS_NAME;
  wcex.hIconSm = LoadIcon(0, IDI_APPLICATION);

  return RegisterClassExW(&wcex);
}

HWND init_window(HINSTANCE hInstance)
{
  return CreateWindowExW(
      0,
      CLASS_NAME,
      WINDOW_NAME,
      WS_OVERLAPPED | WS_MINIMIZEBOX | WS_SYSMENU,
      CW_USEDEFAULT,
      CW_USEDEFAULT,
      SIMULATION_WIDTH * CELL_WIDTH,
      SIMULATION_HEIGHT * CELL_HEIGHT,
      NULL,
      NULL,
      hInstance,
      NULL);
}

LRESULT CALLBACK WndProc(
    HWND hWnd,
    UINT message,
    WPARAM wParam,
    LPARAM lParam)
{
  switch (message)
  {
  case WM_PAINT:
    PAINTSTRUCT ps;
    HDC hdc;
    hdc = BeginPaint(hWnd, &ps);

    wchar_t text[] = L"Hello, windows!";
    TextOutW(hdc, 16, 16, text, wcslen(text));

    EndPaint(hWnd, &ps);
    break;
  case WM_DESTROY:
    PostQuitMessage(0);
    break;
  default:
    return DefWindowProc(hWnd, message, wParam, lParam);
    break;
  }

  return 0;
}