// ==WindhawkMod==
// @id              smooth-scroll
// @name            Smooth Scroll
// @description     Smooth macOS-style mouse wheel scrolling with velocity acceleration and momentum across Windows apps and browsers
// @version         1.0.0
// @include         windhawk.exe
// @compilerOptions -luser32 -lshell32 -ladvapi32
// ==/WindhawkMod==

// ==WindhawkModReadme==
/*
# Smooth Scroll

Brings macOS-style smooth, momentum-based mouse wheel scrolling to Windows apps
and browsers (Chrome, Edge, Firefox, VS Code, Electron apps, File Explorer, and
more).

## Features

* **Silky high-resolution scrolling**: Converts discrete mouse wheel notches
  into smooth display-refresh-rate (`60–360 Hz`) fractional scroll events.
* **macOS-like flick acceleration & inertia**: Single notches stay precise while
  rapid flicks accelerate smoothly and glide naturally to a stop; reversing
  direction cancels opposing momentum immediately.
* **Windows direction by default**: Keeps standard Windows wheel direction by
  default, with an optional **Natural (macOS) scroll direction** toggle.
* **Horizontal scrolling**: Supports native horizontal wheels and `Shift + Wheel`
  smooth horizontal scrolling.
* **Smart passthrough**:
  * Passes Precision Touchpad fractional scroll streams through untouched.
  * Passes `Ctrl + Wheel` / `Alt + Wheel` through immediately without momentum.
  * Automatically bypasses fullscreen games/presentations, Administrator
    (elevated) windows, and user-configured excluded apps.
*/
// ==/WindhawkModReadme==

// ==WindhawkModSettings==
/*
- stepMultiplierPercent: 100
  $name: Scroll speed (%)
  $description: Overall scroll distance multiplier per wheel notch (100 = standard Windows distance) (default = 100)
- smoothness: 65
  $name: Glide smoothness (10-100)
  $description: Higher values produce a longer, silkier momentum glide; lower values stop faster (default = 65)
- acceleration: 65
  $name: Flick acceleration (0-100)
  $description: Extra speed boost when spinning the wheel rapidly (0 = constant distance per notch) (default = 65)
- reverseVertical: false
  $name: Natural (macOS) vertical scroll direction
  $description: Invert vertical wheel direction to match macOS Natural scrolling (default = off)
- reverseHorizontal: false
  $name: Reverse horizontal scroll direction
  $description: Invert horizontal scroll direction (default = off)
- shiftHorizontal: true
  $name: Shift + Wheel scrolls horizontally
  $description: Hold Shift while scrolling vertically to scroll smoothly horizontally (default = on)
- zoomPassthrough: true
  $name: Instant Ctrl/Alt + Wheel passthrough
  $description: Bypass smoothing when Ctrl or Alt is held so browser/app zooming stays instant (default = on)
- disableInFullscreen: true
  $name: Disable in fullscreen apps and games
  $description: Automatically pass through raw wheel input in exclusive/borderless fullscreen apps, games, and presentations (default = on)
- excludedApps: "excel.exe, notepad.exe"
  $name: Excluded applications
  $description: Comma-separated executable names to bypass (e.g. excel.exe, notepad.exe, cs2.exe, valorant.exe)
*/
// ==/WindhawkModSettings==

#ifndef WINVER
#define WINVER 0x0A00
#endif
#ifndef _WIN32_WINNT
#define _WIN32_WINNT 0x0A00
#endif

#include <windows.h>
#include <shellapi.h>

#include <algorithm>
#include <atomic>
#include <cmath>
#include <cstdint>
#include <cwchar>
#include <cwctype>
#include <memory>
#include <string>
#include <vector>

