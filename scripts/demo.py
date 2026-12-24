"""Starts the built TestProject demo without disturbing the human at the computer. For other scripts to import.

`start` keeps the window hidden and turns off the dialogs of a crash. Windows does not draw a hidden window, so a
script that takes pictures calls `show_off_screen` next. A script in agents/scratch/ imports this file with:

    sys.path.insert(0, str(Path(__file__).resolve().parents[2] / "scripts"))
    import demo
"""

import os
import subprocess
import sys
import time
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
WINDOWS = sys.platform == "win32"
DEFAULT_PRESET = "windows-debug" if WINDOWS else "linux-debug"


def folder(preset: str = DEFAULT_PRESET) -> Path:
    return ROOT / "build" / preset


def program(preset: str = DEFAULT_PRESET) -> Path:
    return folder(preset) / ("TestProject.exe" if WINDOWS else "TestProject")


def start(preset: str = DEFAULT_PRESET, smoke_test: bool = False) -> subprocess.Popen:
    env = {name: value for name, value in os.environ.items() if name.upper() != "ORC_SMOKE_TEST"}
    env["ORC_HIDDEN_RUN"] = "1"
    if smoke_test:
        env["ORC_SMOKE_TEST"] = "1"
    if WINDOWS:
        import ctypes

        # The demo inherits this mode: no dialog for a crash, a breakpoint or a missing DLL.
        # SEM_FAILCRITICALERRORS | SEM_NOGPFAULTERRORBOX | SEM_NOOPENFILEERRORBOX
        ctypes.windll.kernel32.SetErrorMode(0x0001 | 0x0002 | 0x8000)
    # The demo loads its assets and shaders relative to its own folder.
    return subprocess.Popen([program(preset)], cwd=folder(preset), env=env, stdout=subprocess.DEVNULL)


def show_off_screen(demo: subprocess.Popen, timeout: float = 15) -> int:
    """Shows the demo's window beyond the last monitor, without focus and taskbar button. Returns its handle."""
    if not WINDOWS:
        raise NotImplementedError("show_off_screen works only on Windows")
    import ctypes
    from ctypes import wintypes

    user32 = ctypes.WinDLL("user32", use_last_error=True)
    callback = ctypes.WINFUNCTYPE(wintypes.BOOL, wintypes.HWND, wintypes.LPARAM)
    user32.EnumWindows.argtypes = [callback, wintypes.LPARAM]
    user32.GetWindowThreadProcessId.argtypes = [wintypes.HWND, ctypes.POINTER(wintypes.DWORD)]
    user32.GetClassNameW.argtypes = [wintypes.HWND, wintypes.LPWSTR, ctypes.c_int]
    user32.GetWindowLongPtrW.argtypes = [wintypes.HWND, ctypes.c_int]
    user32.GetWindowLongPtrW.restype = ctypes.c_ssize_t
    user32.SetWindowLongPtrW.argtypes = [wintypes.HWND, ctypes.c_int, ctypes.c_ssize_t]
    user32.SetWindowLongPtrW.restype = ctypes.c_ssize_t
    user32.SetWindowPos.argtypes = [wintypes.HWND, wintypes.HWND] + [ctypes.c_int] * 4 + [wintypes.UINT]
    found = []

    def visit(window, _):
        owner = wintypes.DWORD()
        user32.GetWindowThreadProcessId(window, ctypes.byref(owner))
        name = ctypes.create_unicode_buffer(64)
        user32.GetClassNameW(window, name, 64)
        if owner.value == demo.pid and name.value == "GLFW30":
            found.append(window)
        return True

    deadline = time.monotonic() + timeout
    while not found:
        if demo.poll() is not None or time.monotonic() > deadline:
            raise RuntimeError("the demo opened no window")
        time.sleep(0.05)
        user32.EnumWindows(callback(visit), 0)

    window = found[0]
    extended_style = -20  # GWL_EXSTYLE
    tool_window = 0x80  # WS_EX_TOOLWINDOW: no taskbar button
    user32.SetWindowLongPtrW(window, extended_style, user32.GetWindowLongPtrW(window, extended_style) | tool_window)
    right_edge = user32.GetSystemMetrics(76) + user32.GetSystemMetrics(78)  # SM_XVIRTUALSCREEN, SM_CXVIRTUALSCREEN
    # SWP_NOSIZE | SWP_NOZORDER | SWP_NOACTIVATE | SWP_SHOWWINDOW
    if not user32.SetWindowPos(window, None, right_edge + 100, 0, 0, 0, 0x0001 | 0x0004 | 0x0010 | 0x0040):
        raise ctypes.WinError(ctypes.get_last_error())
    return window
