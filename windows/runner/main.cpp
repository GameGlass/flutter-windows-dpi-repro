#include <flutter/dart_project.h>
#include <flutter/flutter_view_controller.h>
#include <windows.h>
#include <shellscalingapi.h>

#pragma comment(lib, "shcore.lib")

#include "flutter_window.h"
#include "utils.h"

// Finds a monitor whose DPI differs from |dpi|; returns false if there is none.
static bool FindMonitorWithOtherDpi(UINT dpi, RECT* bounds, UINT* other_dpi) {
  struct Search { UINT dpi; RECT bounds; UINT found_dpi; bool found; } search{dpi};
  EnumDisplayMonitors(nullptr, nullptr,
      [](HMONITOR monitor, HDC, LPRECT, LPARAM data) -> BOOL {
        auto* s = reinterpret_cast<Search*>(data);
        UINT x = 0, y = 0;
        GetDpiForMonitor(monitor, MDT_EFFECTIVE_DPI, &x, &y);
        MONITORINFO info{sizeof(info)};
        if (x == s->dpi || !GetMonitorInfo(monitor, &info)) return TRUE;
        *s = {s->dpi, info.rcMonitor, x, true};
        return FALSE;
      },
      reinterpret_cast<LPARAM>(&search));
  *bounds = search.bounds;
  *other_dpi = search.found_dpi;
  return search.found;
}

int APIENTRY wWinMain(_In_ HINSTANCE instance, _In_opt_ HINSTANCE prev,
                      _In_ wchar_t *command_line, _In_ int show_command) {
  // Attach to console when present (e.g., 'flutter run') or create a
  // new console when running with a debugger.
  if (!::AttachConsole(ATTACH_PARENT_PROCESS) && ::IsDebuggerPresent()) {
    CreateAndAttachConsole();
  }

  // Initialize COM, so that it is available for use in the library and/or
  // plugins.
  ::CoInitializeEx(nullptr, COINIT_APARTMENTTHREADED);

  flutter::DartProject project(L"data");

  std::vector<std::string> command_line_arguments =
      GetCommandLineArguments();

  project.set_dart_entrypoint_arguments(std::move(command_line_arguments));

  FlutterWindow window(project);
  Win32Window::Point origin(10, 10);
  Win32Window::Size size(1280, 720);
  if (!window.Create(L"dpi_repro", origin, size)) {
    return EXIT_FAILURE;
  }
  window.SetQuitOnClose(true);

  // Repro: before the first frame, cover a monitor whose DPI differs from
  // the window's. Windows sends WM_DPICHANGED, but because the window already
  // covers that monitor and has no frame, its client size never changes.
  RECT monitor;
  UINT other_dpi;
  if (FindMonitorWithOtherDpi(GetDpiForWindow(window.GetHandle()), &monitor,
                              &other_dpi)) {
    SetWindowPos(window.GetHandle(), nullptr, monitor.left, monitor.top,
                 monitor.right - monitor.left, monitor.bottom - monitor.top,
                 SWP_NOZORDER | SWP_NOACTIVATE);
  }

  ::MSG msg;
  while (::GetMessage(&msg, nullptr, 0, 0)) {
    ::TranslateMessage(&msg);
    ::DispatchMessage(&msg);
  }

  ::CoUninitialize();
  return EXIT_SUCCESS;
}