namespace {

////////////////////////////////////////////////////////////////////////////////
// Settings

struct ModSettings {
    int stepMultiplierPercent = 100;
    int smoothness = 65;
    int acceleration = 65;
    bool reverseVertical = false;
    bool reverseHorizontal = false;
    bool shiftHorizontal = true;
    bool zoomPassthrough = true;
    bool disableInFullscreen = true;
    std::vector<std::wstring> excludedApps;
};

int ClampIntSetting(PCWSTR name, int fallback, int minVal, int maxVal) {
    int v = Wh_GetIntSetting(name);
    if (v <= 0) {
        v = fallback;
    }
    return std::clamp(v, minVal, maxVal);
}

std::wstring TrimLower(std::wstring s) {
    size_t start = 0;
    while (start < s.size() && std::iswspace(s[start])) {
        start++;
    }
    size_t end = s.size();
    while (end > start && std::iswspace(s[end - 1])) {
        end--;
    }
    s = s.substr(start, end - start);
    for (wchar_t& ch : s) {
        ch = static_cast<wchar_t>(std::towlower(ch));
    }
    return s;
}

std::vector<std::wstring> ParseExcludedApps(PCWSTR raw) {
    std::vector<std::wstring> out;
    if (!raw || !*raw) {
        return out;
    }
    std::wstring current;
    for (const wchar_t* p = raw;; ++p) {
        const wchar_t ch = *p;
        if (ch == L',' || ch == L';' || ch == L'\0') {
            std::wstring item = TrimLower(current);
            if (!item.empty()) {
                out.push_back(std::move(item));
            }
            current.clear();
            if (ch == L'\0') {
                break;
            }
        } else {
            current.push_back(ch);
        }
    }
    return out;
}

ModSettings LoadModSettings() {
    ModSettings s;
    s.stepMultiplierPercent =
        ClampIntSetting(L"stepMultiplierPercent", 100, 25, 400);
    s.smoothness = ClampIntSetting(L"smoothness", 65, 10, 100);
    s.acceleration =
        std::clamp(Wh_GetIntSetting(L"acceleration"), 0, 100);
    s.reverseVertical = Wh_GetIntSetting(L"reverseVertical") != 0;
    s.reverseHorizontal = Wh_GetIntSetting(L"reverseHorizontal") != 0;
    s.shiftHorizontal = Wh_GetIntSetting(L"shiftHorizontal") != 0;
    s.zoomPassthrough = Wh_GetIntSetting(L"zoomPassthrough") != 0;
    s.disableInFullscreen = Wh_GetIntSetting(L"disableInFullscreen") != 0;

    PCWSTR excl = Wh_GetStringSetting(L"excludedApps");
    if (excl) {
        s.excludedApps = ParseExcludedApps(excl);
        Wh_FreeStringSetting(excl);
    }
    return s;
}

////////////////////////////////////////////////////////////////////////////////
// Process / Window Bypass Helpers

bool IsCurrentProcessElevated() {
    HANDLE token = nullptr;
    if (!OpenProcessToken(GetCurrentProcess(), TOKEN_QUERY, &token)) {
        return false;
    }
    TOKEN_ELEVATION elev{};
    DWORD bytes = 0;
    const BOOL ok = GetTokenInformation(token, TokenElevation, &elev,
                                        sizeof(elev), &bytes);
    CloseHandle(token);
    return ok && elev.TokenIsElevated != 0;
}

bool IsCursorClipped() {
    RECT clip{};
    if (!GetClipCursor(&clip)) {
        return false;
    }
    if (clip.right <= clip.left || clip.bottom <= clip.top) {
        return false;
    }
    const int vx = GetSystemMetrics(SM_XVIRTUALSCREEN);
    const int vy = GetSystemMetrics(SM_YVIRTUALSCREEN);
    const int vw = GetSystemMetrics(SM_CXVIRTUALSCREEN);
    const int vh = GetSystemMetrics(SM_CYVIRTUALSCREEN);
    return clip.left > vx || clip.top > vy ||
           clip.right < vx + vw || clip.bottom < vy + vh;
}

bool IsKnownGameWindowClass(const wchar_t* cls) {
    if (!cls || !*cls) {
        return false;
    }
    static constexpr const wchar_t* kGameClasses[] = {
        L"UnrealWindow",     L"UnityWndClass",       L"SDL_app",
        L"GLFW30",           L"Godot_Engine",        L"Valve001",
        L"CryENGINE",        L"grcWindow",           L"RiotWindowClass",
        L"LWJGL",            L"Direct3DWindowClass", L"TankWindowClass",
        L"Respawn001",
    };
    for (const wchar_t* g : kGameClasses) {
        if (_wcsicmp(cls, g) == 0) {
            return true;
        }
    }
    return false;
}

bool IsDesktopOrScrollableFullscreenApp(const std::wstring& exeLower,
                                        const wchar_t* cls) {
    if (cls &&
        (_wcsicmp(cls, L"Progman") == 0 || _wcsicmp(cls, L"WorkerW") == 0 ||
         _wcsicmp(cls, L"Shell_TrayWnd") == 0 ||
         _wcsicmp(cls, L"Shell_SecondaryTrayWnd") == 0)) {
        return true;
    }
    static constexpr const wchar_t* kAllowFullscreenExes[] = {
        L"chrome.exe",     L"msedge.exe",         L"firefox.exe",
        L"brave.exe",      L"opera.exe",          L"vivaldi.exe",
        L"zen.exe",        L"arc.exe",            L"code.exe",
        L"devenv.exe",     L"windowsterminal.exe", L"wezterm-gui.exe",
        L"alacritty.exe",  L"obsidian.exe",       L"notion.exe",
        L"explorer.exe",
    };
    for (const wchar_t* e : kAllowFullscreenExes) {
        if (exeLower == e) {
            return true;
        }
    }
    return false;
}

bool IsWindowBorderlessFullscreen(HWND root) {
    const LONG style = GetWindowLongW(root, GWL_STYLE);
    if ((style & WS_CAPTION) == WS_CAPTION) {
        return false;
    }
    RECT rc{};
    if (!GetWindowRect(root, &rc)) {
        return false;
    }
    HMONITOR mon = MonitorFromWindow(root, MONITOR_DEFAULTTONEAREST);
    MONITORINFO mi{};
    mi.cbSize = sizeof(mi);
    if (!GetMonitorInfoW(mon, &mi)) {
        return false;
    }
    return rc.left <= mi.rcMonitor.left && rc.top <= mi.rcMonitor.top &&
           rc.right >= mi.rcMonitor.right && rc.bottom >= mi.rcMonitor.bottom;
}

// True if `proc` runs elevated, or is protected from us (which is treated the
// same: our injected input cannot reach it).
bool IsProcessHandleElevated(HANDLE proc) {
    HANDLE token = nullptr;
    if (!OpenProcessToken(proc, TOKEN_QUERY, &token)) {
        return GetLastError() == ERROR_ACCESS_DENIED;
    }
    TOKEN_ELEVATION elev{};
    DWORD bytes = 0;
    const bool elevated =
        GetTokenInformation(token, TokenElevation, &elev, sizeof(elev),
                            &bytes) &&
        elev.TokenIsElevated != 0;
    CloseHandle(token);
    return elevated;
}

bool IsWindowProcessElevated(HWND hwnd) {
    DWORD pid = 0;
    if (!hwnd || !GetWindowThreadProcessId(hwnd, &pid) || pid == 0) {
        return false;
    }
    HANDLE proc = OpenProcess(PROCESS_QUERY_LIMITED_INFORMATION, FALSE, pid);
    if (!proc) {
        return GetLastError() == ERROR_ACCESS_DENIED;
    }
    const bool elevated = IsProcessHandleElevated(proc);
    CloseHandle(proc);
    return elevated;
}

// The shell's view of "a fullscreen app / presentation is running". This call
// talks to the shell and can block while explorer is busy or restarting, so it
// must never run inside the low-level mouse hook: a blocked hook callback
// stalls all mouse input system-wide, and Windows then silently removes the
// hook. It runs on the inspector thread instead.
bool ShellReportsFullscreenOrPresentation() {
    QUERY_USER_NOTIFICATION_STATE state{};
    return SUCCEEDED(SHQueryUserNotificationState(&state)) &&
           (state == QUNS_BUSY || state == QUNS_RUNNING_D3D_FULL_SCREEN ||
            state == QUNS_PRESENTATION_MODE);
}

enum class BypassVerdict {
    Smooth,
    Bypass,
    // Nothing local says "bypass", but the window is the foreground window and
    // the shell may still consider it a fullscreen app.
    NeedsShellState,
};

// Fast inspection using only non-blocking kernel queries; safe to call from
// the low-level hook callback.
BypassVerdict InspectWindowBypass(
    HWND root,
    bool selfElevated,
    bool checkFullscreenAndGames,
    const std::vector<std::wstring>& excludedApps) {
    if (!root) {
        return BypassVerdict::Smooth;
    }

    WCHAR cls[128]{};
    GetClassNameW(root, cls, ARRAYSIZE(cls));
    if (checkFullscreenAndGames && IsKnownGameWindowClass(cls)) {
        return BypassVerdict::Bypass;
    }

    DWORD pid = 0;
    GetWindowThreadProcessId(root, &pid);
    if (pid == 0) {
        return BypassVerdict::Smooth;
    }

    HANDLE proc = OpenProcess(PROCESS_QUERY_LIMITED_INFORMATION, FALSE, pid);
    if (!proc) {
        return (!selfElevated && GetLastError() == ERROR_ACCESS_DENIED)
                   ? BypassVerdict::Bypass
                   : BypassVerdict::Smooth;
    }

    bool bypass = !selfElevated && IsProcessHandleElevated(proc);
    bool needsShellState = false;

    if (!bypass && (checkFullscreenAndGames || !excludedApps.empty())) {
        WCHAR exePath[MAX_PATH];
        DWORD len = ARRAYSIZE(exePath);
        if (QueryFullProcessImageNameW(proc, 0, exePath, &len) && len > 0) {
            const wchar_t* slash = wcsrchr(exePath, L'\\');
            const std::wstring exeName =
                TrimLower(slash ? (slash + 1) : exePath);

            for (const auto& pattern : excludedApps) {
                if (exeName == pattern) {
                    bypass = true;
                    break;
                }
            }

            if (!bypass && checkFullscreenAndGames &&
                !IsDesktopOrScrollableFullscreenApp(exeName, cls)) {
                if (IsWindowBorderlessFullscreen(root)) {
                    bypass = true;
                } else if (root == GetForegroundWindow()) {
                    needsShellState = true;
                }
            }
        }
    }

    CloseHandle(proc);
    if (bypass) {
        return BypassVerdict::Bypass;
    }
    return needsShellState ? BypassVerdict::NeedsShellState
                           : BypassVerdict::Smooth;
}

// Bypass decisions per hovered root window. Shared by the hook thread (fast
// verdicts) and the inspector thread (shell verdicts). The hook thread only
// ever *tries* the lock, so it can never be made to wait.
struct BypassCache {
    struct Entry {
        HWND root = nullptr;
        uint64_t gen = 0;
        ULONGLONG checkedAtMs = 0;
        bool bypass = false;
    };

    SRWLOCK lock = SRWLOCK_INIT;
    Entry entries[8];
    unsigned nextSlot = 0;

    bool TryLookup(HWND root, uint64_t gen, Entry* out) {
        if (!TryAcquireSRWLockShared(&lock)) {
            return false;
        }
        bool found = false;
        for (const Entry& e : entries) {
            if (e.root == root && e.gen == gen) {
                *out = e;
                found = true;
                break;
            }
        }
        ReleaseSRWLockShared(&lock);
        return found;
    }

    void StoreLocked(HWND root, uint64_t gen, bool bypass, ULONGLONG nowMs) {
        Entry* slot = nullptr;
        for (Entry& e : entries) {
            if (e.root == root) {
                slot = &e;
                break;
            }
        }
        if (!slot) {
            slot = &entries[nextSlot];
            nextSlot = (nextSlot + 1) % ARRAYSIZE(entries);
        }
        *slot = Entry{root, gen, nowMs, bypass};
    }

    void TryStore(HWND root, uint64_t gen, bool bypass, ULONGLONG nowMs) {
        if (!TryAcquireSRWLockExclusive(&lock)) {
            return;
        }
        StoreLocked(root, gen, bypass, nowMs);
        ReleaseSRWLockExclusive(&lock);
    }

    void Store(HWND root, uint64_t gen, bool bypass, ULONGLONG nowMs) {
        AcquireSRWLockExclusive(&lock);
        StoreLocked(root, gen, bypass, nowMs);
        ReleaseSRWLockExclusive(&lock);
    }
};

BypassCache g_bypassCache;

// One shell inspection request at a time, hook thread -> inspector thread.
std::atomic<bool> g_shellInspectPending{false};
std::atomic<HWND> g_shellInspectRoot{nullptr};
std::atomic<uint64_t> g_shellInspectGen{0};
std::atomic<DWORD> g_inspectThreadId{0};

constexpr UINT WM_APP_INSPECT_SHELL = WM_APP + 3;

void RequestShellInspection(HWND root, uint64_t gen) {
    const DWORD tid = g_inspectThreadId.load(std::memory_order_acquire);
    if (!tid || g_shellInspectPending.exchange(true, std::memory_order_acq_rel)) {
        return;
    }
    g_shellInspectRoot.store(root, std::memory_order_release);
    g_shellInspectGen.store(gen, std::memory_order_release);
    if (!PostThreadMessageW(tid, WM_APP_INSPECT_SHELL, 0, 0)) {
        g_shellInspectPending.store(false, std::memory_order_release);
    }
}

LONGLONG QueryMonitorFrameInterval100nsAtPoint(POINT pt) {
    int hz = 60;
    HMONITOR mon = MonitorFromPoint(pt, MONITOR_DEFAULTTONEAREST);
    MONITORINFOEXW mi{};
    mi.cbSize = sizeof(mi);
    if (GetMonitorInfoW(mon, reinterpret_cast<LPMONITORINFO>(&mi))) {
        DEVMODEW dm{};
        dm.dmSize = sizeof(dm);
        if (EnumDisplaySettingsW(mi.szDevice, ENUM_CURRENT_SETTINGS, &dm) &&
            dm.dmDisplayFrequency > 1) {
            hz = static_cast<int>(dm.dmDisplayFrequency);
        }
    }
    // Match the monitor's native refresh rate (supports 60, 120, 144, 240, up to 360 Hz)
    hz = std::clamp(hz, 30, 360);
    return 10'000'000LL / hz;
}

////////////////////////////////////////////////////////////////////////////////
// Smooth Scroll Controller (Worker Thread)

constexpr ULONG_PTR kInjectedExtraInfo = 0x4D414353ULL;  // "MACS"
constexpr UINT WM_APP_WHEEL_TICK = WM_APP + 1;
constexpr UINT WM_APP_SETTINGS_CHANGED = WM_APP + 2;

struct ScrollAxisState {
    double remaining = 0.0;
    double emitCarry = 0.0;
    double streak = 0.0;
    ULONGLONG lastTickMs = 0;

    bool IsIdle() const {
        return std::abs(remaining) < 1e-6 && std::abs(emitCarry) < 1e-6;
    }

    void Reset() {
        remaining = 0.0;
        emitCarry = 0.0;
        streak = 0.0;
        lastTickMs = 0;
    }
};

class SmoothScrollController {
   public:
    bool Init(bool selfElevated) {
        selfElevated_ = selfElevated;
        QueryPerformanceFrequency(&qpcFreq_);
        if (qpcFreq_.QuadPart <= 0) {
            return false;
        }

        timer_ = CreateWaitableTimerExW(nullptr, nullptr,
                                        CREATE_WAITABLE_TIMER_HIGH_RESOLUTION,
                                        TIMER_ALL_ACCESS);
        if (!timer_) {
            timer_ = CreateWaitableTimerExW(nullptr, nullptr, 0, TIMER_ALL_ACCESS);
        }
        if (!timer_) {
            Wh_Log(L"CreateWaitableTimerExW failed: %lu", GetLastError());
            return false;
        }
        return true;
    }

    void Shutdown() {
        if (timer_) {
            CancelWaitableTimer(timer_);
            CloseHandle(timer_);
            timer_ = nullptr;
        }
        vertical_.Reset();
        horizontal_.Reset();
        animating_ = false;
    }

    HANDLE TimerHandle() const { return timer_; }

    // Called from LowLevelMouseProc on the dedicated hook thread.
    // Evaluates bypass per hovered root window so alt-tabbing or closing a
    // fullscreen game immediately restores smooth scrolling in other apps.
    bool ShouldBypassHook(POINT pt) {
        const ModSettingsSnapshot snap = LoadHookSnapshot();
        if (snap.zoomPassthrough &&
            ((GetAsyncKeyState(VK_CONTROL) & 0x8000) ||
             (GetAsyncKeyState(VK_MENU) & 0x8000))) {
            return true;
        }

        if (snap.disableInFullscreen && IsCursorClipped()) {
            return true;
        }

        HWND target = WindowFromPoint(pt);
        HWND root = target ? GetAncestor(target, GA_ROOT) : nullptr;
        if (!root) {
            root = target;
        }
        if (!root) {
            return false;
        }

        const uint64_t gen =
            settingsGeneration_.load(std::memory_order_acquire);
        const ULONGLONG now = GetTickCount64();
        BypassCache::Entry cached;
        const bool haveCached = g_bypassCache.TryLookup(root, gen, &cached);
        if (haveCached && now - cached.checkedAtMs < 500) {
            return cached.bypass;
        }

        std::vector<std::wstring> excludedCopy;
        if (hasExcludedApps_.load(std::memory_order_relaxed) &&
            TryAcquireSRWLockShared(&settingsLock_)) {
            excludedCopy = settings_.excludedApps;
            ReleaseSRWLockShared(&settingsLock_);
        }
        const BypassVerdict verdict = InspectWindowBypass(
            root, selfElevated_, snap.disableInFullscreen, excludedCopy);

        if (verdict != BypassVerdict::NeedsShellState) {
            const bool bypass = (verdict == BypassVerdict::Bypass);
            g_bypassCache.TryStore(root, gen, bypass, now);
            return bypass;
        }

        // Only the shell can tell. Keep the previous answer for this window
        // (smooth if there is none) and let the inspector thread settle it;
        // its verdict replaces this entry as soon as it is known.
        const bool bypass = haveCached ? cached.bypass : false;
        g_bypassCache.TryStore(root, gen, bypass, now);
        RequestShellInspection(root, gen);
        return bypass;
    }

    bool IsShiftHorizontalEnabled() const {
        return shiftHorizontal_.load(std::memory_order_relaxed);
    }

    void SyncHookAtomics() {
        zoomPassthrough_.store(settings_.zoomPassthrough,
                               std::memory_order_relaxed);
        disableInFullscreen_.store(settings_.disableInFullscreen,
                                   std::memory_order_relaxed);
        shiftHorizontal_.store(settings_.shiftHorizontal,
                               std::memory_order_relaxed);
        hasExcludedApps_.store(!settings_.excludedApps.empty(),
                               std::memory_order_relaxed);
    }

    void SetSettings(const ModSettings& s) {
        AcquireSRWLockExclusive(&settingsLock_);
        settings_ = s;
        ReleaseSRWLockExclusive(&settingsLock_);
        SyncHookAtomics();
    }

    void OnSettingsChanged(const ModSettings& next) {
        AcquireSRWLockExclusive(&settingsLock_);
        settings_ = next;
        ReleaseSRWLockExclusive(&settingsLock_);
        SyncHookAtomics();
        settingsGeneration_.fetch_add(1, std::memory_order_release);
        vertical_.Reset();
        horizontal_.Reset();
        StopTimer();
    }

    void OnWheelTick(bool horizontal, SHORT rawDelta, POINT pt) {
        if (rawDelta == 0) {
            return;
        }

        const bool wasIdle = !animating_;
        if (wasIdle) {
            frameInterval100ns_ = QueryMonitorFrameInterval100nsAtPoint(pt);
            QueryPerformanceCounter(&lastStepQpc_);
        }

        double signedDelta = static_cast<double>(rawDelta);
        if (horizontal) {
            if (settings_.reverseHorizontal) {
                signedDelta = -signedDelta;
            }
        } else {
            if (settings_.reverseVertical) {
                signedDelta = -signedDelta;
            }
        }

        signedDelta *= settings_.stepMultiplierPercent / 100.0;

        ScrollAxisState& axis = horizontal ? horizontal_ : vertical_;
        const ULONGLONG now = GetTickCount64();

        // Cancel opposing momentum immediately when direction reverses
        if ((axis.remaining > 0.0 && signedDelta < 0.0) ||
            (axis.remaining < 0.0 && signedDelta > 0.0)) {
            axis.remaining = 0.0;
            axis.emitCarry = 0.0;
            axis.streak = 0.0;
        }

        // macOS-like acceleration curve on rapid consecutive ticks
        double accel = 1.0;
        if (axis.lastTickMs != 0 && now >= axis.lastTickMs) {
            const ULONGLONG dtMs = now - axis.lastTickMs;
            if (dtMs < 180) {
                const double speedFactor =
                    std::clamp((180.0 - dtMs) / 150.0, 0.0, 1.0);
                axis.streak = std::min(
                    1.0, axis.streak * std::exp(-static_cast<double>(dtMs) /
                                                220.0) +
                             0.28 * speedFactor);
                const double maxExtra =
                    (settings_.acceleration / 100.0) * 2.5;
                accel = 1.0 + maxExtra * (axis.streak * axis.streak);
            } else {
                axis.streak = 0.0;
            }
        }
        axis.lastTickMs = now;
        axis.remaining += signedDelta * accel;

        if (wasIdle) {
            animating_ = true;
            // Immediate initial kick (>= 10 ms equivalent) so tick 0 feels instant
            const double initialStepSec =
                std::max(frameInterval100ns_ / 10'000'000.0, 0.010);
            AdvanceAndEmit(initialStepSec);
            QueryPerformanceCounter(&lastStepQpc_);
            if (!vertical_.IsIdle() || !horizontal_.IsIdle()) {
                ScheduleTimer(frameInterval100ns_);
            } else {
                StopTimer();
            }
        }
    }

    void OnTimer() {
        if (!animating_) {
            return;
        }

        LARGE_INTEGER nowQpc{};
        QueryPerformanceCounter(&nowQpc);
        double dtSec = static_cast<double>(nowQpc.QuadPart - lastStepQpc_.QuadPart) /
                       static_cast<double>(qpcFreq_.QuadPart);
        lastStepQpc_ = nowQpc;
        dtSec = std::clamp(dtSec, 0.001, 0.05);

        AdvanceAndEmit(dtSec);

        if (!vertical_.IsIdle() || !horizontal_.IsIdle()) {
            LARGE_INTEGER afterQpc{};
            QueryPerformanceCounter(&afterQpc);
            const LONGLONG work100ns =
                ((afterQpc.QuadPart - nowQpc.QuadPart) * 10'000'000LL) /
                qpcFreq_.QuadPart;
            ScheduleTimer(frameInterval100ns_ - work100ns);
        } else {
            StopTimer();
        }
    }

   private:
    struct ModSettingsSnapshot {
        bool zoomPassthrough;
        bool disableInFullscreen;
    };

    ModSettingsSnapshot LoadHookSnapshot() const {
        return {zoomPassthrough_.load(std::memory_order_relaxed),
                disableInFullscreen_.load(std::memory_order_relaxed)};
    }

    SRWLOCK settingsLock_ = SRWLOCK_INIT;
    ModSettings settings_;
    std::atomic<bool> zoomPassthrough_{true};
    std::atomic<bool> disableInFullscreen_{true};
    std::atomic<bool> shiftHorizontal_{true};
    std::atomic<bool> hasExcludedApps_{false};
    std::atomic<uint64_t> settingsGeneration_{0};

    HANDLE timer_ = nullptr;
    LARGE_INTEGER qpcFreq_{};
    LARGE_INTEGER lastStepQpc_{};
    LONGLONG frameInterval100ns_ = 166'667;
    bool animating_ = false;
    bool selfElevated_ = false;

    ScrollAxisState vertical_;
    ScrollAxisState horizontal_;

    double DecayRatePerSecond() const {
        const double t =
            std::clamp((settings_.smoothness - 10) / 90.0, 0.0, 1.0);
        // Smoothness 10 -> 42/s (~90 ms), 65 -> 22.4/s (~180 ms), 100 -> 10/s (~400 ms)
        return 42.0 - t * 32.0;
    }

    int StepAxis(ScrollAxisState& axis, double decay) {
        if (axis.IsIdle()) {
            return 0;
        }
        const double step = axis.remaining * decay;
        axis.remaining -= step;
        axis.emitCarry += step;

        if (std::abs(axis.remaining) < 2.0) {
            axis.emitCarry += axis.remaining;
            axis.remaining = 0.0;
            const int finalSend = static_cast<int>(std::trunc(axis.emitCarry));
            axis.emitCarry = 0.0;
            return finalSend;
        }

        // Emit on every frame once at least 1.5 delta units are accumulated
        if (std::abs(axis.emitCarry) < 1.5) {
            return 0;
        }

        const int toSend = static_cast<int>(std::trunc(axis.emitCarry));
        axis.emitCarry -= toSend;
        return toSend;
    }

    void AdvanceAndEmit(double dtSec) {
        const double k = DecayRatePerSecond();
        const double decay = 1.0 - std::exp(-k * dtSec);

        const int vDelta = StepAxis(vertical_, decay);
        const int hDelta = StepAxis(horizontal_, decay);

        INPUT inputs[2]{};
        UINT count = 0;

        if (vDelta != 0) {
            inputs[count].type = INPUT_MOUSE;
            inputs[count].mi.dwFlags = MOUSEEVENTF_WHEEL;
            inputs[count].mi.mouseData = static_cast<DWORD>(vDelta);
            inputs[count].mi.dwExtraInfo = kInjectedExtraInfo;
            count++;
        }
        if (hDelta != 0) {
            inputs[count].type = INPUT_MOUSE;
            inputs[count].mi.dwFlags = MOUSEEVENTF_HWHEEL;
            inputs[count].mi.mouseData = static_cast<DWORD>(hDelta);
            inputs[count].mi.dwExtraInfo = kInjectedExtraInfo;
            count++;
        }

        if (count > 0) {
            SendInput(count, inputs, sizeof(INPUT));
        }
    }

    void ScheduleTimer(LONGLONG delay100ns) {
        if (!timer_) {
            return;
        }
        LARGE_INTEGER due{};
        due.QuadPart = -std::max<LONGLONG>(delay100ns, 1);
        SetWaitableTimer(timer_, &due, 0, nullptr, nullptr, FALSE);
    }

    void StopTimer() {
        if (timer_) {
            CancelWaitableTimer(timer_);
        }
        animating_ = false;
    }
};

////////////////////////////////////////////////////////////////////////////////
// Worker Thread, Low-Level Mouse Hook & Window Host

constexpr WCHAR kWindowClassName[] = L"WindhawkSmoothScrollHost_" WH_MOD_ID;

HANDLE g_physicsThread = nullptr;
HANDLE g_physicsReadyEvent = nullptr;
HWND g_physicsHwnd = nullptr;
bool g_physicsInitOk = false;

HANDLE g_hookThread = nullptr;
HANDLE g_hookReadyEvent = nullptr;
DWORD g_hookThreadId = 0;
HHOOK g_mouseHook = nullptr;
bool g_hookInitOk = false;

HANDLE g_inspectThread = nullptr;
HANDLE g_inspectReadyEvent = nullptr;

SmoothScrollController* g_controller = nullptr;
SRWLOCK g_pendingSettingsLock = SRWLOCK_INIT;
std::unique_ptr<ModSettings> g_pendingSettings;

bool g_selfElevated = false;

// Tick of the last low-level hook call (any mouse event). The watchdog uses it
// to notice that Windows has silently removed the hook.
std::atomic<ULONGLONG> g_lastHookCallMs{0};

// Wheel ticks handed to the physics thread and not processed yet. If that
// thread ever stalls, the hook stops swallowing wheel events (so scrolling
// falls back to the native behavior) instead of making the wheel go dead.
std::atomic<int> g_pendingWheelTicks{0};
constexpr int kMaxPendingWheelTicks = 64;

LRESULT CALLBACK LowLevelMouseProc(int nCode, WPARAM wParam, LPARAM lParam) {
    // This callback sits in the system's input path: everything in it must be
    // quick and must never wait on another thread or process.
    if (nCode == HC_ACTION) {
        g_lastHookCallMs.store(GetTickCount64(), std::memory_order_relaxed);
    }
    if (nCode == HC_ACTION &&
        (wParam == WM_MOUSEWHEEL || wParam == WM_MOUSEHWHEEL) &&
        g_controller && g_physicsHwnd) {
        const auto* hs = reinterpret_cast<const MSLLHOOKSTRUCT*>(lParam);
        // Never intercept our own (or another injector's) wheel events
        if ((hs->flags & LLMHF_INJECTED) ||
            hs->dwExtraInfo == kInjectedExtraInfo) {
            return CallNextHookEx(g_mouseHook, nCode, wParam, lParam);
        }

        const SHORT rawDelta = static_cast<SHORT>(HIWORD(hs->mouseData));
        // Pass through zero deltas and Precision Touchpad / sub-detent streams
        if (rawDelta == 0 || (rawDelta % WHEEL_DELTA) != 0) {
            return CallNextHookEx(g_mouseHook, nCode, wParam, lParam);
        }

        if (g_pendingWheelTicks.load(std::memory_order_relaxed) >=
            kMaxPendingWheelTicks) {
            return CallNextHookEx(g_mouseHook, nCode, wParam, lParam);
        }

        if (g_controller->ShouldBypassHook(hs->pt)) {
            return CallNextHookEx(g_mouseHook, nCode, wParam, lParam);
        }

        bool horizontal = (wParam == WM_MOUSEHWHEEL);
        SHORT effectiveDelta = rawDelta;
        if (!horizontal && g_controller->IsShiftHorizontalEnabled() &&
            (GetAsyncKeyState(VK_SHIFT) & 0x8000)) {
            horizontal = true;
            // Shift + Wheel Down (rawDelta < 0) scrolls right (HWHEEL > 0)
            effectiveDelta =
                rawDelta == -32768 ? 32767 : static_cast<SHORT>(-rawDelta);
        }

        const WPARAM packedAxis = horizontal ? 1 : 0;
        const LPARAM packedDelta =
            static_cast<LPARAM>(static_cast<USHORT>(effectiveDelta));
        g_pendingWheelTicks.fetch_add(1, std::memory_order_relaxed);
        if (PostMessageW(g_physicsHwnd, WM_APP_WHEEL_TICK, packedAxis,
                         packedDelta)) {
            return 1;
        }
        g_pendingWheelTicks.fetch_sub(1, std::memory_order_relaxed);
    }
    return CallNextHookEx(g_mouseHook, nCode, wParam, lParam);
}

LRESULT CALLBACK PhysicsWindowProc(HWND hwnd,
                                   UINT msg,
                                   WPARAM wParam,
                                   LPARAM lParam) {
    switch (msg) {
        case WM_APP_WHEEL_TICK:
            g_pendingWheelTicks.fetch_sub(1, std::memory_order_relaxed);
            if (g_controller) {
                POINT pt{};
                GetCursorPos(&pt);
                const bool horizontal = (wParam != 0);
                const SHORT delta =
                    static_cast<SHORT>(static_cast<USHORT>(lParam));
                g_controller->OnWheelTick(horizontal, delta, pt);
            }
            return 0;

        case WM_APP_SETTINGS_CHANGED: {
            std::unique_ptr<ModSettings> next;
            AcquireSRWLockExclusive(&g_pendingSettingsLock);
            next = std::move(g_pendingSettings);
            ReleaseSRWLockExclusive(&g_pendingSettingsLock);
            if (g_controller && next) {
                g_controller->OnSettingsChanged(*next);
            }
            return 0;
        }

        case WM_CLOSE:
            DestroyWindow(hwnd);
            return 0;

        case WM_DESTROY:
            PostQuitMessage(0);
            return 0;
    }
    return DefWindowProcW(hwnd, msg, wParam, lParam);
}

// Windows silently removes a low-level hook whose callback did not return in
// time (LowLevelHooksTimeout) - for example after the system stalled for a
// moment - and gives the application no notification. Without this watchdog
// smooth scrolling then stayed off until Windhawk was restarted.
//
// Runs on the hook thread every couple of seconds. The hook sees every mouse
// move, so "the cursor moved but the hook was not called" for two consecutive
// periods means the hook is gone, and it is installed again.
void HookWatchdogTick() {
    static POINT s_lastPos{};
    static ULONGLONG s_lastTickMs = 0;
    static ULONGLONG s_lastReinstallMs = 0;
    static int s_silentPeriods = 0;

    POINT pos{};
    if (!GetCursorPos(&pos)) {
        return;  // Not on the input desktop (lock screen, UAC prompt).
    }

    const ULONGLONG now = GetTickCount64();
    const ULONGLONG prevTickMs = s_lastTickMs;
    const bool moved =
        prevTickMs != 0 && (pos.x != s_lastPos.x || pos.y != s_lastPos.y);
    const bool hookCalled =
        g_lastHookCallMs.load(std::memory_order_relaxed) >= prevTickMs;
    s_lastPos = pos;
    s_lastTickMs = now;

    if (!moved || hookCalled) {
        s_silentPeriods = 0;
        return;
    }
    if (++s_silentPeriods < 2) {
        return;
    }
    s_silentPeriods = 0;

    if (now - s_lastReinstallMs < 10000) {
        return;
    }
    // Input aimed at an elevated window (e.g. Task Manager) is legitimately
    // hidden from a non-elevated hook; that is not a lost hook.
    if (!g_selfElevated &&
        (IsWindowProcessElevated(GetForegroundWindow()) ||
         IsWindowProcessElevated(WindowFromPoint(pos)))) {
        return;
    }
    s_lastReinstallMs = now;

    HHOOK fresh = SetWindowsHookExW(WH_MOUSE_LL, LowLevelMouseProc,
                                    GetModuleHandleW(nullptr), 0);
    if (!fresh) {
        Wh_Log(L"Hook watchdog: re-install failed: %lu", GetLastError());
        return;
    }
    HHOOK stale = g_mouseHook;
    g_mouseHook = fresh;
    if (stale) {
        UnhookWindowsHookEx(stale);  // Fails if Windows already removed it.
    }
    Wh_Log(L"Hook watchdog: mouse hook was not being called, re-installed");
}

DWORD WINAPI HookThreadProc(LPVOID) {
    SetThreadDpiAwarenessContext(DPI_AWARENESS_CONTEXT_PER_MONITOR_AWARE_V2);

    // Ensure a message queue exists before signalling or SetWindowsHookEx
    MSG dummy{};
    PeekMessageW(&dummy, nullptr, WM_USER, WM_USER, PM_NOREMOVE);

    HINSTANCE inst = GetModuleHandleW(nullptr);
    g_mouseHook = SetWindowsHookExW(WH_MOUSE_LL, LowLevelMouseProc, inst, 0);
    if (!g_mouseHook) {
        Wh_Log(L"SetWindowsHookExW(WH_MOUSE_LL) failed: %lu", GetLastError());
        SetEvent(g_hookReadyEvent);
        return 1;
    }

    // Every mouse event in the system waits for this thread. Its callback is
    // tiny, so let it preempt ordinary work: at normal priority a busy CPU
    // makes the whole pointer lag and can get the hook removed for timing out.
    SetThreadPriority(GetCurrentThread(), THREAD_PRIORITY_TIME_CRITICAL);

    const UINT_PTR watchdogTimer = SetTimer(nullptr, 0, 2000, nullptr);

    g_hookInitOk = true;
    SetEvent(g_hookReadyEvent);

    // Dedicated hook pump: never calls SendInput or blocks on timers
    MSG msg{};
    while (GetMessageW(&msg, nullptr, 0, 0) > 0) {
        if (!msg.hwnd && msg.message == WM_TIMER && watchdogTimer &&
            msg.wParam == watchdogTimer) {
            HookWatchdogTick();
            continue;
        }
        TranslateMessage(&msg);
        DispatchMessageW(&msg);
    }

    if (watchdogTimer) {
        KillTimer(nullptr, watchdogTimer);
    }
    if (g_mouseHook) {
        UnhookWindowsHookEx(g_mouseHook);
        g_mouseHook = nullptr;
    }
    return 0;
}

// Runs the checks that may block on the shell, away from the input path.
DWORD WINAPI InspectThreadProc(LPVOID) {
    MSG msg{};
    PeekMessageW(&msg, nullptr, WM_USER, WM_USER, PM_NOREMOVE);
    g_inspectThreadId.store(GetCurrentThreadId(), std::memory_order_release);
    SetEvent(g_inspectReadyEvent);

    while (GetMessageW(&msg, nullptr, 0, 0) > 0) {
        if (!msg.hwnd && msg.message == WM_APP_INSPECT_SHELL) {
            const HWND root =
                g_shellInspectRoot.load(std::memory_order_acquire);
            const uint64_t gen =
                g_shellInspectGen.load(std::memory_order_acquire);
            const bool bypass = ShellReportsFullscreenOrPresentation() &&
                                root == GetForegroundWindow();
            g_bypassCache.Store(root, gen, bypass, GetTickCount64());
            g_shellInspectPending.store(false, std::memory_order_release);
            continue;
        }
        DispatchMessageW(&msg);
    }

    g_inspectThreadId.store(0, std::memory_order_release);
    return 0;
}

DWORD WINAPI PhysicsThreadProc(LPVOID param) {
    std::unique_ptr<ModSettings> initialSettings(
        reinterpret_cast<ModSettings*>(param));

    SetThreadDpiAwarenessContext(DPI_AWARENESS_CONTEXT_PER_MONITOR_AWARE_V2);

    HINSTANCE inst = GetModuleHandleW(nullptr);
    WNDCLASSEXW wc = {};
    wc.cbSize = sizeof(wc);
    wc.lpfnWndProc = PhysicsWindowProc;
    wc.hInstance = inst;
    wc.lpszClassName = kWindowClassName;
    if (!RegisterClassExW(&wc)) {
        Wh_Log(L"RegisterClassExW failed: %lu", GetLastError());
        SetEvent(g_physicsReadyEvent);
        return 1;
    }

    HWND hwnd = CreateWindowExW(0, kWindowClassName, L"", 0, 0, 0, 0, 0,
                                HWND_MESSAGE, nullptr, inst, nullptr);
    if (!hwnd) {
        Wh_Log(L"CreateWindowExW failed: %lu", GetLastError());
        UnregisterClassW(kWindowClassName, inst);
        SetEvent(g_physicsReadyEvent);
        return 1;
    }

    // Emits the animation frames; keep it ahead of ordinary background work
    // so scrolling stays smooth while the CPU is busy.
    SetThreadPriority(GetCurrentThread(), THREAD_PRIORITY_HIGHEST);

    SmoothScrollController controller;
    controller.SetSettings(*initialSettings);
    initialSettings.reset();

    if (!controller.Init(g_selfElevated)) {
        DestroyWindow(hwnd);
        UnregisterClassW(kWindowClassName, inst);
        SetEvent(g_physicsReadyEvent);
        return 1;
    }

    g_controller = &controller;
    g_physicsHwnd = hwnd;
    g_physicsInitOk = true;
    SetEvent(g_physicsReadyEvent);

    const HANDLE timer = controller.TimerHandle();
    bool running = true;
    while (running) {
        MSG msg{};
        while (PeekMessageW(&msg, nullptr, 0, 0, PM_REMOVE)) {
            if (msg.message == WM_QUIT) {
                running = false;
                break;
            }
            TranslateMessage(&msg);
            DispatchMessageW(&msg);
        }
        if (!running) {
            break;
        }
        const DWORD waitRes = MsgWaitForMultipleObjectsEx(
            1, &timer, INFINITE, QS_ALLINPUT, MWMO_INPUTAVAILABLE);
        if (waitRes == WAIT_OBJECT_0) {
            controller.OnTimer();
        } else if (waitRes != WAIT_OBJECT_0 + 1) {
            break;
        }
    }

    g_physicsHwnd = nullptr;
    g_controller = nullptr;
    controller.Shutdown();
    UnregisterClassW(kWindowClassName, inst);
    return 0;
}

}  // namespace

////////////////////////////////////////////////////////////////////////////////
// Windhawk Tool Mod Callbacks

BOOL WhTool_ModInit() {
    g_physicsReadyEvent = CreateEventW(nullptr, TRUE, FALSE, nullptr);
    g_hookReadyEvent = CreateEventW(nullptr, TRUE, FALSE, nullptr);
    if (!g_physicsReadyEvent || !g_hookReadyEvent) {
        if (g_physicsReadyEvent) {
            CloseHandle(g_physicsReadyEvent);
            g_physicsReadyEvent = nullptr;
        }
        if (g_hookReadyEvent) {
            CloseHandle(g_hookReadyEvent);
            g_hookReadyEvent = nullptr;
        }
        return FALSE;
    }

    g_selfElevated = IsCurrentProcessElevated();

    // Optional helper: without it the mod still works, it just cannot ask the
    // shell about fullscreen apps that are not detectable locally.
    g_inspectReadyEvent = CreateEventW(nullptr, TRUE, FALSE, nullptr);
    if (g_inspectReadyEvent) {
        g_inspectThread =
            CreateThread(nullptr, 0, InspectThreadProc, nullptr, 0, nullptr);
        if (g_inspectThread) {
            WaitForSingleObject(g_inspectReadyEvent, INFINITE);
        }
        CloseHandle(g_inspectReadyEvent);
        g_inspectReadyEvent = nullptr;
    }

    auto* initialSettings = new ModSettings(LoadModSettings());
    g_physicsInitOk = false;
    g_physicsThread =
        CreateThread(nullptr, 0, PhysicsThreadProc, initialSettings, 0, nullptr);
    if (!g_physicsThread) {
        delete initialSettings;
        CloseHandle(g_physicsReadyEvent);
        CloseHandle(g_hookReadyEvent);
        g_physicsReadyEvent = nullptr;
        g_hookReadyEvent = nullptr;
        return FALSE;
    }

    WaitForSingleObject(g_physicsReadyEvent, INFINITE);
    CloseHandle(g_physicsReadyEvent);
    g_physicsReadyEvent = nullptr;

    if (!g_physicsInitOk) {
        WaitForSingleObject(g_physicsThread, INFINITE);
        CloseHandle(g_physicsThread);
        g_physicsThread = nullptr;
        CloseHandle(g_hookReadyEvent);
        g_hookReadyEvent = nullptr;
        return FALSE;
    }

    g_hookInitOk = false;
    g_hookThread = CreateThread(nullptr, 0, HookThreadProc, nullptr, 0,
                                &g_hookThreadId);
    if (!g_hookThread) {
        CloseHandle(g_hookReadyEvent);
        g_hookReadyEvent = nullptr;
        PostMessageW(g_physicsHwnd, WM_CLOSE, 0, 0);
        WaitForSingleObject(g_physicsThread, INFINITE);
        CloseHandle(g_physicsThread);
        g_physicsThread = nullptr;
        return FALSE;
    }

    WaitForSingleObject(g_hookReadyEvent, INFINITE);
    CloseHandle(g_hookReadyEvent);
    g_hookReadyEvent = nullptr;

    if (!g_hookInitOk) {
        WaitForSingleObject(g_hookThread, INFINITE);
        CloseHandle(g_hookThread);
        g_hookThread = nullptr;
        g_hookThreadId = 0;
        PostMessageW(g_physicsHwnd, WM_CLOSE, 0, 0);
        WaitForSingleObject(g_physicsThread, INFINITE);
        CloseHandle(g_physicsThread);
        g_physicsThread = nullptr;
        return FALSE;
    }

    Wh_Log(L"Smooth Scroll initialized");
    return TRUE;
}

void WhTool_ModSettingsChanged() {
    if (!g_physicsHwnd) {
        return;
    }
    auto next = std::make_unique<ModSettings>(LoadModSettings());
    AcquireSRWLockExclusive(&g_pendingSettingsLock);
    g_pendingSettings = std::move(next);
    ReleaseSRWLockExclusive(&g_pendingSettingsLock);
    PostMessageW(g_physicsHwnd, WM_APP_SETTINGS_CHANGED, 0, 0);
}

void WhTool_ModUninit() {
    if (g_hookThreadId != 0) {
        PostThreadMessageW(g_hookThreadId, WM_QUIT, 0, 0);
    }
    if (g_hookThread) {
        WaitForSingleObject(g_hookThread, 5000);
        CloseHandle(g_hookThread);
        g_hookThread = nullptr;
        g_hookThreadId = 0;
    }
    if (g_inspectThread) {
        // Only touches globals, so it is fine if it is still stuck in a shell
        // call when the process exits.
        if (DWORD tid = g_inspectThreadId.load(std::memory_order_acquire)) {
            PostThreadMessageW(tid, WM_QUIT, 0, 0);
        }
        WaitForSingleObject(g_inspectThread, 1000);
        CloseHandle(g_inspectThread);
        g_inspectThread = nullptr;
    }
    if (g_physicsHwnd) {
        PostMessageW(g_physicsHwnd, WM_CLOSE, 0, 0);
    }
    if (g_physicsThread) {
        WaitForSingleObject(g_physicsThread, 5000);
        CloseHandle(g_physicsThread);
        g_physicsThread = nullptr;
    }
    AcquireSRWLockExclusive(&g_pendingSettingsLock);
    g_pendingSettings.reset();
    ReleaseSRWLockExclusive(&g_pendingSettingsLock);
    Wh_Log(L"Smooth Scroll uninitialized");
}

////////////////////////////////////////////////////////////////////////////////
// Windhawk Tool Mod Process Runner

bool g_isToolModProcessLauncher = false;
HANDLE g_toolModProcessMutex = nullptr;

void WINAPI EntryPoint_Hook() {
    Wh_Log(L">");
    ExitThread(0);
}

BOOL Wh_ModInit() {
    DWORD sessionId = 0;
    if (ProcessIdToSessionId(GetCurrentProcessId(), &sessionId) &&
        sessionId == 0) {
        return FALSE;
    }

    bool isExcluded = false;
    bool isToolModProcess = false;
    bool isCurrentToolModProcess = false;
    int argc = 0;
    LPWSTR* argv = CommandLineToArgvW(GetCommandLineW(), &argc);
    if (!argv) {
        return FALSE;
    }

    for (int i = 1; i < argc; i++) {
        if (wcscmp(argv[i], L"-service") == 0 ||
            wcscmp(argv[i], L"-service-start") == 0 ||
            wcscmp(argv[i], L"-service-stop") == 0) {
            isExcluded = true;
            break;
        }
    }

    for (int i = 1; i < argc - 1; i++) {
        if (wcscmp(argv[i], L"-tool-mod") == 0) {
            isToolModProcess = true;
            if (wcscmp(argv[i + 1], WH_MOD_ID) == 0) {
                isCurrentToolModProcess = true;
            }
            break;
        }
    }

    LocalFree(argv);

    if (isExcluded) {
        return FALSE;
    }

    if (isCurrentToolModProcess) {
        g_toolModProcessMutex =
            CreateMutexW(nullptr, TRUE, L"windhawk-tool-mod_" WH_MOD_ID);
        if (!g_toolModProcessMutex || GetLastError() == ERROR_ALREADY_EXISTS) {
            ExitProcess(1);
        }

        if (!WhTool_ModInit()) {
            ExitProcess(1);
        }

        auto* dosHeader =
            reinterpret_cast<IMAGE_DOS_HEADER*>(GetModuleHandleW(nullptr));
        auto* ntHeaders = reinterpret_cast<IMAGE_NT_HEADERS*>(
            reinterpret_cast<BYTE*>(dosHeader) + dosHeader->e_lfanew);
        void* entryPoint = reinterpret_cast<BYTE*>(dosHeader) +
                           ntHeaders->OptionalHeader.AddressOfEntryPoint;

        Wh_SetFunctionHook(entryPoint, reinterpret_cast<void*>(EntryPoint_Hook),
                           nullptr);
        return TRUE;
    }

    if (isToolModProcess) {
        return FALSE;
    }

    g_isToolModProcessLauncher = true;
    return TRUE;
}

void Wh_ModAfterInit() {
    if (!g_isToolModProcessLauncher) {
        return;
    }

    WCHAR currentProcessPath[MAX_PATH];
    switch (GetModuleFileNameW(nullptr, currentProcessPath,
                               ARRAYSIZE(currentProcessPath))) {
        case 0:
        case ARRAYSIZE(currentProcessPath):
            return;
    }

    WCHAR commandLine[MAX_PATH + 64];
    swprintf_s(commandLine, L"\"%s\" -tool-mod \"%s\"", currentProcessPath,
               WH_MOD_ID);

    HMODULE kernelModule = GetModuleHandleW(L"kernelbase.dll");
    if (!kernelModule) {
        kernelModule = GetModuleHandleW(L"kernel32.dll");
        if (!kernelModule) {
            return;
        }
    }

    using CreateProcessInternalW_t = BOOL(WINAPI*)(
        HANDLE, LPCWSTR, LPWSTR, LPSECURITY_ATTRIBUTES, LPSECURITY_ATTRIBUTES,
        BOOL, DWORD, LPVOID, LPCWSTR, LPSTARTUPINFOW, LPPROCESS_INFORMATION,
        PHANDLE);
    auto pCreateProcessInternalW = reinterpret_cast<CreateProcessInternalW_t>(
        GetProcAddress(kernelModule, "CreateProcessInternalW"));
    if (!pCreateProcessInternalW) {
        return;
    }

    STARTUPINFOW si = {};
    si.cb = sizeof(si);
    si.dwFlags = STARTF_FORCEOFFFEEDBACK;
    PROCESS_INFORMATION pi{};
    if (pCreateProcessInternalW(nullptr, currentProcessPath, commandLine,
                                nullptr, nullptr, FALSE, NORMAL_PRIORITY_CLASS,
                                nullptr, nullptr, &si, &pi, nullptr)) {
        CloseHandle(pi.hProcess);
        CloseHandle(pi.hThread);
    }
}

void Wh_ModSettingsChanged() {
    if (g_isToolModProcessLauncher) {
        return;
    }
    WhTool_ModSettingsChanged();
}

void Wh_ModUninit() {
    if (g_isToolModProcessLauncher) {
        return;
    }
    WhTool_ModUninit();
    ExitProcess(0);
}
