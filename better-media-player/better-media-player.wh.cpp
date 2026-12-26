// ==WindhawkMod==
// @id              better-media-player
// @name            Better Media Player
// @description     Lightweight Windows 11 taskbar media player & synced lyrics bar with SMTC, VLC, and MPC-HC/K-Lite support, clickable/draggable lyrics seeking, queue popup, and multi-monitor fullscreen auto-switching.
// @version         1.0.0
// @include         explorer.exe
// @architecture    x86-64
// @compilerOptions -lole32 -loleaut32 -lruntimeobject -luuid -luser32 -lwindowsapp -lshell32 -lshlwapi -lshcore -lwinhttp -lws2_32 -ldwmapi -lwindowscodecs
// ==/WindhawkMod==

// ==WindhawkModReadme==
/*
# Better Media Player

A lightweight, event-driven Windows 11 taskbar media player and synced lyrics bar.

## Features

- **Media Info & Controls**: Album art, track title, artist, and Previous / Play-Pause / Next buttons right on your taskbar.
- **Multi-Player Support**:
  - **YouTube Music / Browsers / Spotify / Windows Apps** via Windows SMTC (`GlobalSystemMediaTransportControls`).
  - **VLC Media Player** (`vlc.exe`): automatic window & title detection + `WM_APPCOMMAND` controls out of the box, plus full seekbar, live time, and playlist queue when VLC's Web interface (`127.0.0.1:8080`) is enabled.
  - **MPC-HC / K-Lite Codec Pack / MPC-BE** (`mpc-hc64.exe`, `mpc-hc.exe`, `mpc-be64.exe`): automatic detection, status-bar time/state reading, `WM_COMMAND` controls out of the box, plus full seekbar & folder/playlist queue when MPC-HC's Web interface is enabled.
- **Synced Lyrics (YouTube Music & Local Files)**:
  - Smart YouTube Music title/channel normalization with **LRCLIB** synced LRC lookup and in-memory caching, and YouTube Music's own lyrics (LyricFind / Musixmatch) and NetEase as further sources.
  - Automatic local `.lrc` / `.srt` sidecar file loading for local VLC / MPC-HC media files.
  - Hindi and Punjabi lyrics in English letters (Hinglish): a romanized version when there is one, else converted automatically (can be turned off).
  - Optional YouTube Music companion userscript (`ytm-bridge.user.js`) over `127.0.0.1` for live **Up Next Queue** and YouTube Music's own lyrics when available.
- **Clickable & Draggable Lyrics**:
  - **Drag right** on the taskbar lyrics bar to step to the **previous line** and seek the song there; **drag left** to step to the **next line**.
  - **Click** the lyrics bar (or song info) to open the **Lyrics & Queue Popup**, where **clicking any lyric line seeks the song** to that line and **clicking a queue item jumps to it** (when supported).
- **Multi-Monitor & Fullscreen Auto-Switching**:
  - Independently place the **Media Player** and **Lyrics** on **Monitor 1**, **Monitor 2**, or **Both**.
  - When **Auto-move away from fullscreen apps** is enabled, any fullscreen game/video on Monitor 1 automatically moves the player & lyrics to Monitor 2 (and vice versa: `1 <-> 2`), restoring when fullscreen exits.
*/
// ==/WindhawkModReadme==

// ==WindhawkModSettings==
/*
- playerMonitor: monitor1
  $name: Media player monitor
  $description: Which monitor displays the media player widget.
  $options:
  - monitor1: Monitor 1
  - monitor2: Monitor 2
  - both: Both monitors (1 & 2)
  - all: All monitors
  - hidden: Hidden
- lyricsMonitor: monitor1
  $name: Lyrics monitor
  $description: Which monitor displays the synced lyrics bar.
  $options:
  - monitor1: Monitor 1
  - monitor2: Monitor 2
  - both: Both monitors (1 & 2)
  - all: All monitors
  - hidden: Hidden
- autoMoveOnFullscreen: true
  $name: Auto-move away from fullscreen apps (1 <-> 2)
  $description: >-
    Automatically moves the media player and lyrics to another connected
    non-fullscreen monitor whenever a fullscreen app or video is active on their
    assigned monitor, and restores them when fullscreen exits.
- hideIfAllFullscreen: true
  $name: Hide if all monitors are fullscreen
  $description: Hide widgets if every available monitor currently has a fullscreen app.
- playerPosition: tray_left
  $name: Media player position
  $options:
  - tray_left: Left of system tray (recommended)
  - taskbar_right: Taskbar right side
  - taskbar_left: Taskbar left edge
- lyricsPosition: taskbar_left
  $name: Lyrics bar position
  $options:
  - taskbar_left: Taskbar left edge (recommended)
  - tray_left: Left of system tray
- hideWhenIdle: true
  $name: Hide when nothing is playing
  $description: Hide the media player and lyrics bar when no active media is detected.
- idleHideDelaySeconds: 3
  $name: Idle hide delay (seconds)
  $description: Wait this many seconds after playback stops/closes before hiding (0-60).
- enableSmtc: true
  $name: Enable Windows SMTC (YouTube Music / Browsers / Spotify)
- enableVlc: true
  $name: Enable VLC Media Player detection & controls
- vlcHttpPort: 8080
  $name: VLC Web HTTP interface port (optional, for seek & queue)
  $description: >-
    If VLC Web interface is enabled (Tools -> Preferences -> All -> Interface ->
    Main interfaces -> Web), enables live position, seek, and playlist queue.
- vlcHttpPassword: ""
  $name: VLC Web HTTP password (optional)
- enableMpcHc: true
  $name: Enable MPC-HC / K-Lite / MPC-BE detection & controls
- mpcHttpPort: 0
  $name: MPC-HC Web interface port (0 = auto-detect from registry / 13579)
- enableBrowserBridge: true
  $name: Enable local YouTube Music bridge (127.0.0.1)
  $description: >-
    Accepts live Up Next Queue and YouTube Music lyrics from the optional
    ytm-bridge.user.js companion userscript.
- browserBridgePort: 29741
  $name: Browser bridge local port
- enableLyrics: true
  $name: Enable lyrics bar
- lyricsOnlineLookup: true
  $name: Fetch synced lyrics online (LRCLIB)
  $description: Looks up synced LRC lyrics on lrclib.net for the current track.
- youtubeMusicLyrics: true
  $name: YouTube Music lyrics (LyricFind / Musixmatch)
  $description: >-
    Also looks for the lyrics that YouTube Music shows, when LRCLIB has no synced
    match in the preferred script. Works for songs from any player and needs no
    account. This is an unofficial interface, so it may stop working some day.
- neteaseLyricsMode: auto
  $name: Fallback lyrics lookup (NetEase Cloud Music)
  $description: Queries NetEase Cloud Music when the services above have no synced match in the preferred script.
  $options:
  - auto: Enabled (recommended)
  - off: Disabled
- lyricsScript: romanized
  $name: Preferred lyrics script
  $description: >-
    For songs in Hindi, Punjabi and other languages with their own script.
    The other script is used when the preferred one is not available.
  $options:
  - romanized: English letters (Hinglish / romanized)
  - original: Original script
- convertLyrics: true
  $name: Convert Hindi and Punjabi lyrics to English letters
  $description: >-
    When nobody wrote a romanized version of a song, its lyrics are converted
    automatically. The original stays available in the lyrics popup. Has no
    effect when the original script is preferred.
- musixmatchToken: ""
  $name: Musixmatch user token (optional)
  $description: >-
    Optional apic-desktop Musixmatch usertoken to include Musixmatch synced lyrics
    as an additional source (Musixmatch blocks anonymous tokens without one).
- lyricsDragSeek: true
  $name: Drag lyrics bar left/right to seek lines
  $description: Drag right to go to previous lyric line, drag left to go to next line. The song seeks when you release the button.
- lyricsDragThresholdPx: 32
  $name: Drag distance per lyric line (px)
- lyricsWheelSeek: true
  $name: Mouse wheel over lyrics steps previous/next line
- lyricsMaxWidth: 420
  $name: Lyrics bar max width (px)
- lyricsFontSize: 13
  $name: Lyrics font size (px)
- playerMaxWidth: 300
  $name: Media player max width (px)
- showAlbumArt: true
  $name: Show album art
- artworkOnlineMode: auto
  $name: Fetch album art online (iTunes / Deezer fallback)
  $description: Downloads high-res cover art automatically when the browser/player provides no artwork.
  $options:
  - auto: Enabled (recommended)
  - off: Disabled
- showArtist: true
  $name: Show artist / time subtitle
- taskbarSeek10Mode: show
  $name: Show -10s / +10s seek buttons
  $description: Controls where the -10s and +10s jump buttons appear.
  $options:
  - show: Show on taskbar & popup (recommended)
  - popup_only: Show in Media Overview popup only
- backgroundStyle: subtle
  $name: Widget background style
  $options:
  - subtle: Subtle transparent hover pill (recommended)
  - pill: Translucent pill
  - transparent: Always transparent
*/
// ==/WindhawkModSettings==

#ifndef NOMINMAX
#define NOMINMAX
#endif
#ifndef _WIN32_WINNT
#define _WIN32_WINNT 0x0A00
#endif
#ifndef NTDDI_VERSION
#define NTDDI_VERSION 0x0A000000
#endif

#include <winsock2.h>
#include <ws2tcpip.h>
#include <windows.h>
#include <winhttp.h>
#include <dwmapi.h>
#include <shellapi.h>
#include <shcore.h>
#include <shlwapi.h>
#include <wincodec.h>
#include <robuffer.h>

#include <windhawk_utils.h>

#include <algorithm>
#include <atomic>
#include <chrono>
#include <cmath>
#include <cstdint>
#include <cwctype>
#include <deque>
#include <filesystem>
#include <fstream>
#include <functional>
#include <list>
#include <map>
#include <memory>
#include <mutex>
#include <optional>
#include <set>
#include <sstream>
#include <string>
#include <string_view>
#include <tuple>
#include <unordered_map>
#include <utility>
#include <vector>

#undef GetCurrentTime

#include <winrt/Windows.Foundation.Collections.h>
#include <winrt/Windows.Foundation.h>
#include <winrt/Windows.Media.Control.h>
#include <winrt/Windows.Storage.Streams.h>
#include <winrt/Windows.System.h>
#include <winrt/Windows.UI.Core.h>
#include <winrt/Windows.UI.Input.h>
#include <winrt/Windows.UI.Text.h>
#include <winrt/Windows.UI.ViewManagement.h>
#include <winrt/Windows.UI.Xaml.Automation.h>
#include <winrt/Windows.UI.Xaml.Controls.Primitives.h>
#include <winrt/Windows.UI.Xaml.Controls.h>
#include <winrt/Windows.UI.Xaml.Input.h>
#include <winrt/Windows.UI.Xaml.Interop.h>
#include <winrt/Windows.UI.Xaml.Media.Animation.h>
#include <winrt/Windows.UI.Xaml.Media.Imaging.h>
#include <winrt/Windows.UI.Xaml.Media.h>
#include <winrt/Windows.UI.Xaml.Shapes.h>
#include <winrt/Windows.UI.Xaml.h>
#include <winrt/Windows.UI.h>
#include <winrt/base.h>

namespace Control = winrt::Windows::Media::Control;
namespace Streams = winrt::Windows::Storage::Streams;
namespace ViewManagement = winrt::Windows::UI::ViewManagement;
using namespace winrt::Windows::UI::Xaml;

namespace {

// ============================================================================
// Constants & Settings
// ============================================================================

constexpr wchar_t MOD_PREFIX[] = L"BMP_";
constexpr wchar_t PLAYER_GRID_NAME[] = L"BMP_PlayerContainer";
constexpr wchar_t LYRICS_GRID_NAME[] = L"BMP_LyricsContainer";

enum class MonitorTarget {
    Monitor1,
    Monitor2,
    Both,
    All,
    Hidden,
};

enum class PlayerPlacement {
    TrayLeft,
    TaskbarRight,
    TaskbarLeft,
};

enum class LyricsPlacement {
    TaskbarLeft,
    TrayLeft,
};

enum class BgStyle {
    Subtle,
    Pill,
    Transparent,
};

struct Settings {
    MonitorTarget playerMonitor = MonitorTarget::Monitor1;
    MonitorTarget lyricsMonitor = MonitorTarget::Monitor1;
    bool autoMoveOnFullscreen = true;
    bool hideIfAllFullscreen = true;
    PlayerPlacement playerPosition = PlayerPlacement::TrayLeft;
    LyricsPlacement lyricsPosition = LyricsPlacement::TaskbarLeft;

    bool hideWhenIdle = true;
    int idleHideDelaySeconds = 3;

    bool enableSmtc = true;
    bool enableVlc = true;
    int vlcHttpPort = 8080;
    std::wstring vlcHttpPassword;
    bool enableMpcHc = true;
    int mpcHttpPort = 0;
    bool enableBrowserBridge = true;
    int browserBridgePort = 29741;

    bool enableLyrics = true;
    bool lyricsOnlineLookup = true;
    bool youtubeMusicLyrics = true;
    bool enableNeteaseLyrics = true;
    bool preferRomanizedLyrics = true;
    bool convertLyrics = true;
    std::wstring musixmatchToken;
    bool lyricsDragSeek = true;
    int lyricsDragThresholdPx = 32;
    bool lyricsWheelSeek = true;
    int lyricsMaxWidth = 420;
    int lyricsFontSize = 13;

    int playerMaxWidth = 300;
    bool showAlbumArt = true;
    bool fetchArtworkOnline = true;
    bool showArtist = true;
    bool showTaskbarSeek10 = true;
    BgStyle backgroundStyle = BgStyle::Subtle;
};

Settings g_settings;
std::mutex g_settingsMutex;

std::atomic<bool> g_taskbarViewDllLoaded{false};
std::atomic<bool> g_unloading{false};

Settings GetSettingsSnapshot() {
    std::lock_guard<std::mutex> lock(g_settingsMutex);
    return g_settings;
}

// ============================================================================
// Thread & Unload Safety Plumbing
// ============================================================================
//
// Everything that runs outside the taskbar UI threads goes through the helpers
// below, so that the mod can be unloaded (or the process can exit) at any time
// without leaving code running inside an unmapped DLL:
//   - No std::thread object is kept in a global. A joinable std::thread that is
//     destroyed at process exit calls std::terminate(), which used to crash
//     every exiting explorer.exe process.
//   - Every worker thread holds its own reference to this module and releases
//     it with FreeLibraryAndExitThread().
//   - Counters let Wh_ModUninit wait until all asynchronous work has finished.

HANDLE g_stopEvent = nullptr;        // Manual-reset, signaled while unloading.
HANDLE g_workerWakeEvent = nullptr;  // Auto-reset, wakes the coordinator.
std::atomic<int> g_modThreads{0};  // All threads, including the tasks below.
std::atomic<int> g_backgroundTasks{0};
std::atomic<int> g_callbacksInFlight{0};
std::atomic<bool> g_unloadIncomplete{false};

enum : uint32_t {
    kWakeFull = 1,    // Re-evaluate media sources and layout.
    kWakeLayout = 2,  // Only re-check monitors / fullscreen windows.
};
std::atomic<uint32_t> g_wakeReasons{0};
std::atomic<ULONGLONG> g_wakeAtTick{0};

void WakeCoordinator() {
    g_wakeReasons.fetch_or(kWakeFull, std::memory_order_acq_rel);
    if (g_workerWakeEvent) SetEvent(g_workerWakeEvent);
}

void WakeCoordinatorForLayout() {
    g_wakeReasons.fetch_or(kWakeLayout, std::memory_order_acq_rel);
    if (g_workerWakeEvent) SetEvent(g_workerWakeEvent);
}

// Asks the coordinator for a full pass after a short delay (e.g. to pick up
// the new state after a transport command) without parking a thread in Sleep.
void WakeCoordinatorIn(DWORD delayMs) {
    ULONGLONG at = GetTickCount64() + delayMs;
    ULONGLONG cur = g_wakeAtTick.load(std::memory_order_acquire);
    while ((cur == 0 || at < cur) &&
           !g_wakeAtTick.compare_exchange_weak(cur, at,
                                               std::memory_order_acq_rel)) {
    }
    if (g_workerWakeEvent) SetEvent(g_workerWakeEvent);
}

// Waits up to `ms`; returns true if the mod is unloading.
bool WaitForStop(DWORD ms) {
    if (!g_stopEvent) {
        Sleep(ms);
        return g_unloading.load(std::memory_order_acquire);
    }
    return WaitForSingleObject(g_stopEvent, ms) != WAIT_TIMEOUT;
}

HMODULE AddRefThisModule() {
    HMODULE module = nullptr;
    GetModuleHandleExW(GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS,
                       reinterpret_cast<LPCWSTR>(&g_unloading), &module);
    return module;
}

// Last resort when something asynchronous could not be stopped in time:
// keeping the DLL mapped costs a little memory, unmapping it under running
// code crashes explorer.
void PinThisModule() {
    HMODULE module = nullptr;
    GetModuleHandleExW(GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS |
                           GET_MODULE_HANDLE_EX_FLAG_PIN,
                       reinterpret_cast<LPCWSTR>(&g_unloading), &module);
}

// Counts callbacks that other components (SMTC event sources) invoke on their
// own threads, so unload can wait for the ones that are still running.
struct CallbackInFlightScope {
    CallbackInFlightScope() {
        g_callbacksInFlight.fetch_add(1, std::memory_order_acq_rel);
    }
    ~CallbackInFlightScope() {
        g_callbacksInFlight.fetch_sub(1, std::memory_order_acq_rel);
    }
    CallbackInFlightScope(CallbackInFlightScope const&) = delete;
    CallbackInFlightScope& operator=(CallbackInFlightScope const&) = delete;
};

// Live copies of all lambdas handed to Windows (event handlers, queued
// dispatcher calls). Their code is in this DLL, so the DLL must stay mapped
// until the last copy is destroyed.
std::atomic<int> g_liveCallbacks{0};

struct CallbackRef {
    CallbackRef() { g_liveCallbacks.fetch_add(1, std::memory_order_acq_rel); }
    CallbackRef(CallbackRef const&) : CallbackRef() {}
    CallbackRef& operator=(CallbackRef const&) = default;
    ~CallbackRef() { g_liveCallbacks.fetch_sub(1, std::memory_order_acq_rel); }
};

// Wraps a lambda that is given to Windows, so Wh_ModUninit can wait for it.
template <typename F>
auto Tracked(F fn) {
    return [ref = CallbackRef{}, fn = std::move(fn)](auto&&... args) {
        return fn(std::forward<decltype(args)>(args)...);
    };
}

struct ModThreadStart {
    std::function<void()> fn;
    HMODULE module = nullptr;
    bool counted = false;
};

DWORD WINAPI ModThreadProc(LPVOID param) {
    std::unique_ptr<ModThreadStart> start(static_cast<ModThreadStart*>(param));
    HMODULE module = start->module;
    bool counted = start->counted;
    try {
        start->fn();
    } catch (...) {
    }
    start.reset();
    if (counted) g_backgroundTasks.fetch_sub(1, std::memory_order_acq_rel);
    g_modThreads.fetch_sub(1, std::memory_order_acq_rel);
    if (module) FreeLibraryAndExitThread(module, 0);
    return 0;
}

// Starts a thread that keeps this module loaded for as long as it runs.
HANDLE StartModThread(std::function<void()> fn, bool counted) {
    auto start = std::make_unique<ModThreadStart>();
    start->fn = std::move(fn);
    start->module = AddRefThisModule();
    start->counted = counted;
    g_modThreads.fetch_add(1, std::memory_order_acq_rel);
    if (counted) g_backgroundTasks.fetch_add(1, std::memory_order_acq_rel);
    HANDLE thread =
        CreateThread(nullptr, 0, ModThreadProc, start.get(), 0, nullptr);
    if (!thread) {
        g_modThreads.fetch_sub(1, std::memory_order_acq_rel);
        if (counted) g_backgroundTasks.fetch_sub(1, std::memory_order_acq_rel);
        if (start->module) FreeLibrary(start->module);
        return nullptr;
    }
    start.release();
    return thread;
}

// Fire-and-forget background work (network lookups, player commands).
bool RunBackgroundTask(std::function<void()> fn) {
    if (g_unloading.load(std::memory_order_acquire)) return false;
    HANDLE thread = StartModThread(std::move(fn), true);
    if (!thread) return false;
    CloseHandle(thread);
    return true;
}

// Waits for a worker thread to exit. A thread that does not exit in time keeps
// running safely (it holds a module reference); that is recorded so the
// handles it may still use are not closed underneath it.
void JoinModThread(HANDLE& thread, DWORD timeoutMs) {
    if (!thread) return;
    if (WaitForSingleObject(thread, timeoutMs) != WAIT_OBJECT_0) {
        g_unloadIncomplete.store(true, std::memory_order_release);
    }
    CloseHandle(thread);
    thread = nullptr;
}

// COM multithreaded-apartment membership for a background task.
struct MtaScope {
    bool initialized = false;
    MtaScope() {
        initialized = SUCCEEDED(CoInitializeEx(nullptr, COINIT_MULTITHREADED));
    }
    ~MtaScope() {
        if (initialized) CoUninitialize();
    }
    MtaScope(MtaScope const&) = delete;
    MtaScope& operator=(MtaScope const&) = delete;
};

// Bounded replacement for IAsyncOperation::get(): a hung media app must not be
// able to block a worker thread (and with it the mod's unload) forever.
template <typename Async>
auto WaitAsyncResult(Async const& op, DWORD timeoutMs) {
    if (op.wait_for(std::chrono::milliseconds(timeoutMs)) ==
        winrt::Windows::Foundation::AsyncStatus::Started) {
        try {
            op.Cancel();
        } catch (...) {
        }
        // The app may still answer much later, through code in this DLL.
        PinThisModule();
        throw winrt::hresult_error(HRESULT_FROM_WIN32(ERROR_TIMEOUT));
    }
    return op.GetResults();
}

// ============================================================================
// String, Encoding & Time Helpers
// ============================================================================

std::wstring Utf8ToWide(std::string_view utf8) {
    if (utf8.empty()) return {};
    int needed = MultiByteToWideChar(CP_UTF8, 0, utf8.data(), (int)utf8.size(),
                                     nullptr, 0);
    if (needed <= 0) return {};
    std::wstring out(needed, L'\0');
    MultiByteToWideChar(CP_UTF8, 0, utf8.data(), (int)utf8.size(), out.data(),
                        needed);
    return out;
}

std::string WideToUtf8(std::wstring_view wide) {
    if (wide.empty()) return {};
    int needed = WideCharToMultiByte(CP_UTF8, 0, wide.data(), (int)wide.size(),
                                     nullptr, 0, nullptr, nullptr);
    if (needed <= 0) return {};
    std::string out(needed, '\0');
    WideCharToMultiByte(CP_UTF8, 0, wide.data(), (int)wide.size(), out.data(),
                        needed, nullptr, nullptr);
    return out;
}

std::wstring TrimWide(std::wstring_view sv) {
    size_t start = 0;
    while (start < sv.size() && std::iswspace(sv[start])) start++;
    size_t end = sv.size();
    while (end > start && std::iswspace(sv[end - 1])) end--;
    return std::wstring(sv.substr(start, end - start));
}

std::wstring ToLowerWide(std::wstring_view sv) {
    std::wstring out(sv);
    for (auto& ch : out) ch = (wchar_t)std::towlower(ch);
    return out;
}

bool IContainsWide(std::wstring_view haystack, std::wstring_view needle) {
    if (needle.empty()) return true;
    auto h = ToLowerWide(haystack);
    auto n = ToLowerWide(needle);
    return h.find(n) != std::wstring::npos;
}

std::wstring FormatSeconds(double sec) {
    if (sec < 0.0 || !std::isfinite(sec)) return L"0:00";
    long long total = (long long)std::floor(sec);
    long long h = total / 3600;
    long long m = (total % 3600) / 60;
    long long s = total % 60;
    wchar_t buf[32]{};
    if (h > 0) {
        swprintf_s(buf, L"%lld:%02lld:%02lld", h, m, s);
    } else {
        swprintf_s(buf, L"%lld:%02lld", m, s);
    }
    return buf;
}

std::wstring FormatHmsPadded(double sec) {
    if (sec < 0.0 || !std::isfinite(sec)) sec = 0.0;
    long long total = (long long)std::floor(sec);
    long long h = total / 3600;
    long long m = (total % 3600) / 60;
    long long s = total % 60;
    wchar_t buf[32]{};
    swprintf_s(buf, L"%02lld:%02lld:%02lld", h, m, s);
    return buf;
}

std::string UrlEncode(std::string_view value) {
    static constexpr char hex[] = "0123456789ABCDEF";
    std::string out;
    out.reserve(value.size() * 2);
    for (unsigned char c : value) {
        if ((c >= 'A' && c <= 'Z') || (c >= 'a' && c <= 'z') ||
            (c >= '0' && c <= '9') || c == '-' || c == '_' || c == '.' ||
            c == '~') {
            out.push_back((char)c);
        } else if (c == ' ') {
            out.push_back('+');
        } else {
            out.push_back('%');
            out.push_back(hex[(c >> 4) & 0xF]);
            out.push_back(hex[c & 0xF]);
        }
    }
    return out;
}

std::string Base64Encode(std::string_view in) {
    static constexpr char tbl[] =
        "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789+/";
    std::string out;
    int val = 0, valb = -6;
    for (unsigned char c : in) {
        val = (val << 8) + c;
        valb += 8;
        while (valb >= 0) {
            out.push_back(tbl[(val >> valb) & 0x3F]);
            valb -= 6;
        }
    }
    if (valb > -6) out.push_back(tbl[((val << 8) >> (valb + 8)) & 0x3F]);
    while (out.size() % 4) out.push_back('=');
    return out;
}

// ============================================================================
// Minimal Robust JSON Reader (No external dependencies)
// ============================================================================

struct JsonValue {
    enum Type { Null, Bool, Number, String, Array, Object };
    Type type = Null;
    bool boolVal = false;
    double numVal = 0.0;
    std::string strVal;
    std::vector<JsonValue> arrVal;
    std::map<std::string, JsonValue> objVal;

    const JsonValue* Get(std::string_view key) const {
        if (type != Object) return nullptr;
        auto it = objVal.find(std::string(key));
        return it == objVal.end() ? nullptr : &it->second;
    }

    std::string GetString(std::string_view key, std::string_view def = "") const {
        auto* v = Get(key);
        if (!v || v->type != String) return std::string(def);
        return v->strVal;
    }

    double GetDouble(std::string_view key, double def = 0.0) const {
        auto* v = Get(key);
        if (!v) return def;
        if (v->type == Number) return v->numVal;
        if (v->type == String) {
            try { return std::stod(v->strVal); } catch (...) {}
        }
        return def;
    }

    bool GetBool(std::string_view key, bool def = false) const {
        auto* v = Get(key);
        if (!v || v->type != Bool) return def;
        return v->boolVal;
    }
};

// All values with this key, at any depth.
void CollectJson(JsonValue const& value,
                 std::string const& key,
                 std::vector<const JsonValue*>& out) {
    for (auto const& item : value.arrVal) CollectJson(item, key, out);
    for (auto const& [name, item] : value.objVal) {
        if (name == key) out.push_back(&item);
        CollectJson(item, key, out);
    }
}

class JsonParser {
public:
    explicit JsonParser(std::string_view s) : s_(s) {}

    std::optional<JsonValue> Parse() {
        SkipWs();
        auto val = ParseValue();
        if (!val) return std::nullopt;
        return val;
    }

private:
    std::string_view s_;
    size_t pos_ = 0;

    void SkipWs() {
        while (pos_ < s_.size() && (unsigned char)s_[pos_] <= ' ') pos_++;
    }

    bool Consume(char c) {
        SkipWs();
        if (pos_ < s_.size() && s_[pos_] == c) {
            pos_++;
            return true;
        }
        return false;
    }

    // Bounded: the bridge port accepts data from any local page, and unlimited
    // nesting would overflow the stack of the taskbar's process.
    int depth_ = 0;
    std::optional<JsonValue> ParseValue() {
        if (depth_ >= 64) return std::nullopt;
        depth_++;
        auto value = ParseValueInner();
        depth_--;
        return value;
    }

    std::optional<JsonValue> ParseValueInner() {
        SkipWs();
        if (pos_ >= s_.size()) return std::nullopt;
        char c = s_[pos_];
        if (c == '{') return ParseObject();
        if (c == '[') return ParseArray();
        if (c == '"') {
            auto str = ParseRawString();
            if (!str) return std::nullopt;
            JsonValue v;
            v.type = JsonValue::String;
            v.strVal = std::move(*str);
            return v;
        }
        if (c == 't' && s_.substr(pos_, 4) == "true") {
            pos_ += 4;
            JsonValue v;
            v.type = JsonValue::Bool;
            v.boolVal = true;
            return v;
        }
        if (c == 'f' && s_.substr(pos_, 5) == "false") {
            pos_ += 5;
            JsonValue v;
            v.type = JsonValue::Bool;
            v.boolVal = false;
            return v;
        }
        if (c == 'n' && s_.substr(pos_, 4) == "null") {
            pos_ += 4;
            return JsonValue{};
        }
        if (c == '-' || (c >= '0' && c <= '9')) return ParseNumber();
        return std::nullopt;
    }

    static void AppendUtf8Codepoint(std::string& out, uint32_t cp) {
        if (cp <= 0x7F) {
            out.push_back((char)cp);
        } else if (cp <= 0x7FF) {
            out.push_back((char)(0xC0 | ((cp >> 6) & 0x1F)));
            out.push_back((char)(0x80 | (cp & 0x3F)));
        } else if (cp <= 0xFFFF) {
            out.push_back((char)(0xE0 | ((cp >> 12) & 0x0F)));
            out.push_back((char)(0x80 | ((cp >> 6) & 0x3F)));
            out.push_back((char)(0x80 | (cp & 0x3F)));
        } else {
            out.push_back((char)(0xF0 | ((cp >> 18) & 0x07)));
            out.push_back((char)(0x80 | ((cp >> 12) & 0x3F)));
            out.push_back((char)(0x80 | ((cp >> 6) & 0x3F)));
            out.push_back((char)(0x80 | (cp & 0x3F)));
        }
    }

    std::optional<uint32_t> ParseHex4() {
        if (pos_ + 4 > s_.size()) return std::nullopt;
        uint32_t val = 0;
        for (int i = 0; i < 4; i++) {
            char c = s_[pos_++];
            val <<= 4;
            if (c >= '0' && c <= '9') val |= (c - '0');
            else if (c >= 'a' && c <= 'f') val |= (c - 'a' + 10);
            else if (c >= 'A' && c <= 'F') val |= (c - 'A' + 10);
            else return std::nullopt;
        }
        return val;
    }

    std::optional<std::string> ParseRawString() {
        if (pos_ >= s_.size() || s_[pos_] != '"') return std::nullopt;
        pos_++;
        std::string out;
        while (pos_ < s_.size()) {
            char c = s_[pos_++];
            if (c == '"') return out;
            if (c == '\\') {
                if (pos_ >= s_.size()) return std::nullopt;
                char esc = s_[pos_++];
                switch (esc) {
                    case '"': out.push_back('"'); break;
                    case '\\': out.push_back('\\'); break;
                    case '/': out.push_back('/'); break;
                    case 'b': out.push_back('\b'); break;
                    case 'f': out.push_back('\f'); break;
                    case 'n': out.push_back('\n'); break;
                    case 'r': out.push_back('\r'); break;
                    case 't': out.push_back('\t'); break;
                    case 'u': {
                        auto cp = ParseHex4();
                        if (!cp) return std::nullopt;
                        uint32_t code = *cp;
                        if (code >= 0xD800 && code <= 0xDBFF &&
                            pos_ + 2 <= s_.size() && s_[pos_] == '\\' &&
                            s_[pos_ + 1] == 'u') {
                            pos_ += 2;
                            auto low = ParseHex4();
                            if (low && *low >= 0xDC00 && *low <= 0xDFFF) {
                                code = 0x10000 + (((code - 0xD800) << 10) |
                                                  (*low - 0xDC00));
                            }
                        }
                        AppendUtf8Codepoint(out, code);
                        break;
                    }
                    default: out.push_back(esc); break;
                }
            } else {
                out.push_back(c);
            }
        }
        return std::nullopt;
    }

    std::optional<JsonValue> ParseNumber() {
        size_t start = pos_;
        if (s_[pos_] == '-') pos_++;
        while (pos_ < s_.size() &&
               ((s_[pos_] >= '0' && s_[pos_] <= '9') || s_[pos_] == '.' ||
                s_[pos_] == 'e' || s_[pos_] == 'E' || s_[pos_] == '+' ||
                s_[pos_] == '-')) {
            pos_++;
        }
        std::string numStr(s_.substr(start, pos_ - start));
        JsonValue v;
        v.type = JsonValue::Number;
        try {
            v.numVal = std::stod(numStr);
        } catch (...) {
            return std::nullopt;
        }
        return v;
    }

    std::optional<JsonValue> ParseArray() {
        pos_++;  // '['
        JsonValue v;
        v.type = JsonValue::Array;
        if (Consume(']')) return v;
        while (true) {
            auto elem = ParseValue();
            if (!elem) return std::nullopt;
            v.arrVal.push_back(std::move(*elem));
            if (Consume(']')) return v;
            if (!Consume(',')) return std::nullopt;
        }
    }

    std::optional<JsonValue> ParseObject() {
        pos_++;  // '{'
        JsonValue v;
        v.type = JsonValue::Object;
        if (Consume('}')) return v;
        while (true) {
            SkipWs();
            auto key = ParseRawString();
            if (!key || !Consume(':')) return std::nullopt;
            auto val = ParseValue();
            if (!val) return std::nullopt;
            v.objVal[std::move(*key)] = std::move(*val);
            if (Consume('}')) return v;
            if (!Consume(',')) return std::nullopt;
        }
    }
};

// ============================================================================
// Core Media, Queue & Lyrics Data Model
// ============================================================================

enum class MediaSourceKind {
    None,
    Smtc,
    Vlc,
    MpcHc,
};

struct LyricLine {
    double timeSec = -1.0;  // < 0 means unsynced plain line
    std::wstring text;
    bool operator==(LyricLine const&) const = default;
};

struct LyricsCandidate {
    std::wstring trackName;
    std::wstring artistName;
    double durationSec = 0.0;
    bool synced = false;
    bool artistMatched = false;
    int titleScore = 0;  // TitleMatchScore()
    std::wstring source;
    std::vector<LyricLine> lines;
    bool converted = false;  // Hindi / Punjabi script in English letters
};

struct QueueItem {
    std::wstring title;
    std::wstring artist;
    std::wstring durationText;
    std::wstring actionId;
    int index = -1;
    bool isCurrent = false;
    bool operator==(QueueItem const&) const = default;
};

// Immutable, cheaply copyable byte buffer. MediaState snapshots are taken on
// the taskbar UI thread several times a second and must not deep-copy the
// album art every time.
class SharedBytes {
   public:
    SharedBytes() = default;
    SharedBytes(std::vector<uint8_t> bytes) { *this = std::move(bytes); }
    SharedBytes& operator=(std::vector<uint8_t> bytes) {
        if (bytes.empty()) {
            data_.reset();
        } else {
            data_ = std::make_shared<const std::vector<uint8_t>>(
                std::move(bytes));
        }
        return *this;
    }

    bool empty() const { return !data_ || data_->empty(); }
    size_t size() const { return data_ ? data_->size() : 0; }
    void clear() { data_.reset(); }

    operator const std::vector<uint8_t>&() const {
        [[clang::no_destroy]] static const std::vector<uint8_t> kEmpty;
        return data_ ? *data_ : kEmpty;
    }

   private:
    std::shared_ptr<const std::vector<uint8_t>> data_;
};

struct MediaState {
    uint64_t version = 0;
    MediaSourceKind source = MediaSourceKind::None;
    std::wstring sourceLabel;
    std::wstring sourceAppId;
    HWND sourceHwnd = nullptr;

    std::wstring trackKey;
    std::wstring title;
    std::wstring artist;
    std::wstring album;
    std::wstring filePath;

    bool isPlaying = false;
    bool canPlayPause = false;
    bool canNext = false;
    bool canPrev = false;
    bool canSeek = false;

    double positionSec = 0.0;
    double durationSec = 0.0;
    ULONGLONG positionTickMs = 0;

    SharedBytes thumbnailBytes;
    uint64_t thumbnailHash = 0;
    uint64_t thumbnailVersion = 0;
    bool thumbIsStale = false;

    bool lyricsLoading = false;
    bool lyricsSynced = false;
    std::wstring lyricsSource;
    std::vector<LyricLine> lyrics;
    int activeLyricCandidateIdx = -1;
    bool lyricsPicked = false;  // Chosen by hand in the popup
    bool bridgeLyricsConverted = false;
    std::vector<LyricsCandidate> lyricCandidates;

    std::wstring queueSource;
    std::vector<QueueItem> queue;

    ULONGLONG lastActiveTickMs = 0;
};

std::mutex g_stateMutex;
MediaState g_mediaState;
uint64_t g_nextVersion = 1;
uint64_t g_nextThumbVersion = 1;

MediaState GetMediaStateSnapshot() {
    std::lock_guard<std::mutex> lock(g_stateMutex);
    return g_mediaState;
}

size_t HashLyricsAndQueue(MediaState const& st) {
    size_t hash = st.lyrics.size() * 31 + st.queue.size();
    auto add = [&](size_t value) { hash = hash * 1099511628211ULL + value; };
    for (auto const& line : st.lyrics) {
        add(std::hash<double>{}(line.timeSec));
        add(std::hash<std::wstring>{}(line.text));
    }
    for (auto const& item : st.queue) {
        add(std::hash<std::wstring>{}(item.title));
        add(std::hash<std::wstring>{}(item.artist));
        add(((size_t)item.index << 1) | (size_t)item.isCurrent);
    }
    return hash;
}

double ComputeLivePositionSec(MediaState const& st) {
    double pos = st.positionSec;
    if (st.isPlaying && st.positionTickMs > 0) {
        ULONGLONG now = GetTickCount64();
        if (now >= st.positionTickMs) {
            pos += (double)(now - st.positionTickMs) / 1000.0;
        }
    }
    if (st.durationSec > 0.0) {
        pos = std::clamp(pos, 0.0, st.durationSec);
    } else if (pos < 0.0) {
        pos = 0.0;
    }
    return pos;
}

int FindActiveLyricIndex(std::vector<LyricLine> const& lines, double posSec) {
    if (lines.empty()) return -1;
    int best = -1;
    // Small lead of 0.15s makes synced lines feel crisp on beat.
    double t = posSec + 0.15;
    for (int i = 0; i < (int)lines.size(); i++) {
        if (lines[i].timeSec < 0.0) continue;
        if (lines[i].timeSec <= t) {
            best = i;
        } else {
            break;
        }
    }
    return best;
}

// ============================================================================
// Taskbar Dispatch Targets (Per-Taskbar Thread Safe Notifications)
// ============================================================================

struct MonitorSnapshot {
    HMONITOR hMon = nullptr;
    int displayNumber = 1;  // 1-based
    RECT rcMonitor{};
    bool isPrimary = false;
    bool hasFullscreen = false;
};

struct DispatchTarget {
    HWND hWnd = nullptr;
    HMONITOR hMon = nullptr;
    bool isSecondary = false;
    winrt::Windows::System::DispatcherQueue dq{nullptr};
    // Set while a refresh is queued on the target thread, so that a burst of
    // state changes collapses into a single UI refresh.
    std::shared_ptr<std::atomic<bool>> refreshPending;
};

std::mutex g_dispatchMutex;
// Holds COM references: never destroyed by a static destructor (those run
// during process exit, when releasing them is not safe).
[[clang::no_destroy]] std::vector<DispatchTarget> g_dispatchTargets;

std::mutex g_monitorMutex;
std::vector<MonitorSnapshot> g_monitors;
std::atomic<uint64_t> g_monitorRoutingVersion{1};

void RegisterTaskbarDispatchTarget(HWND hWnd,
                                   bool isSecondary,
                                   winrt::Windows::System::DispatcherQueue const& dq) {
    if (!hWnd || !dq) return;
    HMONITOR hMon = MonitorFromWindow(hWnd, MONITOR_DEFAULTTONEAREST);
    std::lock_guard<std::mutex> lock(g_dispatchMutex);
    for (auto& t : g_dispatchTargets) {
        if (t.hWnd == hWnd) {
            t.hMon = hMon;
            t.isSecondary = isSecondary;
            if (t.dq != dq) {
                t.dq = dq;
                t.refreshPending = std::make_shared<std::atomic<bool>>(false);
            }
            return;
        }
    }
    // Forget taskbars that no longer exist (monitor unplugged, etc.).
    std::erase_if(g_dispatchTargets, [](DispatchTarget const& t) {
        return !IsWindow(t.hWnd);
    });
    g_dispatchTargets.push_back(
        {hWnd, hMon, isSecondary, dq,
         std::make_shared<std::atomic<bool>>(false)});
}

void ClearAllDispatchTargets() {
    std::vector<DispatchTarget> old;
    {
        std::lock_guard<std::mutex> lock(g_dispatchMutex);
        old.swap(g_dispatchTargets);
    }
}

void RefreshUiOnCurrentThread();

void NotifyAllTaskbars() {
    if (g_unloading.load(std::memory_order_acquire)) return;
    std::vector<DispatchTarget> copy;
    {
        std::lock_guard<std::mutex> lock(g_dispatchMutex);
        copy = g_dispatchTargets;
    }
    for (auto const& t : copy) {
        if (!t.dq || !IsWindow(t.hWnd)) continue;
        auto pending = t.refreshPending;
        if (pending && pending->exchange(true, std::memory_order_acq_rel)) {
            continue;  // A refresh is already queued for this taskbar.
        }
        bool queued = false;
        try {
            queued = t.dq.TryEnqueue(Tracked([pending]() {
                if (pending) pending->store(false, std::memory_order_release);
                if (!g_unloading.load(std::memory_order_acquire)) {
                    RefreshUiOnCurrentThread();
                }
            }));
        } catch (...) {
        }
        if (!queued && pending) {
            pending->store(false, std::memory_order_release);
        }
    }
}

// Unload step: makes sure no callback of ours is still queued on (or running
// in) a taskbar thread's dispatcher before the DLL can be unmapped. Returns
// false if that could not be confirmed.
bool DrainTaskbarDispatchers() {
    std::vector<DispatchTarget> copy;
    {
        std::lock_guard<std::mutex> lock(g_dispatchMutex);
        copy = g_dispatchTargets;
    }
    bool drained = true;
    for (auto const& t : copy) {
        if (!t.dq || !IsWindow(t.hWnd)) continue;
        if (GetWindowThreadProcessId(t.hWnd, nullptr) == GetCurrentThreadId()) {
            drained = false;  // Cannot wait for our own thread.
            continue;
        }
        HANDLE done = CreateEventW(nullptr, TRUE, FALSE, nullptr);
        if (!done) {
            drained = false;
            continue;
        }
        bool queued = false;
        try {
            // Low priority: runs after everything that was queued before it.
            queued = t.dq.TryEnqueue(
                winrt::Windows::System::DispatcherQueuePriority::Low,
                Tracked([done]() { SetEvent(done); }));
        } catch (...) {
        }
        if (!queued) {
            // The queue is shut down: nothing of ours can run on it anymore.
            CloseHandle(done);
            continue;
        }
        if (WaitForSingleObject(done, 3000) != WAIT_OBJECT_0) {
            drained = false;  // Leak `done`: the marker may still fire.
            continue;
        }
        CloseHandle(done);
        // Round trip through the thread's message loop, so the dispatcher has
        // returned from the marker and released it.
        DWORD_PTR result = 0;
        if (!SendMessageTimeoutW(t.hWnd, WM_NULL, 0, 0, SMTO_ABORTIFHUNG, 3000,
                                 &result)) {
            drained = false;
        }
    }
    return drained;
}

// ============================================================================
// Monitor Numbering & Fullscreen Auto-Switch (1 <-> 2)
// ============================================================================

int ParseDisplayNumberFromDevice(PCWSTR szDevice) {
    if (!szDevice) return 999;
    std::wstring_view sv(szDevice);
    size_t pos = sv.rfind(L"DISPLAY");
    if (pos != std::wstring_view::npos) {
        pos += 7;
        int n = 0;
        bool any = false;
        while (pos < sv.size() && sv[pos] >= L'0' && sv[pos] <= L'9') {
            n = n * 10 + (sv[pos] - L'0');
            any = true;
            pos++;
        }
        if (any && n > 0) return n;
    }
    return 999;
}

bool IsFullscreenCoverWindow(HWND hWnd, std::vector<MonitorSnapshot> const& mons,
                             int& outMonIdx) {
    outMonIdx = -1;
    if (!hWnd || !IsWindowVisible(hWnd) || IsIconic(hWnd)) return false;

    LONG_PTR exStyle = GetWindowLongPtrW(hWnd, GWL_EXSTYLE);
    if (exStyle & (WS_EX_TOOLWINDOW | WS_EX_TRANSPARENT | WS_EX_NOACTIVATE)) {
        return false;
    }

    // Ignore cloaked UWP / virtual desktop windows.
    BOOL cloaked = FALSE;
    if (SUCCEEDED(DwmGetWindowAttribute(hWnd, DWMWA_CLOAKED, &cloaked,
                                        sizeof(cloaked))) &&
        cloaked) {
        return false;
    }

    // Ignore Explorer shell windows (Desktop, Taskbar, etc.).
    DWORD pid = 0;
    GetWindowThreadProcessId(hWnd, &pid);
    if (pid == GetCurrentProcessId()) return false;

    WCHAR cls[64]{};
    if (GetClassNameW(hWnd, cls, ARRAYSIZE(cls))) {
        if (_wcsicmp(cls, L"Progman") == 0 ||
            _wcsicmp(cls, L"WorkerW") == 0 ||
            _wcsicmp(cls, L"Shell_TrayWnd") == 0 ||
            _wcsicmp(cls, L"Shell_SecondaryTrayWnd") == 0 ||
            _wcsicmp(cls, L"Windows.UI.Core.CoreWindow") == 0) {
            return false;
        }
    }

    RECT rc{};
    if (!GetWindowRect(hWnd, &rc)) return false;
    if (rc.right <= rc.left || rc.bottom <= rc.top) return false;

    HMONITOR hMon = MonitorFromWindow(hWnd, MONITOR_DEFAULTTONULL);
    if (!hMon) return false;

    for (size_t i = 0; i < mons.size(); i++) {
        if (mons[i].hMon != hMon) continue;
        RECT const& m = mons[i].rcMonitor;
        // Fullscreen: covers full monitor rect (including taskbar) within 2px.
        if (rc.left <= m.left + 2 && rc.top <= m.top + 2 &&
            rc.right >= m.right - 2 && rc.bottom >= m.bottom - 2) {
            outMonIdx = (int)i;
            return true;
        }
        break;
    }
    return false;
}

bool RefreshMonitorAndFullscreenState() {
    std::vector<MonitorSnapshot> next;
    EnumDisplayMonitors(
        nullptr, nullptr,
        [](HMONITOR hMon, HDC, LPRECT, LPARAM lParam) -> BOOL {
            auto* list = reinterpret_cast<std::vector<MonitorSnapshot>*>(lParam);
            MONITORINFOEXW mi{};
            mi.cbSize = sizeof(mi);
            if (GetMonitorInfoW(hMon, &mi)) {
                MonitorSnapshot s;
                s.hMon = hMon;
                s.rcMonitor = mi.rcMonitor;
                s.isPrimary = (mi.dwFlags & MONITORINFOF_PRIMARY) != 0;
                s.displayNumber = ParseDisplayNumberFromDevice(mi.szDevice);
                list->push_back(s);
            }
            return TRUE;
        },
        reinterpret_cast<LPARAM>(&next));

    std::sort(next.begin(), next.end(),
              [](MonitorSnapshot const& a, MonitorSnapshot const& b) {
                  if (a.displayNumber != b.displayNumber)
                      return a.displayNumber < b.displayNumber;
                  if (a.isPrimary != b.isPrimary) return a.isPrimary;
                  return a.rcMonitor.left < b.rcMonitor.left;
              });

    for (size_t i = 0; i < next.size(); i++) {
        next[i].displayNumber = (int)(i + 1);
    }

    struct EnumFsCtx {
        std::vector<MonitorSnapshot>* mons;
        std::vector<std::wstring>* fsReasons;
    };
    std::vector<std::wstring> fsReasons(next.size());
    EnumFsCtx ctx{&next, &fsReasons};

    EnumWindows(
        [](HWND hWnd, LPARAM lParam) -> BOOL {
            auto* c = reinterpret_cast<EnumFsCtx*>(lParam);
            int idx = -1;
            if (IsFullscreenCoverWindow(hWnd, *c->mons, idx) && idx >= 0) {
                (*c->mons)[idx].hasFullscreen = true;
                if ((*c->fsReasons)[idx].empty()) {
                    WCHAR cls[64]{};
                    GetClassNameW(hWnd, cls, ARRAYSIZE(cls));
                    (*c->fsReasons)[idx] = cls;
                }
            }
            return TRUE;
        },
        reinterpret_cast<LPARAM>(&ctx));

    bool changed = false;
    {
        std::lock_guard<std::mutex> lock(g_monitorMutex);
        if (g_monitors.size() != next.size()) {
            changed = true;
        } else {
            for (size_t i = 0; i < next.size(); i++) {
                if (g_monitors[i].hMon != next[i].hMon ||
                    g_monitors[i].displayNumber != next[i].displayNumber ||
                    g_monitors[i].hasFullscreen != next[i].hasFullscreen) {
                    changed = true;
                    break;
                }
            }
        }
        if (changed) {
            std::wstring summary;
            for (size_t i = 0; i < next.size(); i++) {
                if (i > 0) summary += L" | ";
                summary += L"Mon" + std::to_wstring(next[i].displayNumber) +
                           L"(fs=" + (next[i].hasFullscreen ? L"1:" + fsReasons[i] : L"0") +
                           L")";
            }
            Wh_Log(L"Better Media Player: Monitors -> %s", summary.c_str());
            g_monitors = std::move(next);
            g_monitorRoutingVersion.fetch_add(1, std::memory_order_release);
        }
    }
    return changed;
}

std::set<HMONITOR> ComputeEffectiveMonitors(MonitorTarget target,
                                            bool autoMoveOnFullscreen,
                                            bool hideIfAllFullscreen) {
    std::vector<MonitorSnapshot> mons;
    {
        std::lock_guard<std::mutex> lock(g_monitorMutex);
        mons = g_monitors;
    }
    std::set<HMONITOR> result;
    if (target == MonitorTarget::Hidden || mons.empty()) return result;

    std::vector<int> desiredIndices;
    auto addDisplayNum = [&](int num) {
        for (size_t i = 0; i < mons.size(); i++) {
            if (mons[i].displayNumber == num) {
                desiredIndices.push_back((int)i);
                return;
            }
        }
    };

    switch (target) {
        case MonitorTarget::Monitor1: addDisplayNum(1); break;
        case MonitorTarget::Monitor2: addDisplayNum(2); break;
        case MonitorTarget::Both:
            addDisplayNum(1);
            addDisplayNum(2);
            break;
        case MonitorTarget::All:
            for (size_t i = 0; i < mons.size(); i++) desiredIndices.push_back((int)i);
            break;
        case MonitorTarget::Hidden: break;
    }

    // If Monitor 2 isn't connected and user selected Monitor 2, keep hidden (don't
    // jump unasked unless Both/All). If Monitor 1 selected, fallback index 0.
    if (desiredIndices.empty() && target == MonitorTarget::Monitor1 && !mons.empty()) {
        desiredIndices.push_back(0);
    }

    if (!autoMoveOnFullscreen) {
        for (int idx : desiredIndices) result.insert(mons[idx].hMon);
        return result;
    }

    int firstNonFullscreen = -1;
    for (size_t i = 0; i < mons.size(); i++) {
        if (!mons[i].hasFullscreen) {
            firstNonFullscreen = (int)i;
            break;
        }
    }

    for (int idx : desiredIndices) {
        if (!mons[idx].hasFullscreen) {
            result.insert(mons[idx].hMon);
        } else if (firstNonFullscreen >= 0) {
            // Auto-move 1 -> 2 or 2 -> 1!
            result.insert(mons[firstNonFullscreen].hMon);
        } else if (!hideIfAllFullscreen) {
            result.insert(mons[idx].hMon);
        }
    }
    return result;
}

// ============================================================================
// HTTP Client (WinHTTP) & Lyrics Parser (LRC / SRT / YouTube Music Cleanup)
// ============================================================================

struct HttpResponse {
    int statusCode = 0;
    std::string body;
};

std::mutex g_httpSessionMutex;
HINTERNET g_httpSessionLocal = nullptr;   // Loopback players, never proxied.
HINTERNET g_httpSessionRemote = nullptr;  // Lyrics / artwork services.

HINTERNET GetHttpSession(bool local) {
    std::lock_guard<std::mutex> lock(g_httpSessionMutex);
    HINTERNET& session = local ? g_httpSessionLocal : g_httpSessionRemote;
    if (!session && !local) {
        session = WinHttpOpen(L"BetterMediaPlayer/1.0 (Windhawk)",
                              WINHTTP_ACCESS_TYPE_AUTOMATIC_PROXY,
                              WINHTTP_NO_PROXY_NAME, WINHTTP_NO_PROXY_BYPASS,
                              0);
    }
    if (!session) {
        session = WinHttpOpen(L"BetterMediaPlayer/1.0 (Windhawk)",
                              WINHTTP_ACCESS_TYPE_NO_PROXY,
                              WINHTTP_NO_PROXY_NAME, WINHTTP_NO_PROXY_BYPASS,
                              0);
    }
    return session;
}

void CloseHttpSessions() {
    std::lock_guard<std::mutex> lock(g_httpSessionMutex);
    if (g_httpSessionLocal) {
        WinHttpCloseHandle(g_httpSessionLocal);
        g_httpSessionLocal = nullptr;
    }
    if (g_httpSessionRemote) {
        WinHttpCloseHandle(g_httpSessionRemote);
        g_httpSessionRemote = nullptr;
    }
}

HttpResponse HttpGet(std::wstring_view host,
                     INTERNET_PORT port,
                     std::wstring_view path,
                     bool useHttps,
                     int timeoutMs = 4000,
                     std::wstring_view extraHeaders = L"",
                     std::string const& postBody = {}) {
    HttpResponse resp;
    if (g_unloading.load(std::memory_order_acquire)) return resp;

    // The local players (VLC / MPC-HC web interfaces) are polled about once a
    // second, so sessions are shared instead of being opened per request.
    HINTERNET hSession = GetHttpSession(host == L"127.0.0.1");
    if (!hSession) {
        if (host != L"127.0.0.1") {
            Wh_Log(L"Better Media Player: WinHttpOpen failed err=%lu",
                   GetLastError());
        }
        return resp;
    }

    std::wstring hostStr(host);
    HINTERNET hConnect = WinHttpConnect(hSession, hostStr.c_str(), port, 0);
    if (!hConnect) {
        if (host != L"127.0.0.1") {
            Wh_Log(L"Better Media Player: WinHttpConnect(%s) failed err=%lu",
                   hostStr.c_str(), GetLastError());
        }
        return resp;
    }

    DWORD flags = useHttps ? WINHTTP_FLAG_SECURE : 0;
    std::wstring pathStr(path);
    HINTERNET hRequest = WinHttpOpenRequest(
        hConnect, postBody.empty() ? L"GET" : L"POST", pathStr.c_str(), nullptr,
        WINHTTP_NO_REFERER,
        WINHTTP_DEFAULT_ACCEPT_TYPES, flags);
    if (!hRequest) {
        if (host != L"127.0.0.1") {
            Wh_Log(L"Better Media Player: WinHttpOpenRequest(%s) failed err=%lu",
                   hostStr.c_str(), GetLastError());
        }
        WinHttpCloseHandle(hConnect);
        return resp;
    }

    WinHttpSetTimeouts(hRequest, timeoutMs, timeoutMs, timeoutMs, timeoutMs);
    if (useHttps) {
        // Lyrics search results are 10-20 times smaller compressed.
        DWORD decompression = WINHTTP_DECOMPRESSION_FLAG_ALL;
        WinHttpSetOption(hRequest, WINHTTP_OPTION_DECOMPRESSION, &decompression,
                         sizeof(decompression));
    }

    std::wstring hdrCopy(extraHeaders);
    LPCWSTR hdrs = hdrCopy.empty() ? WINHTTP_NO_ADDITIONAL_HEADERS
                                   : hdrCopy.c_str();
    DWORD hdrLen = hdrCopy.empty() ? 0 : (DWORD)hdrCopy.size();

    const DWORD bodyLen = (DWORD)postBody.size();
    if (WinHttpSendRequest(hRequest, hdrs, hdrLen,
                           bodyLen ? (LPVOID)postBody.data()
                                   : WINHTTP_NO_REQUEST_DATA,
                           bodyLen, bodyLen, 0) &&
        WinHttpReceiveResponse(hRequest, nullptr)) {
        DWORD statusCode = 0;
        DWORD statusSize = sizeof(statusCode);
        WinHttpQueryHeaders(hRequest,
                            WINHTTP_QUERY_STATUS_CODE |
                                WINHTTP_QUERY_FLAG_NUMBER,
                            WINHTTP_HEADER_NAME_BY_INDEX, &statusCode,
                            &statusSize, WINHTTP_NO_HEADER_INDEX);
        resp.statusCode = (int)statusCode;

        for (;;) {
            DWORD avail = 0;
            DWORD read = 0;
            std::string chunk;
            bool ok = WinHttpQueryDataAvailable(hRequest, &avail) != FALSE;
            if (ok && avail == 0) break;
            if (ok) {
                chunk.resize(avail);
                ok = WinHttpReadData(hRequest, chunk.data(), avail, &read) &&
                     read > 0;
            }
            if (!ok) {
                // Cut off in the middle: report a failed request.
                resp.statusCode = 0;
                break;
            }
            resp.body.append(chunk.data(), read);
            // LRCLIB /api/search responses include large lyricsfile YAML blocks.
            if (resp.body.size() > 6 * 1024 * 1024) break;
        }
    } else if (host != L"127.0.0.1") {
        Wh_Log(L"Better Media Player: HTTP request to %s failed err=%lu",
               hostStr.c_str(), GetLastError());
    }

    WinHttpCloseHandle(hRequest);
    WinHttpCloseHandle(hConnect);
    return resp;
}

std::vector<uint8_t> HttpGetUrlBytes(std::wstring_view url, int timeoutMs = 4500) {
    if (url.empty()) return {};
    URL_COMPONENTS uc{};
    uc.dwStructSize = sizeof(uc);
    wchar_t hostBuf[256]{};
    wchar_t pathBuf[2048]{};
    uc.lpszHostName = hostBuf;
    uc.dwHostNameLength = (DWORD)std::size(hostBuf);
    uc.lpszUrlPath = pathBuf;
    uc.dwUrlPathLength = (DWORD)std::size(pathBuf);
    std::wstring urlStr(url);
    if (!WinHttpCrackUrl(urlStr.c_str(), (DWORD)urlStr.size(), 0, &uc)) {
        return {};
    }
    bool useHttps = (uc.nScheme == INTERNET_SCHEME_HTTPS);
    INTERNET_PORT port = uc.nPort ? uc.nPort
                                  : (useHttps ? INTERNET_DEFAULT_HTTPS_PORT
                                              : INTERNET_DEFAULT_HTTP_PORT);
    std::wstring path = pathBuf[0] ? std::wstring(pathBuf) : L"/";
    auto r = HttpGet(hostBuf, port, path, useHttps, timeoutMs);
    if (r.statusCode != 200 || r.body.empty()) return {};
    return std::vector<uint8_t>(r.body.begin(), r.body.end());
}

std::vector<LyricLine> ParseLrcLyrics(std::wstring_view lrcText) {
    std::vector<LyricLine> lines;
    std::wstringstream ss{std::wstring(lrcText)};
    std::wstring rawLine;
    while (std::getline(ss, rawLine)) {
        if (!rawLine.empty() && rawLine.back() == L'\r') rawLine.pop_back();
        size_t pos = 0;
        std::vector<double> timestamps;
        while (pos < rawLine.size() && rawLine[pos] == L'[') {
            size_t close = rawLine.find(L']', pos + 1);
            if (close == std::wstring::npos) break;
            std::wstring tag = rawLine.substr(pos + 1, close - pos - 1);
            size_t colon = tag.find(L':');
            if (colon != std::wstring::npos && colon > 0 &&
                std::iswdigit(tag[0])) {
                try {
                    int mins = std::stoi(tag.substr(0, colon));
                    double secs = std::stod(tag.substr(colon + 1));
                    timestamps.push_back(mins * 60.0 + secs);
                } catch (...) {
                }
            }
            pos = close + 1;
        }
        if (timestamps.empty()) continue;
        std::wstring lyric = TrimWide(rawLine.substr(pos));
        if (lyric.empty()) lyric = L"♪";
        for (double ts : timestamps) {
            lines.push_back({ts, lyric});
        }
    }
    std::sort(lines.begin(), lines.end(),
              [](LyricLine const& a, LyricLine const& b) {
                  return a.timeSec < b.timeSec;
              });
    return lines;
}

std::vector<LyricLine> ParsePlainLyrics(std::wstring_view plainText) {
    std::vector<LyricLine> lines;
    std::wstringstream ss{std::wstring(plainText)};
    std::wstring rawLine;
    while (std::getline(ss, rawLine)) {
        if (!rawLine.empty() && rawLine.back() == L'\r') rawLine.pop_back();
        auto trimmed = TrimWide(rawLine);
        if (!trimmed.empty()) {
            lines.push_back({-1.0, trimmed});
        }
    }
    return lines;
}

double ParseSrtTime(std::wstring_view sv) {
    // 00:01:23,456
    int h = 0, m = 0, s = 0, ms = 0;
    std::wstring copy(sv);
    for (auto& c : copy) {
        if (c == L',') c = L'.';
    }
    if (swscanf_s(copy.c_str(), L"%d:%d:%d.%d", &h, &m, &s, &ms) >= 3) {
        return h * 3600.0 + m * 60.0 + s + ms / 1000.0;
    }
    return -1.0;
}

std::vector<LyricLine> ParseSrtLyrics(std::wstring_view srtText) {
    std::vector<LyricLine> lines;
    std::wstringstream ss{std::wstring(srtText)};
    std::wstring rawLine;
    while (std::getline(ss, rawLine)) {
        if (!rawLine.empty() && rawLine.back() == L'\r') rawLine.pop_back();
        size_t arrow = rawLine.find(L"-->");
        if (arrow == std::wstring::npos) continue;
        double ts = ParseSrtTime(TrimWide(rawLine.substr(0, arrow)));
        std::wstring combined;
        while (std::getline(ss, rawLine)) {
            if (!rawLine.empty() && rawLine.back() == L'\r') rawLine.pop_back();
            auto t = TrimWide(rawLine);
            if (t.empty()) break;
            if (!combined.empty()) combined += L" ";
            combined += t;
        }
        if (ts >= 0.0 && !combined.empty()) {
            lines.push_back({ts, combined});
        }
    }
    return lines;
}

std::wstring StripBracketTags(std::wstring_view text) {
    std::wstring out;
    out.reserve(text.size());
    int parenDepth = 0;
    int bracketDepth = 0;
    for (size_t i = 0; i < text.size(); i++) {
        wchar_t c = text[i];
        if (c == L'(') {
            // Inspect inside parens; drop noise tags like (Official Video), (feat. ...), (Lyrics)
            size_t close = text.find(L')', i + 1);
            if (close != std::wstring_view::npos) {
                auto inner = text.substr(i + 1, close - i - 1);
                if (IContainsWide(inner, L"official") ||
                    IContainsWide(inner, L"lyric") ||
                    IContainsWide(inner, L"audio") ||
                    IContainsWide(inner, L"video") ||
                    IContainsWide(inner, L"visualizer") ||
                    IContainsWide(inner, L"feat") ||
                    IContainsWide(inner, L"ft.") ||
                    IContainsWide(inner, L"remaster") ||
                    IContainsWide(inner, L"explicit")) {
                    i = close;
                    continue;
                }
            }
            parenDepth++;
        } else if (c == L')' && parenDepth > 0) {
            parenDepth--;
        } else if (c == L'[') {
            size_t close = text.find(L']', i + 1);
            if (close != std::wstring_view::npos) {
                i = close;
                continue;
            }
            bracketDepth++;
        } else if (c == L']' && bracketDepth > 0) {
            bracketDepth--;
        }
        out.push_back(c);
    }
    return TrimWide(out);
}

std::wstring CleanArtistForLookup(std::wstring_view rawArtist) {
    std::wstring a = TrimWide(rawArtist);
    static constexpr const wchar_t* suffixes[] = {
        L" - Topic", L" – Topic", L"VEVO", L" Official"};
    for (auto* sfx : suffixes) {
        size_t len = wcslen(sfx);
        if (a.size() > len &&
            _wcsicmp(a.c_str() + a.size() - len, sfx) == 0) {
            a.resize(a.size() - len);
            a = TrimWide(a);
        }
    }
    // If multiple artists separated by comma or &, keep first for stricter LRCLIB /get
    return a;
}

std::wstring CleanTitleForLookup(std::wstring_view rawTitle) {
    std::wstring t = StripBracketTags(rawTitle);
    // Strip trailing " | ..."
    size_t bar = t.find(L" | ");
    if (bar != std::wstring::npos && bar > 2) {
        t = TrimWide(t.substr(0, bar));
    }
    return t;
}

struct CachedLyrics {
    bool found = false;
    bool synced = false;
    std::wstring source;
    std::vector<LyricLine> lines;
    int selectedIdx = -1;  // -1 = none/off
    std::vector<LyricsCandidate> candidates;
    bool picked = false;  // Chosen by hand in the popup
};

std::mutex g_lyricsCacheMutex;
std::unordered_map<std::wstring, CachedLyrics> g_lyricsCache;
std::deque<std::wstring> g_lyricsCacheOrder;

std::optional<CachedLyrics> GetCachedLyrics(std::wstring const& key) {
    std::lock_guard<std::mutex> lock(g_lyricsCacheMutex);
    auto it = g_lyricsCache.find(key);
    if (it == g_lyricsCache.end()) return std::nullopt;
    return it->second;
}

void PutCachedLyrics(std::wstring const& key, CachedLyrics val) {
    std::lock_guard<std::mutex> lock(g_lyricsCacheMutex);
    if (g_lyricsCache.find(key) == g_lyricsCache.end()) {
        g_lyricsCacheOrder.push_back(key);
        if (g_lyricsCacheOrder.size() > 64) {
            g_lyricsCache.erase(g_lyricsCacheOrder.front());
            g_lyricsCacheOrder.pop_front();
        }
    }
    g_lyricsCache[key] = std::move(val);
}

std::wstring FoldAccentsLower(std::wstring_view input) {
    if (input.empty()) return {};
    // Decompose NFD so base ASCII letters can be extracted cleanly
    int nfdLen = NormalizeString(NormalizationD, input.data(), (int)input.size(),
                                 nullptr, 0);
    std::wstring nfd;
    if (nfdLen > 0) {
        nfd.resize(nfdLen);
        int actual = NormalizeString(NormalizationD, input.data(),
                                     (int)input.size(), nfd.data(), nfdLen);
        if (actual > 0) nfd.resize(actual);
        else nfd = std::wstring(input);
    } else {
        nfd = std::wstring(input);
    }
    std::wstring out;
    out.reserve(nfd.size());
    for (wchar_t ch : nfd) {
        // Skip combining diacritical marks (U+0300..U+036F)
        if (ch >= 0x0300 && ch <= 0x036F) continue;
        wchar_t low = (wchar_t)std::towlower(ch);
        // Preserve non-ASCII scripts (Devanagari, Gurmukhi, Cyrillic, CJK, etc.)
        // because C-locale std::iswalnum only reliably covers ASCII.
        bool isNonAsciiWord = (low >= 0xC0) &&
                              !(low >= 0x2000 && low <= 0x206F) &&
                              !(low >= 0x3000 && low <= 0x303F);
        if (isNonAsciiWord || std::iswalnum(low) || low == L' ') {
            out.push_back(low);
        } else {
            out.push_back(L' ');
        }
    }
    return out;
}

std::vector<std::wstring> TokenizeForMatch(std::wstring_view s) {
    std::wstring norm = FoldAccentsLower(s);
    std::vector<std::wstring> tokens;
    std::wstringstream ss(norm);
    std::wstring w;
    while (ss >> w) {
        if (w == L"the" || w == L"and" || w == L"feat" || w == L"ft" ||
            w == L"with" || w == L"vs" || w == L"x") {
            continue;
        }
        tokens.push_back(std::move(w));
    }
    return tokens;
}

// Spelling-tolerant form of a word: romanized Hindi / Punjabi titles are
// written in many ways (Kahaan / Kahan, Pyaar / Pyar, Rabb / Rab).
std::wstring MatchKey(std::wstring const& word) {
    auto isConsonant = [](wchar_t c) {
        return c >= L'a' && c <= L'z' && !wcschr(L"aeiou", c);
    };
    std::wstring out;
    for (size_t i = 0; i < word.size(); i++) {
        wchar_t c = word[i];
        if (i + 1 < word.size() && word[i + 1] == c && (c == L'e' || c == L'o')) {
            c = (c == L'e') ? L'i' : L'u';
            i++;
        } else if (c == L'w') {
            c = L'v';
        } else if (c == L'z') {
            c = L'j';
        } else if (c == L'q') {
            c = L'k';
        } else if (c == L'h' && i > 0 && isConsonant(word[i - 1])) {
            continue;
        }
        if (!out.empty() && out.back() == c && !std::iswdigit(c)) continue;
        out.push_back(c);
    }
    return out;
}

std::vector<std::wstring> MatchKeys(std::wstring_view text) {
    static constexpr const wchar_t* kNoise[] = {
        L"official", L"video", L"audio", L"lyric", L"lyrics", L"lyrical",
        L"full", L"song", L"songs", L"music", L"hd", L"4k", L"visualizer",
        L"visualiser", L"topic", L"from", L"prod", L"by", L"remastered",
        L"explicit", L"latest", L"new", L"punjabi", L"hindi", L"vevo"};
    std::vector<std::wstring> all, kept;
    for (auto const& w : TokenizeForMatch(text)) {
        std::wstring key = MatchKey(w);
        if (key.empty()) continue;
        all.push_back(key);
        bool noise = false;
        for (auto* n : kNoise) noise = noise || w == n;
        if (!noise) kept.push_back(std::move(key));
    }
    return kept.empty() ? all : kept;
}

bool HasKey(std::vector<std::wstring> const& keys, std::wstring const& key) {
    return std::find(keys.begin(), keys.end(), key) != keys.end();
}

// The song name itself: up to the first "(...)", "[...]" or "|" addition.
std::wstring CoreTitle(std::wstring_view title) {
    std::wstring out;
    int depth = 0;
    for (wchar_t c : title) {
        if ((c == L'(' || c == L'[') && depth == 0 && !TrimWide(out).empty()) {
            break;
        } else if (c == L'(' || c == L'[') {
            depth++;
        } else if (c == L')' || c == L']') {
            if (depth > 0) depth--;
        } else if (c == L'|' && depth == 0 && !TrimWide(out).empty()) {
            break;
        } else if (depth == 0) {
            out.push_back(c);
        }
    }
    out = TrimWide(out);
    return out.empty() ? TrimWide(title) : out;
}

// True when the two artist fields share a complete name. A shared surname
// (Arijit Singh / Honey Singh) is not a match. `queryTitle` counts too: video
// titles name the artist while the artist field holds the channel.
bool ArtistMatchesQuery(std::wstring_view queryArtist,
                        std::wstring_view candArtist,
                        std::wstring_view queryTitle = L"") {
    auto names = [](std::wstring_view artists) {
        std::wstring text = ToLowerWide(artists);
        for (auto* sep : {L" feat. ", L" feat ", L" ft. ", L" ft ", L" x ",
                          L" and ", L" with ", L"&", L"/", L";", L"•", L"、"}) {
            for (size_t p; (p = text.find(sep)) != std::wstring::npos;) {
                text.replace(p, wcslen(sep), L",");
            }
        }
        std::vector<std::vector<std::wstring>> out;
        std::wstringstream ss(text);
        std::wstring name;
        while (std::getline(ss, name, L',')) {
            auto keys = MatchKeys(name);
            if (!keys.empty()) out.push_back(std::move(keys));
        }
        return out;
    };
    auto joined = [](std::vector<std::wstring> const& keys) {
        std::wstring out;
        for (auto const& k : keys) out += k;
        return out;
    };
    auto shares = [&](std::vector<std::vector<std::wstring>> const& list,
                      std::vector<std::wstring> const& other) {
        for (auto const& name : list) {
            bool allFound = true;
            for (auto const& k : name) allFound = allFound && HasKey(other, k);
            if (allFound && joined(name).size() >= 2) return true;
            if (joined(name).size() >= 6 && joined(name) == joined(other)) {
                return true;
            }
        }
        return false;
    };
    if (TrimWide(queryArtist).empty() && queryTitle.empty()) return true;
    auto queryKeys = MatchKeys(queryArtist);
    if (shares(names(queryArtist), MatchKeys(candArtist))) return true;
    auto candNames = names(candArtist);
    if (shares(candNames, queryKeys)) return true;
    // A title that is nothing but this name is the name of the song: "Breezy"
    // is not by the duo "Coco & Breezy".
    auto titleKeys = MatchKeys(queryTitle);
    std::erase_if(candNames, [&](std::vector<std::wstring> const& name) {
        return std::all_of(titleKeys.begin(), titleKeys.end(),
                           [&](auto const& k) { return HasKey(name, k); });
    });
    for (auto& k : titleKeys) queryKeys.push_back(std::move(k));
    return shares(candNames, queryKeys);
}

// 3: same title. 2: the query contains the whole candidate title plus words of
// its own. 1: the candidate has words the query lacks, or one word of a long
// title differs. 0: another song.
int TitleMatchScore(std::wstring_view queryTitle,
                    std::wstring_view candTitle,
                    std::wstring_view queryArtist = L"",
                    std::wstring_view candArtist = L"") {
    auto artistKeys = MatchKeys(queryArtist);
    for (auto& k : MatchKeys(candArtist)) artistKeys.push_back(std::move(k));
    auto withoutArtists = [&](std::vector<std::wstring> keys) {
        std::vector<std::wstring> kept;
        for (auto const& k : keys) {
            if (!HasKey(artistKeys, k)) kept.push_back(k);
        }
        return kept.empty() ? keys : kept;
    };
    auto q = withoutArtists(MatchKeys(CoreTitle(queryTitle)));
    auto c = withoutArtists(MatchKeys(CoreTitle(candTitle)));
    if (q.empty() || c.empty()) return 0;
    auto qAll = MatchKeys(queryTitle);
    auto cAll = MatchKeys(candTitle);
    // Another version (remix, slowed...) has its own timing: weak match only.
    int best = 3;
    for (auto* v : {L"remix", L"slowed", L"reverb", L"lofi", L"live", L"cover",
                    L"acoustic", L"unplugged", L"mashup", L"sped", L"karaoke",
                    L"instrumental"}) {
        std::wstring key = MatchKey(v);
        if (HasKey(cAll, key) && !HasKey(qAll, key)) best = 1;
    }
    int missingInCand = 0, missingInQuery = 0;
    for (auto const& k : q) missingInCand += !HasKey(cAll, k);
    for (auto const& k : c) missingInQuery += !HasKey(qAll, k);
    if (!missingInCand && !missingInQuery) return best;
    if (!missingInQuery) return std::min(best, 2);
    if (!missingInCand) return 1;
    return (missingInCand == 1 && missingInQuery == 1 && q.size() >= 4 &&
            c.size() >= 4)
               ? 1
               : 0;
}

bool TitleMatchesQuery(std::wstring_view queryTitle,
                       std::wstring_view candTitle) {
    return TitleMatchScore(queryTitle, candTitle) > 0;
}

struct LyricQuery {
    std::wstring title;   // As reported by the player.
    std::wstring artist;  // Cleaned; may be a channel name, or empty.
    double durationSec = 0.0;
};

// ============================================================================
// Hindi / Punjabi lyrics in English letters
// ============================================================================

// Devanagari and Gurmukhi have the same layout, so both are handled by the
// offset of a character in its block. The spelling follows the usual Hinglish
// (tera, main, nahi, jaaun), not a scientific transliteration.
bool IsIndicChar(wchar_t c) {
    return (c >= 0x0900 && c <= 0x097F && c != 0x0964 && c != 0x0965) ||
           (c >= 0x0A00 && c <= 0x0A7F);
}

// Words with a customary spelling that the rules below don't produce. The keys
// have no nukta dots, and a bindi in place of a chandrabindu.
std::wstring_view CustomaryRomanWord(std::wstring const& key) {
    static constexpr std::wstring_view kList =
        L"हम hum हमको humko हमने humne हमसे humse हमें humein हमसफर humsafar "
        L"हमनवा humnava हमदम humdam तो toh वो woh वह woh ये ye कि ki नहीं nahi "
        L"कहीं kahin यहीं yahin वहीं wahin हूं hoon यूं yun क्यूं kyun मां maa "
        L"समां samaa ऐ ae ए ae हाय haaye कुछ kuch बाहें baahein बांहें baahein "
        L"सिंह singh चांदनी chaandni बेवफा bewafa बेवफाई bewafaai बेवजह bewajah "
        L"बेसबर besabar जीवन jeevan जन्म janam महल mahal बहस bahas "
        L"केसरिया kesariya मुहब्बत mohabbat भाई bhai प्रिय priya उम्र umar "
        L"फिक्र fikar गुस्सा gussa खुदा khuda हृदय hriday रब्ब rabb सुबह subah "
        L"इंतजार intezaar इन्तजार intezaar बेइंतहा beintehaa मेहरबान meherbaan "
        L"मेहरबानी meherbaani एहसास ehsaas एहसान ehsaan तन्हा tanha "
        L"तन्हाई tanhaai बगैर baghair इश्क ishq आशिक aashiq आशिकी aashiqui "
        L"आशिकों aashiqon वक्त waqt हक haq जिंदगी zindagi जिन्दगी zindagi "
        L"जिंदा zinda जिंदगानी zindagaani बंदगी bandagi जरा zara जरूर zaroor "
        L"जरूरी zaroori जरूरत zaroorat जमाना zamaana जमाने zamaane जमीन zameen "
        L"जमीं zameen नजर nazar नजरें nazrein नजरों nazron नजारा nazaara "
        L"नजारे nazaare नजदीक nazdeek नजदीकियां nazdeekiyaan हजार hazaar "
        L"हजारों hazaaron आवाज aawaaz आवाजें aawaazein अंदाज andaaz मंजिल manzil "
        L"मंजिलें manzilein मजा maza मजे maze रोज roz बाजी baazi आजाद aazaad "
        L"इजाजत ijaazat इज्जत izzat जख्म zakhm जहर zeher जिद zid जिक्र zikr "
        L"जुल्फ zulf जुल्फें zulfein जुल्फों zulfon जुबां zubaan जुबान zubaan "
        L"जालिम zaalim जालिमा zaalima गजब ghazab गजल ghazal गलत galat "
        L"गम gham गमों ghamon दर्जी darzi कागज kaagaz दरवाजा darwaaza "
        L"दरवाजे darwaaze फिर phir फिरे phire सफर safar वफा wafa सिर्फ sirf "
        L"फना fanaa फिदा fida फिजा fiza फिजाओं fizaaon काफी kaafi काफिला kaafila "
        L"काफिर kaafir दफा dafa खफा khafa तूफान toofaan तूफां toofaan "
        L"फरिश्ता farishta फरिश्ते farishte फासला faasla फासले faasle फैसला faisla "
        L"फैसले faisle हफ्ता hafta रफ्तार raftaar तारीफ taareef तारीफें taareefein "
        L"शराफत sharaafat नफरत nafrat लिफाफा lifaafa फुर्सत fursat "
        L"फुरसत fursat फोन phone फकीर faqeer फितूर fitoor साफ saaf माफ maaf "
        L"माफी maafi मुसाफिर musaafir तकलीफ takleef शरीफ shareef अफसाना afsaana "
        L"अफसाने afsaane अफसोस afsos मुनाफा munaafa महफिल mehfil बेबी baby "
        L"लव love ਬੇਬੀ baby ਲਵ love ਫੋਨ phone ਸੂਟ suit ਸੂਟਾਂ suitaan ਯੋ yo "
        L"ਮੋਬਾਈਲ mobile ਫੋਟੋ photo ਬਾਰਡਰ border ਬ੍ਰਾਂਡ brand ਡਾਲਰ dollar ਕਾਰ car "
        L"ਕਾਰਾਂ kaaraan ਗੈਂਗ gang ਗਨ gun ਬੁਲੇਟ bullet फर्क farq फिलहाल filhaal "
        L"घुंघरू ghungroo यकीं yaqeen लम्हें lamhe ਚ ch ਐਨਾ enna ਐਨੀ enni ਐਨੇ enne "
        L"ਮੂੰਹ munh ਘੁੰਗਰੂ ghungroo ਫਿਲਹਾਲ filhaal ਯਕੀਨ yaqeen ਐ ae ਐਂ ae ਏ ae "
        L"ਏਂ ae ਓ oh ਪਾ paa ਲਾ laa ਮਾਂ maa ਨਾਂ naa ਬਿਨਾਂ bina ਗਿਆ gaya ਗਿਆਂ gayaan "
        L"ਕਿਉਂ kyun ਕਿਓਂ kyon ਨਈਂ nahi ਨਹੀਓਂ nahiyon ਨ੍ਹੀਂ nahi ਇਹਨਾਂ ehna ਉਹਨਾਂ ohna "
        L"ਓਹਨਾਂ ohna ਜਿਹਨਾਂ jehna ਜੀਹਨਾਂ jeehna ਇਨ੍ਹਾਂ inha ਉਨ੍ਹਾਂ unha ਜਿਨ੍ਹਾਂ jinha "
        L"ਤਰ੍ਹਾਂ tarah ਤਰਾਂ tarah ਕੱਲ੍ਹ kal ਕੱਲ kal ਚੱਲ chal ਸੱਕ shakk ਇਸਕ ishq "
        L"ਇਸਕੇ ishqe ਵਕਤ waqt ਹਕ haq ਹੱਕ haq ਵਾਲਾ waala ਵਾਲੀ waali ਵਾਲੇ waale "
        L"ਵਾਲਿਆ waaleya ਵਾਲਿਆਂ waaleyan ਵਾਲੀਆਂ waaliyan ਵਾਲੀਏ waaliye ਸਿੰਘ singh "
        L"ਸਾਂਭ saambh ਸਾਂਭੀ saambhi ਦੋਸਾਂਝ dosanjh ਦੋਸਾਂਝਾ dosanjha ਦੋਸਾਂਝਾਂ dosanjhan "
        L"ਚੰਡੀਗਡ੍ਹ chandigarh ਅੰਮ੍ਰਿਤਸਰ amritsar ਪਟਿਆਲਾ patiala ਪਟਿਆਲੇ patiale "
        L"ਜਿੰਦਗੀ zindagi ਜਰਾ zara ਨਜਰ nazar ਨਜਰਾਂ nazraan ਅੰਦਾਜ andaaz "
        L"ਅਵਾਜ awaaz ਆਵਾਜ aawaaz ਰੋਜ roz ਹਜਾਰ hazaar ਜਮਾਨਾ zamaana "
        L"ਜਮਾਨੇ zamaane ਇੱਜਤ izzat ਕਾਫੀ kaafi ਫਰਕ farak ਫਸਲ fasal "
        L"ਫਸਲਾਂ faslaan ਫਿਕਰ fikar ਫਿਕਰਾਂ fikraan ਫੈਨ fan ਫੈਸਲਾ faisla "
        L"ਫੈਸਲੇ faisle ਫੋਕੀ fokki ਫੁੱਲ phull ਸਾਫ saaf ਸਿਰਫ sirf ਸਫਰ safar "
        L"ਵਫਾ wafa ਬੇਵਫਾ bewafa ਤਰੀਫ tareef ਤਾਰੀਫ taareef ਨਫਰਤ nafrat "
        L"ਤੂਫਾਨ toofaan ਮਾਫ maaf ਅਫਸੋਸ afsos ਮਹਿਫਲ mehfil ਵਾਹਿਗੁਰੂ waheguru ";
    static const auto kWords = [] {
        std::unordered_map<std::wstring_view, std::wstring_view> words;
        for (size_t pos = 0; pos < kList.size();) {
            const size_t mid = kList.find(L' ', pos);
            const size_t end = kList.find(L' ', mid + 1);
            words[kList.substr(pos, mid - pos)] =
                kList.substr(mid + 1, end - mid - 1);
            pos = end + 1;
        }
        return words;
    }();
    auto it = kWords.find(key);
    return it == kWords.end() ? std::wstring_view{} : it->second;
}

std::wstring RomanizeIndicWord(std::wstring_view word) {
    // One consonant with its vowel, or a vowel of its own (letter == 0).
    struct Unit {
        int letter = 0;
        bool dot = false;        // Nukta
        bool breathy = false;    // Gurmukhi h written below it
        bool doubled = false;    // Addak before it
        wchar_t vowel = L'a';    // a A i I u U e E(ai) o O(au) R(ri), 0: none
        bool written = false;    // The vowel is written, not implied
        bool nasal = false;
    };
    const bool gurmukhi = word.front() >= 0x0A00;
    std::vector<Unit> units;
    std::wstring key;
    bool addak = false, tippi = false;
    for (wchar_t c : word) {
        if (c == 0x200C || c == 0x200D) continue;
        int o = c & 0x7F;
        if (o != 0x3C) key.push_back(!gurmukhi && o == 0x01 ? L'\x0902' : c);
        if (c == 0x0A33 || c == 0x0A36) {  // Dotted l and s
            key.back() = c == 0x0A33 ? L'\x0A32' : L'\x0A38';
        }
        static constexpr wchar_t kVowels[] = L"aAiIuUR\0eeeEoooO";  // 05..14
        static constexpr wchar_t kSigns[] = L"AiIuURReeeEoooO";     // 3E..4C
        // Letters that already contain the dot.
        static constexpr int kDotted[] = {0x15, 0x16, 0x17, 0x1C,
                                          0x21, 0x22, 0x2B, 0x2F};
        if (o >= 0x05 && o <= 0x14) {
            Unit u;
            u.vowel = kVowels[o - 0x05];
            u.written = true;
            if (u.vowel) units.push_back(u);
        } else if (o == 0x72 || o == 0x73) {  // Gurmukhi vowel carriers
            Unit u;
            u.vowel = o == 0x72 ? L'i' : L'u';
            u.written = true;
            units.push_back(u);
        } else if ((o >= 0x15 && o <= 0x39) || (o >= 0x58 && o <= 0x5F)) {
            Unit u;
            u.letter = o >= 0x58 ? kDotted[o - 0x58] : o;
            u.dot = o >= 0x58;
            u.doubled = std::exchange(addak, false);
            if (gurmukhi && !units.empty()) {
                Unit& prev = units.back();
                if (u.letter == 0x39 && prev.letter && !prev.vowel) {
                    prev.breathy = true;
                    prev.vowel = L'a';
                    continue;
                }
                if (tippi && (u.letter == 0x28 || u.letter == 0x2E)) {
                    prev.nasal = false;  // chann, kamm
                    u.doubled = true;
                }
            }
            tippi = false;
            units.push_back(u);
            if (o >= 0x58) {  // The key has the plain letter.
                key.back() = (wchar_t)((c & ~0x7F) | u.letter);
            }
        } else if (o == 0x71 && gurmukhi) {
            addak = true;
        } else if (units.empty()) {
            continue;
        } else if (o == 0x3C) {
            units.back().dot = true;
        } else if (o >= 0x3E && o <= 0x4C) {
            units.back().vowel = kSigns[o - 0x3E];
            units.back().written = true;
        } else if (o == 0x4D) {
            units.back().vowel = 0;
        } else if (o == 0x01 || o == 0x02 || (o == 0x70 && gurmukhi)) {
            units.back().nasal = true;
            tippi = o == 0x70;
        }
    }
    if (units.empty()) return {};
    if (auto known = CustomaryRomanWord(key); !known.empty()) {
        return std::wstring(known);
    }

    // The implied "a" is silent at the end of a word, and between two spoken
    // syllables (karana -> karna). Decided from the end, as each one depends on
    // the next.
    const int count = (int)units.size();
    auto silenceable = [&](int i) {
        return units[i].letter && units[i].vowel == L'a' && !units[i].written &&
               !units[i].nasal;
    };
    if (Unit const& last = units[count - 1]; count > 1 && silenceable(count - 1)) {
        const bool cluster = units[count - 2].vowel == 0;
        const bool sanskrit =
            cluster && !gurmukhi &&
            (last.letter == 0x2F || last.letter == 0x35 ||
             (last.letter == 0x30 && (units[count - 2].letter == 0x24 ||
                                      units[count - 2].letter == 0x26)));
        if (!sanskrit) units[count - 1].vowel = 0;
    }
    for (int i = count - 2; i > 0; i--) {
        Unit const& prev = units[i - 1];
        Unit const& next = units[i + 1];
        // After a nasal it is spoken (zindagi), except in mangdi and kambda.
        if (!silenceable(i) || prev.vowel == 0 || !next.letter ||
            next.vowel == 0 || next.doubled ||
            (prev.nasal && units[i].letter != 0x17 && units[i].letter != 0x2C)) {
            continue;
        }
        // Plurals keep it: aadat-ein, dhadkan-on, mohabbat-aan.
        if (i == count - 2 && next.nasal &&
            (next.vowel == L'e' || next.vowel == L'o' ||
             (gurmukhi && next.vowel == L'A')) &&
            (count >= 4 || next.letter == 0x24)) {
            continue;
        }
        // The prefix "be" (without) stays apart: be-khabar.
        if (i == 1 && prev.letter == 0x2C && prev.vowel == L'e' && count >= 4) {
            continue;
        }
        units[i].vowel = 0;
    }

    // leher, behen, reham
    const int lastLetter = units[count - 1].letter;
    const bool eheWord = !gurmukhi && count == 3 && units[0].vowel == L'a' &&
                         !units[0].written && !units[0].nasal &&
                         units[1].letter == 0x39 && silenceable(1) &&
                         units[2].vowel == 0 &&
                         (lastLetter == 0x30 || lastLetter == 0x15 ||
                          lastLetter == 0x28 || lastLetter == 0x2E);

    static constexpr const wchar_t* kLetters[] = {
        L"k",  L"kh", L"g",  L"gh", L"n",  L"ch", L"chh", L"j",  L"jh", L"n",
        L"t",  L"th", L"d",  L"dh", L"n",  L"t",  L"th",  L"d",  L"dh", L"n",
        L"n",  L"p",  L"ph", L"b",  L"bh", L"m",  L"y",   L"r",  L"r",  L"l",
        L"l",  L"l",  L"v",  L"sh", L"sh", L"s",  L"h"};
    std::wstring out;
    int vowels = 0;
    for (auto const& u : units) vowels += u.vowel != 0;
    for (int i = 0; i < count; i++) {
        Unit const& u = units[i];
        const Unit* prev = i > 0 ? &units[i - 1] : nullptr;
        const Unit* next = i + 1 < count ? &units[i + 1] : nullptr;
        const bool final = !next;
        const bool beforeVowel = next && !next->letter;

        if (u.letter) {
            std::wstring s = kLetters[u.letter - 0x15];
            if (u.dot) {
                if (u.letter == 0x15) s = L"q";
                if (u.letter == 0x17) s = L"gh";
                if (u.letter == 0x1C) s = L"z";
                if (u.letter == 0x2B) s = L"f";
                if (u.letter == 0x38) s = L"sh";
            }
            if (u.letter == 0x35 && !gurmukhi &&
                (u.vowel == L'a' || u.vowel == L'A' || u.vowel == L'o' ||
                 (prev && prev->vowel == 0 && u.vowel))) {
                s = L"w";
            }
            const bool afterCh = prev && prev->letter == 0x1A && !prev->vowel;
            if (u.letter == 0x1E && prev && prev->letter == 0x1C &&
                !prev->vowel) {
                out.back() = L'g';  // gyaan
                s = L"y";
            } else if (afterCh && (u.letter == 0x1A || u.letter == 0x1B)) {
                out.erase(out.size() - 2);  // accha, achha
                s = u.letter == 0x1A ? L"cch" : L"chh";
            }
            if (u.breathy && s.back() != L'h') s += L'h';  // padh
            if (u.doubled) {
                const bool aspirated = s.size() > 1;
                const bool beforeLetter =
                    u.vowel == 0 && next && next->letter != 0x30;
                if (!beforeLetter && !(final && aspirated && !u.vowel) &&
                    u.letter != 0x1B) {
                    s.insert(s.begin(), s[0]);
                }
            }
            out += s;
        }

        // ih, uh and ah sound like eh, oh and eh: reh, eh, oh, pehla.
        const bool beforeH = next && next->letter == 0x39;
        const bool closedH =
            beforeH && (next->vowel == 0 ||
                        (gurmukhi && next->vowel == L'i' && !beforeVowel));
        const bool afterEh = gurmukhi && u.letter == 0x39 && i == 1 &&
                             u.vowel == L'i' && prev->vowel == L'a';
        const wchar_t before = prev && !u.letter ? prev->vowel : 0;
        std::wstring v;
        switch (u.vowel) {
            case L'a':
                if (!u.letter && before) break;  // subhaa
                v = (i == 0 && (closedH || eheWord)) ||
                            (i == 1 && eheWord && lastLetter != 0x2E)
                        ? L"e"
                        : L"a";
                break;
            case L'A':
                if (before == L'i' || before == L'I') {
                    v = final ? (u.nasal ? L"yan" : L"ya") : L"yaa";
                    if (final && u.nasal) {
                        out += v;
                        continue;
                    }
                } else if (before && before != L'a' && before != L'u' &&
                           before != L'U') {
                    v = final ? L"ya" : L"yaa";
                } else {
                    v = final && !u.nasal && (u.letter || before) ? L"a" : L"aa";
                }
                break;
            case L'i':
                if (afterEh) {
                    // shehar, but keh and kehnda
                    if (i == count - 2 && !next->vowel && !u.nasal) v = L"a";
                    break;
                }
                if (next && !next->letter && next->vowel == L'A') {
                    // aa-i-aa: aaya. l-i-aa: leya. p-i-aa-r: pyaar.
                    if (before || i + 2 < count) break;
                    v = gurmukhi ? L"e" : L"i";
                } else {
                    v = gurmukhi && beforeH ? L"e" : L"i";
                }
                break;
            case L'I':
                if (before == L'a' || (before == L'A' && final)) v = L"y";
                v += final || beforeVowel || before ? L"i" : L"ee";
                if (final) {
                    out += v;  // nahi, kari: not nasal
                    continue;
                }
                break;
            case L'u':
                v = gurmukhi && beforeH && !next->written && !next->nasal ? L"o"
                                                                          : L"u";
                break;
            case L'U':
                if (final && gurmukhi) {
                    out += L"u";  // mainu
                    continue;
                }
                v = (final && !u.nasal) || before || beforeVowel ||
                            (gurmukhi && i > 0 && i == count - 2 &&
                             next->letter == 0x17)  // milugi
                        ? L"u"
                        : L"oo";
                break;
            case L'e':
                if (before && before != L'u' && before != L'U') v = L"y";
                v += final && u.nasal ? L"ei" : L"e";
                break;
            case L'E': v = L"ai"; break;
            case L'o':
                if (before == L'i' || before == L'I') v = L"y";
                v += L"o";
                break;
            case L'O': v = L"au"; break;
            case L'R': v = L"ri"; break;
        }
        out += v;
        if (u.nasal) {
            // sambhal, but saanp
            const bool labial =
                next && next->letter >= 0x2A && next->letter <= 0x2E &&
                (u.vowel == L'a' || u.vowel == L'i' || u.vowel == L'u');
            out += labial ? L"m" : L"n";
        }
    }
    return out;
}

// Whether a text has Hindi or Punjabi script that can be converted.
bool HasIndicScript(std::vector<LyricLine> const& lines) {
    for (auto const& line : lines) {
        for (wchar_t c : line.text) {
            if (IsIndicChar(c)) return true;
        }
    }
    return false;
}

std::wstring RomanizeIndicText(std::wstring_view text) {
    std::wstring out;
    bool startsLine = true;
    for (size_t i = 0; i < text.size();) {
        const wchar_t c = text[i];
        const int o = c & 0x7F;
        if (c == 0x0964 || c == 0x0965) {  // Full stop
            out.push_back(L'.');
            i++;
        } else if (!IsIndicChar(c)) {
            if (std::iswalnum(c)) startsLine = false;
            if (c != 0x200C && c != 0x200D) out.push_back(c);
            i++;
        } else if (o >= 0x66 && o <= 0x6F) {  // Digit
            out.push_back((wchar_t)(L'0' + o - 0x66));
            startsLine = false;
            i++;
        } else {
            size_t end = i;
            while (end < text.size() &&
                   ((IsIndicChar(text[end]) && (text[end] & ~0x7F) == (c & ~0x7F) &&
                     !((text[end] & 0x7F) >= 0x66 && (text[end] & 0x7F) <= 0x6F)) ||
                    text[end] == 0x200C || text[end] == 0x200D)) {
                end++;
            }
            std::wstring word = RomanizeIndicWord(text.substr(i, end - i));
            if (startsLine && !word.empty()) word[0] = std::towupper(word[0]);
            startsLine = startsLine && word.empty();
            out += word;
            i = end;
        }
    }
    return out;
}

// Share of letters that are not Latin (Devanagari, Gurmukhi, Urdu, Hangul...).
double NonLatinShare(std::vector<LyricLine> const& lines) {
    size_t latin = 0, other = 0;
    for (auto const& line : lines) {
        for (wchar_t c : line.text) {
            if ((c >= L'a' && c <= L'z') || (c >= L'A' && c <= L'Z') ||
                (c >= 0xC0 && c <= 0x24F) || (c >= 0x1E00 && c <= 0x1EFF)) {
                latin++;
            } else if (c >= 0x370 && !(c >= 0x2000 && c <= 0x303F) &&
                       c < 0xD800) {
                other++;
            }
        }
    }
    return latin + other ? (double)other / (double)(latin + other) : 0.0;
}

bool IsNativeScript(std::vector<LyricLine> const& lines) {
    return NonLatinShare(lines) > 0.25;
}

// Romanized lyrics stay well below 15% common English words, English text and
// translations are above 25%.
bool LooksEnglish(std::vector<LyricLine> const& lines) {
    static const std::set<std::wstring> kWords = {
        L"the", L"and", L"you", L"your", L"i",    L"a",    L"of",   L"in",
        L"my",  L"it",  L"that", L"on",  L"for",  L"with", L"are",  L"this",
        L"we",  L"but", L"not",  L"all", L"what", L"have", L"will", L"was",
        L"just", L"can", L"if",  L"am",  L"from", L"don",  L"t",    L"when",
        L"they", L"know", L"never", L"way", L"out", L"so", L"like", L"be"};
    size_t words = 0, english = 0;
    for (auto const& line : lines) {
        std::wstring word;
        for (wchar_t c : ToLowerWide(line.text) + L" ") {
            if (c >= L'a' && c <= L'z') {
                word.push_back(c);
            } else if (!word.empty()) {
                words++;
                english += kWords.count(word);
                word.clear();
            }
        }
    }
    return words >= 20 && (double)english / (double)words > 0.22;
}

std::optional<CachedLyrics> TryLoadSidecarLyrics(std::wstring const& mediaPath) {
    if (mediaPath.empty()) return std::nullopt;
    try {
        std::filesystem::path p(mediaPath);
        if (!p.has_parent_path()) return std::nullopt;
        std::filesystem::path lrcPath = p;
        lrcPath.replace_extension(L".lrc");
        if (std::filesystem::exists(lrcPath)) {
            std::ifstream ifs(lrcPath, std::ios::binary);
            std::string raw((std::istreambuf_iterator<char>(ifs)),
                            std::istreambuf_iterator<char>());
            auto lines = ParseLrcLyrics(Utf8ToWide(raw));
            if (!lines.empty()) {
                LyricsCandidate cand{p.stem().wstring(), L"", 0.0, true, true, 3,
                                     L"Local .lrc", lines};
                return CachedLyrics{true, true, L"Local .lrc", std::move(lines),
                                    0, {std::move(cand)}};
            }
        }
        std::filesystem::path srtPath = p;
        srtPath.replace_extension(L".srt");
        if (std::filesystem::exists(srtPath)) {
            std::ifstream ifs(srtPath, std::ios::binary);
            std::string raw((std::istreambuf_iterator<char>(ifs)),
                            std::istreambuf_iterator<char>());
            auto lines = ParseSrtLyrics(Utf8ToWide(raw));
            if (!lines.empty()) {
                LyricsCandidate cand{p.stem().wstring(), L"", 0.0, true, true, 3,
                                     L"Local .srt", lines};
                return CachedLyrics{true, true, L"Local .srt", std::move(lines),
                                    0, {std::move(cand)}};
            }
        }
    } catch (...) {
    }
    return std::nullopt;
}

std::wstring NormalizeSearchQuery(std::wstring_view s) {
    std::wstring out;
    out.reserve(s.size());
    bool prevSpace = true;
    for (wchar_t ch : s) {
        if (ch == L'&' || ch == L',' || ch == L'/' || ch == L'+' || ch == L'|' ||
            std::iswspace(ch)) {
            if (!prevSpace) {
                out.push_back(L' ');
                prevSpace = true;
            }
        } else {
            out.push_back(ch);
            prevSpace = false;
        }
    }
    while (!out.empty() && out.back() == L' ') out.pop_back();
    return out;
}

void AppendLyricsCandidate(std::vector<LyricsCandidate>& pool,
                           std::set<std::wstring>& seenIds,
                           std::wstring const& tr,
                           std::wstring const& ar,
                           double dur,
                           std::wstring const& syncedText,
                           std::wstring const& plainText,
                           std::wstring const& sourceTag,
                           LyricQuery const& query,
                           bool trustMatch = false) {
    if (syncedText.empty() && plainText.empty()) return;
    int titleScore =
        trustMatch ? 3 : TitleMatchScore(query.title, tr, query.artist, ar);
    if (titleScore == 0) return;

    // The text is part of the key: the romanized and the original-script
    // version of a song often share title, artist and length.
    std::wstring dedup =
        ToLowerWide(tr) + L"|" + ToLowerWide(ar) + L"|" +
        std::to_wstring((int)std::llround(dur)) + L"|" +
        std::to_wstring(std::hash<std::wstring>{}(syncedText + plainText));
    if (!seenIds.insert(std::move(dedup)).second) return;

    LyricsCandidate c;
    c.trackName = tr;
    c.artistName = ar;
    c.durationSec = dur;
    c.titleScore = titleScore;
    c.artistMatched =
        trustMatch || ArtistMatchesQuery(query.artist, ar, query.title);

    if (!syncedText.empty()) {
        c.lines = ParseLrcLyrics(syncedText);
        c.synced = !c.lines.empty();
        c.source = sourceTag;
    }
    if (c.lines.empty() && !plainText.empty()) {
        c.lines = ParsePlainLyrics(plainText);
        c.synced = false;
        c.source = sourceTag + L" (unsynced)";
    }
    // NetEase starts with credits in Chinese ("lyrics by : ...").
    std::erase_if(c.lines, [](LyricLine const& line) {
        return line.text.size() > 1 && line.text[0] >= 0x4E00 &&
               line.text[0] <= 0x9FFF &&
               line.text.substr(0, 14).find_first_of(L":：") !=
                   std::wstring::npos;
    });
    if (c.lines.empty()) return;
    pool.push_back(std::move(c));
}

// Whether a result is certain enough to be shown without the user picking it.
bool IsConfidentMatch(LyricsCandidate const& c, double durationSec) {
    bool known = durationSec > 15.0 && c.durationSec > 15.0;
    double diff = known ? std::abs(c.durationSec - durationSec) : 0.0;
    if (c.artistMatched) {
        if (c.titleScore == 3) return diff <= 35.0;
        return known && diff <= 4.0;
    }
    // Unknown artist (a channel name, or another script): only the same title
    // of several words with the same length.
    return c.titleScore == 3 && known && diff <= 2.0 &&
           MatchKeys(CoreTitle(c.trackName)).size() >= 2;
}

bool HasConfidentSynced(std::vector<LyricsCandidate> const& pool,
                        double durationSec,
                        bool romanizedOnly = false,
                        double maxLengthDiff = 35.0) {
    for (auto const& c : pool) {
        const bool known = durationSec > 15.0 && c.durationSec > 15.0;
        if (c.synced && IsConfidentMatch(c, durationSec) &&
            (!known ||
             std::abs(c.durationSec - durationSec) <= maxLengthDiff) &&
            !(romanizedOnly && IsNativeScript(c.lines))) {
            return true;
        }
    }
    return false;
}

bool FetchLyricsFromLrclib(std::wstring const& cleanTitle,
                           std::wstring const& cleanArtist,
                           std::wstring const& splitArtist,
                           std::wstring const& splitTitle,
                           std::wstring const& effectiveTitle,
                           LyricQuery const& lyricQuery,
                           std::vector<LyricsCandidate>& pool,
                           std::set<std::wstring>& seenIds) {
    const double durationSec = lyricQuery.durationSec;
    bool anyHttpOk = false;
    auto request = [](std::string const& path) {
        for (int attempt = 0;; attempt++) {
            auto http = HttpGet(L"lrclib.net", INTERNET_DEFAULT_HTTPS_PORT,
                                Utf8ToWide(path), true, 6000);
            // "Too many requests" needs a longer pause and may last a little.
            const bool busy = http.statusCode == 429;
            const bool failed = http.statusCode == 0 || http.statusCode >= 500;
            if ((!busy && !failed) || attempt >= (busy ? 2 : 1) ||
                WaitForStop(busy ? 1500 * (attempt + 1) : 500)) {
                return http;
            }
        }
    };
    auto collectObject = [&](JsonValue const& obj) {
        std::wstring tr = Utf8ToWide(obj.GetString("trackName"));
        std::wstring ar = Utf8ToWide(obj.GetString("artistName"));
        double dur = obj.GetDouble("duration", 0.0);
        std::wstring synced = Utf8ToWide(obj.GetString("syncedLyrics"));
        std::wstring plain = Utf8ToWide(obj.GetString("plainLyrics"));
        AppendLyricsCandidate(pool, seenIds, tr, ar, dur, synced, plain,
                              L"LRCLIB", lyricQuery);
    };

    auto tryGet = [&](std::wstring const& artist, std::wstring const& track) {
        if (track.empty()) return;
        std::string path = "/api/get?track_name=" + UrlEncode(WideToUtf8(track));
        if (!artist.empty()) {
            path += "&artist_name=" + UrlEncode(WideToUtf8(artist));
        }
        if (durationSec > 10.0) {
            path += "&duration=" + std::to_string((int)std::llround(durationSec));
        }
        auto http = request(path);
        if (http.statusCode == 200 || http.statusCode == 404) anyHttpOk = true;
        if (http.statusCode == 200) {
            auto j = JsonParser(http.body).Parse();
            if (j && j->type == JsonValue::Object) collectObject(*j);
            else {
                Wh_Log(L"Better Media Player: LRCLIB /api/get JSON parse failed (bytes=%zu)",
                       http.body.size());
            }
        } else if (http.statusCode != 404) {
            Wh_Log(L"Better Media Player: LRCLIB /api/get status=%d bytes=%zu",
                   http.statusCode, http.body.size());
        }
    };

    // With an artist: searches the title and artist fields, else everywhere.
    auto trySearch = [&](std::wstring const& query,
                         std::wstring const& artist = L"") {
        std::wstring q = NormalizeSearchQuery(query);
        if (q.empty() || g_unloading.load()) return;
        std::string path = (artist.empty() ? "/api/search?q="
                                           : "/api/search?track_name=") +
                           UrlEncode(WideToUtf8(q));
        if (!artist.empty()) {
            path += "&artist_name=" + UrlEncode(WideToUtf8(artist));
        }
        auto http = request(path);
        if (http.statusCode == 200 || http.statusCode == 404) anyHttpOk = true;
        if (http.statusCode != 200) {
            Wh_Log(L"Better Media Player: LRCLIB /api/search('%s') status=%d bytes=%zu",
                   q.c_str(), http.statusCode, http.body.size());
            return;
        }
        auto j = JsonParser(http.body).Parse();
        if (!j || j->type != JsonValue::Array) {
            Wh_Log(L"Better Media Player: LRCLIB /api/search('%s') JSON parse failed (bytes=%zu)",
                   q.c_str(), http.body.size());
            return;
        }
        for (auto const& item : j->arrVal) collectObject(item);
    };

    if (!cleanArtist.empty()) {
        std::wstring firstArtist =
            TrimWide(cleanArtist.substr(0, cleanArtist.find_first_of(L",&")));
        tryGet(cleanArtist, cleanTitle);
        trySearch(cleanTitle, firstArtist);
        trySearch(firstArtist + L" " + cleanTitle);
    }
    if (!splitArtist.empty() && !splitTitle.empty()) {
        trySearch(splitArtist + L" " + splitTitle);
    }
    if (!HasConfidentSynced(pool, durationSec)) trySearch(effectiveTitle);
    return anyHttpOk;
}

// The lyrics that YouTube Music shows (licensed from LyricFind and Musixmatch),
// read the way its own web and Android apps do, without an account.
bool FetchLyricsFromYouTubeMusic(std::wstring const& effectiveArtist,
                                 std::wstring const& effectiveTitle,
                                 LyricQuery const& lyricQuery,
                                 std::vector<LyricsCandidate>& pool,
                                 std::set<std::wstring>& seenIds) {
    bool answered = false;
    // `fields` names the part of the answer that is needed; a whole one is up
    // to 100 times larger.
    auto request = [&](const wchar_t* endpoint, bool androidApp,
                       std::string const& params, const wchar_t* fields) {
        std::string body =
            std::string("{\"context\":{\"client\":{\"clientName\":\"") +
            (androidApp ? "ANDROID_MUSIC\",\"clientVersion\":\"7.21.50"
                        : "WEB_REMIX\",\"clientVersion\":\"1.20250310.01.00") +
            "\",\"hl\":\"en\"}}," + params + "}";
        auto http = HttpGet(
            L"music.youtube.com", INTERNET_DEFAULT_HTTPS_PORT,
            std::wstring(L"/youtubei/v1/") + endpoint + L"?prettyPrint=false",
            true, 6000,
            std::wstring(L"Content-Type: application/json\r\n"
                         L"X-Goog-FieldMask: ") + fields,
            body);
        std::optional<JsonValue> json;
        if (http.statusCode == 200) {
            answered = true;
            json = JsonParser(http.body).Parse();
        } else {
            Wh_Log(L"Better Media Player: YouTube Music %s status=%d", endpoint,
                   http.statusCode);
        }
        return json ? std::move(*json) : JsonValue{};
    };
    auto all = [](JsonValue const& json, const char* key) {
        std::vector<const JsonValue*> out;
        CollectJson(json, key, out);
        return out;
    };
    auto textOf = [&](JsonValue const& json) {
        std::string text;
        for (auto const* run : all(json, "text")) {
            if (run->type == JsonValue::String) text += run->strVal;
        }
        return Utf8ToWide(text);
    };

    std::string search;
    for (char c : WideToUtf8(NormalizeSearchQuery(effectiveArtist + L" " +
                                                  effectiveTitle))) {
        if (c == '"' || c == '\\') search.push_back('\\');
        if ((unsigned char)c >= 0x20) search.push_back(c);
    }
    if (search.empty()) return false;
    auto lookup = [&](bool videos) {
        auto results = request(
            L"search", false,
            std::string("\"params\":\"") +
                (videos ? "EgWKAQIQAWoMEA4QChADEAQQCRAF"
                        : "EgWKAQIIAWoMEA4QChADEAQQCRAF") +
                "\",\"query\":\"" + search + "\"",
            L"contents.tabbedSearchResultsRenderer.tabs.tabRenderer.content."
            L"sectionListRenderer.contents.musicShelfRenderer.contents."
            L"musicResponsiveListItemRenderer(playlistItemData,flexColumns."
            L"musicResponsiveListItemFlexColumnRenderer.text.runs.text)");

        struct Hit {
            std::string videoId;
            LyricsCandidate song;  // Without lyrics so far.
            double diff = 0.0;
        };
        std::vector<Hit> hits;
        for (auto const* item : all(results, "musicResponsiveListItemRenderer")) {
            auto const* id = item->Get("playlistItemData");
            auto const* columns = item->Get("flexColumns");
            if (!id || !columns || columns->arrVal.size() < 2) continue;
            Hit hit;
            hit.videoId = id->GetString("videoId");
            hit.song.trackName = textOf(columns->arrVal[0]);
            // "Artist • Album • 3:03" or "Artist • 5M views • 3:03"
            const std::wstring details = textOf(columns->arrVal[1]);
            const size_t first = details.find(L" • "), last = details.rfind(L" • ");
            if (hit.videoId.empty() || first == std::wstring::npos) continue;
            hit.song.artistName = details.substr(0, first);
            std::wstringstream length(details.substr(last + 3));
            for (std::wstring part; std::getline(length, part, L':');) {
                hit.song.durationSec =
                    hit.song.durationSec * 60.0 + wcstod(part.c_str(), nullptr);
            }
            hit.song.titleScore =
                TitleMatchScore(lyricQuery.title, hit.song.trackName,
                                lyricQuery.artist, hit.song.artistName);
            hit.song.artistMatched = ArtistMatchesQuery(
                lyricQuery.artist, hit.song.artistName, lyricQuery.title);
            if (!hit.song.titleScore ||
                !IsConfidentMatch(hit.song, lyricQuery.durationSec)) {
                continue;
            }
            hit.diff = lyricQuery.durationSec > 15.0
                           ? std::abs(hit.song.durationSec - lyricQuery.durationSec)
                           : 0.0;
            if (videos && hit.diff > 3.0) continue;
            hits.push_back(std::move(hit));
        }
        std::stable_sort(hits.begin(), hits.end(), [](Hit const& a, Hit const& b) {
            if (a.song.titleScore != b.song.titleScore) {
                return a.song.titleScore > b.song.titleScore;
            }
            return a.diff < b.diff;
        });
        if (hits.size() > 2) hits.resize(2);

        for (auto const& hit : hits) {
            // The id of the "Lyrics" tab of this song.
            auto tabs = request(
                L"next", false,
                "\"isAudioOnly\":true,\"videoId\":\"" + hit.videoId + "\"",
                L"contents.singleColumnMusicWatchNextResultsRenderer.tabbedRenderer."
                L"watchNextTabbedResultsRenderer.tabs.tabRenderer.endpoint."
                L"browseEndpoint.browseId");
            std::string page;
            for (auto const* id : all(tabs, "browseId")) {
                if (id->strVal.starts_with("MPLY")) page = id->strVal;
            }
            if (page.empty()) continue;
            page = "\"browseId\":\"" + page + "\"";

            std::wstring synced, plain, provider;
            auto timed = request(L"browse", true, page,
                                 L"contents.elementRenderer.newElement.type."
                                 L"componentType.model.timedLyricsModel.lyricsData");
            for (auto const* list : all(timed, "timedLyricsData")) {
                for (auto const& line : list->arrVal) {
                    const std::wstring words =
                        Utf8ToWide(line.GetString("lyricLine"));
                    plain += words + L"\n";
                    // Lyrics of a video have no times.
                    auto const* range = line.Get("cueRange");
                    if (!range) continue;
                    const int ms = (int)range->GetDouble("startTimeMilliseconds");
                    wchar_t stamp[32];
                    swprintf_s(stamp, L"[%02d:%02d.%03d]", ms / 60000,
                               ms / 1000 % 60, ms % 1000);
                    synced += stamp + words + L"\n";
                }
            }
            for (auto const* text : all(timed, "sourceMessage")) {
                provider = Utf8ToWide(text->strVal);
            }
            if (plain.empty()) {
                auto shelf = request(L"browse", false, page,
                                     L"contents.sectionListRenderer.contents."
                                     L"musicDescriptionShelfRenderer(description,"
                                     L"footer)");
                for (auto const* text : all(shelf, "description")) {
                    plain = textOf(*text);
                }
                for (auto const* text : all(shelf, "footer")) {
                    provider = textOf(*text);
                }
            }
            // "Source: LyricFind"
            if (size_t colon = provider.find(L": "); colon != std::wstring::npos) {
                provider = provider.substr(colon + 2);
            }
            AppendLyricsCandidate(
                pool, seenIds, hit.song.trackName, hit.song.artistName,
                hit.song.durationSec, synced, plain,
                provider.empty() ? L"YT Music" : L"YT Music / " + provider,
                lyricQuery);
            if (!synced.empty() && hit.diff <= 3.0) break;
        }
    };
    lookup(false);
    // Some songs are there as a video only.
    if (!g_unloading.load() &&
        std::none_of(pool.begin(), pool.end(), [&](LyricsCandidate const& c) {
            return IsConfidentMatch(c, lyricQuery.durationSec);
        })) {
        lookup(true);
    }
    return answered;
}

bool FetchLyricsFromNetease(std::wstring const& effectiveArtist,
                            std::wstring const& effectiveTitle,
                            LyricQuery const& lyricQuery,
                            std::vector<LyricsCandidate>& pool,
                            std::set<std::wstring>& seenIds) {
    std::wstring q = NormalizeSearchQuery(
        effectiveArtist.empty() ? effectiveTitle
                                : (effectiveArtist + L" " + effectiveTitle));
    if (q.empty()) return false;

    constexpr wchar_t NE_HDRS[] =
        L"Referer: https://music.163.com/\r\nCookie: os=pc\r\n";
    std::string searchPath =
        "/api/search/get?s=" + UrlEncode(WideToUtf8(q)) + "&type=1&limit=8";
    auto http = HttpGet(L"music.163.com", INTERNET_DEFAULT_HTTPS_PORT,
                        Utf8ToWide(searchPath), true, 6000, NE_HDRS);
    if (http.statusCode != 200) {
        Wh_Log(L"Better Media Player: NetEase search('%s') status=%d bytes=%zu",
               q.c_str(), http.statusCode, http.body.size());
        return false;
    }
    auto j = JsonParser(http.body).Parse();
    if (!j || j->type != JsonValue::Object) {
        Wh_Log(L"Better Media Player: NetEase search('%s') JSON parse failed (bytes=%zu)",
               q.c_str(), http.body.size());
        return false;
    }
    auto const* result = j->Get("result");
    auto const* songs = result ? result->Get("songs") : nullptr;
    if (!songs || songs->type != JsonValue::Array) return true;

    struct SongHit {
        long long id = 0;
        std::wstring name;
        std::wstring artists;
        double durSec = 0.0;
        bool artistMatch = false;
    };
    std::vector<SongHit> hits;
    for (auto const& s : songs->arrVal) {
        long long id = (long long)s.GetDouble("id", 0.0);
        std::wstring name = Utf8ToWide(s.GetString("name"));
        if (id <= 0 || name.empty()) continue;
        std::wstring joinedArtists;
        if (auto const* arts = s.Get("artists");
            arts && arts->type == JsonValue::Array) {
            for (auto const& a : arts->arrVal) {
                std::wstring an = Utf8ToWide(a.GetString("name"));
                if (an.empty()) continue;
                if (!joinedArtists.empty()) joinedArtists += L", ";
                joinedArtists += an;
            }
        }
        double durSec = s.GetDouble("duration", 0.0) / 1000.0;
        if (!TitleMatchScore(lyricQuery.title, name, lyricQuery.artist,
                             joinedArtists)) {
            continue;
        }
        bool am = ArtistMatchesQuery(lyricQuery.artist, joinedArtists,
                                     lyricQuery.title);
        hits.push_back({id, name, joinedArtists, durSec, am});
    }
    std::stable_sort(hits.begin(), hits.end(),
                     [](SongHit const& a, SongHit const& b) {
                         return a.artistMatch > b.artistMatch;
                     });

    int fetched = 0;
    for (auto const& h : hits) {
        if (fetched >= 3 || g_unloading.load()) break;
        fetched++;
        std::string lyrPath = "/api/song/lyric?id=" + std::to_string(h.id) +
                              "&lv=-1&kv=-1&tv=-1";
        auto lyrHttp = HttpGet(L"music.163.com", INTERNET_DEFAULT_HTTPS_PORT,
                               Utf8ToWide(lyrPath), true, 5000, NE_HDRS);
        if (lyrHttp.statusCode != 200) continue;
        auto lj = JsonParser(lyrHttp.body).Parse();
        if (!lj || lj->type != JsonValue::Object) continue;
        auto const* lrcObj = lj->Get("lrc");
        if (!lrcObj) continue;
        std::wstring lrcStr = Utf8ToWide(lrcObj->GetString("lyric"));
        if (lrcStr.empty()) continue;
        AppendLyricsCandidate(pool, seenIds, h.name, h.artists, h.durSec,
                              lrcStr, lrcStr, L"NetEase", lyricQuery);
    }
    return true;
}

void FetchLyricsFromMusixmatch(std::wstring const& effectiveArtist,
                               std::wstring const& effectiveTitle,
                               LyricQuery const& lyricQuery,
                               std::wstring const& userToken,
                               std::vector<LyricsCandidate>& pool,
                               std::set<std::wstring>& seenIds) {
    if (userToken.empty() || effectiveTitle.empty()) return;
    std::string qTrack = UrlEncode(WideToUtf8(effectiveTitle));
    std::string qArtist = UrlEncode(WideToUtf8(effectiveArtist));
    std::string tok = UrlEncode(WideToUtf8(userToken));

    auto queryEndpoint = [&](std::string const& endpoint, bool syncedKind) -> bool {
        std::string path = "/ws/1.1/" + endpoint +
                           "?format=json&app_id=web-desktop-app-v1.0"
                           "&usertoken=" +
                           tok + "&q_track=" + qTrack;
        if (!qArtist.empty()) path += "&q_artist=" + qArtist;
        if (syncedKind) path += "&subtitle_format=lrc";
        auto http = HttpGet(L"apic-desktop.musixmatch.com",
                            INTERNET_DEFAULT_HTTPS_PORT, Utf8ToWide(path),
                            true, 4000,
                            L"Cookie: x-mxm-user-id=;\r\n");
        if (http.statusCode != 200) return false;
        auto j = JsonParser(http.body).Parse();
        auto const* msg = j ? j->Get("message") : nullptr;
        auto const* hdr = msg ? msg->Get("header") : nullptr;
        if (!hdr || (int)hdr->GetDouble("status_code", 0.0) != 200) return false;
        auto const* body = msg->Get("body");
        if (!body) return false;

        std::wstring rawText;
        if (syncedKind) {
            if (auto const* sub = body->Get("subtitle")) {
                rawText = Utf8ToWide(sub->GetString("subtitle_body"));
            }
        } else {
            if (auto const* lyr = body->Get("lyrics")) {
                rawText = Utf8ToWide(lyr->GetString("lyrics_body"));
            }
        }
        if (rawText.empty()) return false;
        size_t before = pool.size();
        AppendLyricsCandidate(
            pool, seenIds, effectiveTitle, effectiveArtist,
            lyricQuery.durationSec,
            syncedKind ? rawText : L"", syncedKind ? L"" : rawText,
            L"Musixmatch", lyricQuery, true);
        return pool.size() > before;
    };

    if (!queryEndpoint("matcher.subtitle.get", true)) {
        queryEndpoint("matcher.lyrics.get", false);
    }
}

// Gives lyrics that were timed for another cut of the song (a video without
// the intro of the audio version) the timing of `ref`, a version with the right
// length. Only when most lines agree on one shift, so never for another song.
bool AlignTiming(LyricsCandidate& c, LyricsCandidate const& ref) {
    std::vector<double> shifts;
    size_t own = 0, other = 0;
    for (auto const& line : ref.lines) other += line.timeSec >= 0.0;
    for (auto const& line : c.lines) {
        if (line.timeSec < 0.0) continue;
        own++;
        for (auto const& refLine : ref.lines) {
            double shift = refLine.timeSec - line.timeSec;
            if (refLine.timeSec >= 0.0 && std::abs(shift) <= 60.0) {
                shifts.push_back(shift);
            }
        }
    }
    const size_t lines = std::min(own, other);
    if (lines < 12) return false;
    std::sort(shifts.begin(), shifts.end());
    size_t best = 0, bestFirst = 0;
    for (size_t first = 0, last = 0; last < shifts.size(); last++) {
        while (shifts[last] - shifts[first] > 0.6) first++;
        if (last - first + 1 > best) {
            best = last - first + 1;
            bestFirst = first;
        }
    }
    if ((double)best < 0.7 * (double)lines) return false;
    const double shift = shifts[bestFirst + best / 2];
    for (auto& line : c.lines) {
        if (line.timeSec >= 0.0) {
            line.timeSec = std::max(0.0, line.timeSec + shift);
        }
    }
    c.durationSec = ref.durationSec;
    return true;
}

void ConvertToEnglishLetters(std::vector<LyricLine>& lines) {
    for (auto& line : lines) line.text = RomanizeIndicText(line.text);
}

// Puts a copy in English letters before the best version in Hindi or Punjabi
// script. A romanized version by a person, ranked higher, stays first.
void AddConvertedLyrics(CachedLyrics& res) {
    auto original = std::find_if(
        res.candidates.begin(), res.candidates.end(),
        [](LyricsCandidate const& c) { return HasIndicScript(c.lines); });
    if (original == res.candidates.end()) return;
    LyricsCandidate copy = *original;
    copy.converted = true;
    ConvertToEnglishLetters(copy.lines);
    const int idx = (int)(original - res.candidates.begin());
    if (res.selectedIdx == idx) {
        res.lines = copy.lines;
    } else if (res.selectedIdx > idx) {
        res.selectedIdx++;
    }
    res.candidates.insert(original, std::move(copy));
}

CachedLyrics FinalizeLyricsCandidates(std::vector<LyricsCandidate> pool,
                                      double durationSec,
                                      bool preferRomanized) {
    struct Ranked {
        LyricsCandidate c;
        bool confident;
        int kind;
        int title;
        double diff;
    };
    bool hasNative = false;
    for (auto const& c : pool) {
        hasNative = hasNative || (IsConfidentMatch(c, durationSec) &&
                                  IsNativeScript(c.lines));
    }
    auto rightLength = [&](LyricsCandidate const& c) {
        return durationSec > 15.0 && std::abs(c.durationSec - durationSec) <= 1.5;
    };
    for (auto& c : pool) {
        if (!c.synced || !c.artistMatched || c.titleScore < 3 || rightLength(c)) {
            continue;
        }
        const bool native = IsNativeScript(c.lines);
        for (auto const& ref : pool) {
            if (ref.synced && rightLength(ref) &&
                IsConfidentMatch(ref, durationSec) &&
                IsNativeScript(ref.lines) != native && AlignTiming(c, ref)) {
                break;
            }
        }
    }
    std::vector<Ranked> ranked;
    for (auto& c : pool) {
        Ranked r{};
        r.confident = IsConfidentMatch(c, durationSec);
        bool known = durationSec > 15.0 && c.durationSec > 15.0;
        r.diff = known ? std::abs(c.durationSec - durationSec) : 6.0;
        bool goodTiming = c.synced && r.diff <= 6.0;
        bool native = IsNativeScript(c.lines);
        // An English translation is not a romanized version.
        bool translation =
            IContainsWide(c.trackName, L"translat") ||
            (hasNative && !native && LooksEnglish(c.lines));
        bool preferred = !translation && (native != preferRomanized);
        // Correct timing first (the bar and seeking need it), then the script.
        r.kind = (goodTiming ? 8 : c.synced ? 4 : 0) + (preferred ? 2 : 0) +
                 (translation ? 0 : 1);
        r.title = std::min(c.titleScore, 2);
        r.c = std::move(c);
        ranked.push_back(std::move(r));
    }
    std::stable_sort(ranked.begin(), ranked.end(),
                     [](Ranked const& a, Ranked const& b) {
                         if (a.confident != b.confident) return a.confident;
                         if (a.title != b.title) return a.title > b.title;
                         if (a.kind != b.kind) return a.kind > b.kind;
                         if (a.c.artistMatched != b.c.artistMatched)
                             return a.c.artistMatched;
                         return std::llround(a.diff) < std::llround(b.diff);
                     });

    // The same text with the same timing is one choice in the switcher.
    CachedLyrics res;
    std::set<std::wstring> shown;
    for (auto& r : ranked) {
        std::wstring key =
            std::to_wstring(std::llround(r.c.lines.front().timeSec));
        for (auto const& line : r.c.lines) key += L"\n" + ToLowerWide(line.text);
        if (!shown.insert(std::move(key)).second) continue;
        if (res.candidates.empty() && r.confident) res.selectedIdx = 0;
        res.candidates.push_back(std::move(r.c));
        if (res.candidates.size() >= 14) break;
    }
    if (res.selectedIdx == 0) {
        res.found = true;
        res.synced = res.candidates[0].synced;
        res.source = res.candidates[0].source;
        res.lines = res.candidates[0].lines;
    }
    return res;
}

// Queries the enabled lyrics services. `currentDuration` is asked again after
// the queries: players report a new track before its length.
CachedLyrics LookupLyricsOnline(std::wstring const& title,
                                std::wstring const& artist,
                                std::function<double()> currentDuration,
                                Settings const& s,
                                bool& anyRemoteOk) {
    // The core first: without its "(Official Video)" a title such as
    // "Song (Official Video) Label | ..." would keep the label.
    std::wstring cleanTitle = CleanTitleForLookup(CoreTitle(title));
    std::wstring cleanArtist = CleanArtistForLookup(artist);
    // "Artist: Title" / "Artist - Title" by that same artist.
    if (!cleanArtist.empty() && cleanTitle.size() > cleanArtist.size() + 2 &&
        ToLowerWide(cleanTitle.substr(0, cleanArtist.size())) ==
            ToLowerWide(cleanArtist)) {
        std::wstring rest = TrimWide(cleanTitle.substr(cleanArtist.size()));
        if (rest.size() > 2 && (rest[0] == L':' || rest[0] == L'-')) {
            cleanTitle = TrimWide(rest.substr(1));
        }
    }
    std::wstring splitArtist, splitTitle;
    if (size_t dash = cleanTitle.find(L" - "); dash != std::wstring::npos) {
        splitArtist = TrimWide(cleanTitle.substr(0, dash));
        splitTitle = TrimWide(cleanTitle.substr(dash + 3));
    }
    std::wstring effectiveArtist =
        !cleanArtist.empty() ? cleanArtist : splitArtist;
    std::wstring effectiveTitle =
        (!splitTitle.empty() && cleanArtist.empty()) ? splitTitle : cleanTitle;
    LyricQuery query{title, cleanArtist, currentDuration()};

    std::vector<LyricsCandidate> pool;
    std::set<std::wstring> seenIds;
    if (!s.musixmatchToken.empty()) {
        FetchLyricsFromMusixmatch(effectiveArtist, effectiveTitle, query,
                                  s.musixmatchToken, pool, seenIds);
    }
    if (s.lyricsOnlineLookup && !g_unloading.load()) {
        if (FetchLyricsFromLrclib(cleanTitle, cleanArtist, splitArtist,
                                  splitTitle, effectiveTitle, query, pool,
                                  seenIds)) {
            anyRemoteOk = true;
        }
    }
    query.durationSec = currentDuration();
    if (s.youtubeMusicLyrics && !g_unloading.load() &&
        !HasConfidentSynced(pool, query.durationSec, s.preferRomanizedLyrics,
                            3.0)) {
        if (FetchLyricsFromYouTubeMusic(effectiveArtist, effectiveTitle, query,
                                        pool, seenIds)) {
            anyRemoteOk = true;
        }
    }
    if (s.enableNeteaseLyrics && !g_unloading.load() &&
        !HasConfidentSynced(pool, query.durationSec,
                            s.preferRomanizedLyrics)) {
        if (FetchLyricsFromNetease(effectiveArtist, effectiveTitle, query, pool,
                                   seenIds)) {
            anyRemoteOk = true;
        }
    }
    auto result = FinalizeLyricsCandidates(std::move(pool), query.durationSec,
                                           s.preferRomanizedLyrics);
    if (s.convertLyrics) AddConvertedLyrics(result);
    return result;
}

// Whether lyrics read from the YouTube Music page are shown instead of the ones
// that were looked up: not over synced lines, nor over a romanized version.
bool BridgeLyricsWin(bool bridgeSynced,
                     bool bridgeNative,
                     bool foundSynced,
                     std::vector<LyricLine> const& found,
                     bool preferRomanized) {
    if (found.empty()) return true;
    if (foundSynced) return false;
    return bridgeSynced || !preferRomanized || !bridgeNative ||
           IsNativeScript(found);
}

void SelectLyricsCandidate(int newIdx) {
    std::lock_guard<std::mutex> lock(g_stateMutex);
    int n = (int)g_mediaState.lyricCandidates.size();
    if (n == 0) return;

    // Wrap around: -1 means "Off / No lyrics", 0..n-1 are candidates
    if (newIdx < -1) newIdx = n - 1;
    if (newIdx >= n) newIdx = -1;

    g_mediaState.activeLyricCandidateIdx = newIdx;
    if (newIdx >= 0) {
        auto const& c = g_mediaState.lyricCandidates[newIdx];
        g_mediaState.lyricsSynced = c.synced;
        g_mediaState.lyricsSource =
            c.artistName.empty() ? c.source : (c.artistName + L" • " + c.source);
        g_mediaState.lyrics = c.lines;
    } else {
        g_mediaState.lyricsSynced = false;
        g_mediaState.lyricsSource = L"Off";
        g_mediaState.lyrics.clear();
    }
    g_mediaState.lyricsPicked = true;
    g_mediaState.version = ++g_nextVersion;

    CachedLyrics updated;
    updated.found = (newIdx >= 0);
    updated.synced = g_mediaState.lyricsSynced;
    updated.source = g_mediaState.lyricsSource;
    updated.lines = g_mediaState.lyrics;
    updated.selectedIdx = newIdx;
    updated.candidates = g_mediaState.lyricCandidates;
    updated.picked = true;
    PutCachedLyrics(g_mediaState.trackKey, std::move(updated));
}

void ClearLyricsCache() {
    std::lock_guard<std::mutex> lock(g_lyricsCacheMutex);
    g_lyricsCache.clear();
    g_lyricsCacheOrder.clear();
}

std::atomic<uint64_t> g_lyricsRequestSeq{0};
// Changes with the lyrics settings: results looked up before are dropped.
std::atomic<uint64_t> g_lyricsSettingsEpoch{0};

struct LyricsRequest {
    std::wstring trackKey;
    std::wstring title;
    std::wstring artist;
    std::wstring filePath;
    double durationSec = 0.0;
};
std::mutex g_lastLyricsRequestMutex;
LyricsRequest g_lastLyricsRequest;

void TriggerLyricsFetchAsync(std::wstring const& trackKey,
                            std::wstring const& title,
                            std::wstring const& artist,
                            std::wstring const& filePath,
                            double durationSec) {
    {
        std::lock_guard<std::mutex> lock(g_lastLyricsRequestMutex);
        g_lastLyricsRequest = {trackKey, title, artist, filePath, durationSec};
    }
    const uint64_t epoch = g_lyricsSettingsEpoch.load();
    Settings s = GetSettingsSnapshot();
    if (!s.enableLyrics) return;

    if (auto cached = GetCachedLyrics(trackKey)) {
        std::lock_guard<std::mutex> lock(g_stateMutex);
        if (g_mediaState.trackKey == trackKey) {
            g_mediaState.lyricsLoading = false;
            g_mediaState.lyricsSynced = cached->synced;
            g_mediaState.lyricsSource = cached->source;
            g_mediaState.lyrics = cached->lines;
            g_mediaState.activeLyricCandidateIdx = cached->selectedIdx;
            g_mediaState.lyricCandidates = cached->candidates;
            g_mediaState.lyricsPicked = cached->picked;
            g_mediaState.version = ++g_nextVersion;
        }
        NotifyAllTaskbars();
        return;
    }

    uint64_t seq = g_lyricsRequestSeq.fetch_add(1) + 1;
    {
        std::lock_guard<std::mutex> lock(g_stateMutex);
        if (g_mediaState.trackKey == trackKey) {
            g_mediaState.lyricsLoading = true;
            g_mediaState.lyricsSynced = false;
            g_mediaState.lyricsSource.clear();
            g_mediaState.lyrics.clear();
            g_mediaState.activeLyricCandidateIdx = -1;
            g_mediaState.lyricCandidates.clear();
            g_mediaState.lyricsPicked = false;
            g_mediaState.version = ++g_nextVersion;
        }
    }
    NotifyAllTaskbars();

    bool started = RunBackgroundTask([seq, epoch, trackKey, title, artist,
                                      filePath, durationSec, s]() {
        CachedLyrics result;
        if (!filePath.empty()) {
            if (auto local = TryLoadSidecarLyrics(filePath)) {
                result = std::move(*local);
                if (s.convertLyrics) AddConvertedLyrics(result);
            }
        }
        bool anyRemoteOk = false;
        if (!result.found && !g_unloading.load()) {
            // The new title arrives before the new length, which would still be
            // the previous song's here. Also skips tracks passed over quickly.
            if (WaitForStop(800)) return;
            double lookupDuration = durationSec;
            auto currentDuration = [&]() {
                std::lock_guard<std::mutex> lock(g_stateMutex);
                if (g_mediaState.trackKey == trackKey) {
                    lookupDuration = g_mediaState.durationSec;
                }
                return lookupDuration;
            };
            // No service answered (offline, or just woken from sleep): try
            // again a little later while the same track is playing.
            const bool usesNetwork = s.lyricsOnlineLookup ||
                                     s.youtubeMusicLyrics ||
                                     s.enableNeteaseLyrics ||
                                     !s.musixmatchToken.empty();
            for (DWORD retryDelayMs : {15000, 60000, 0}) {
                {
                    std::lock_guard<std::mutex> lock(g_stateMutex);
                    if (g_mediaState.trackKey != trackKey) return;
                }
                if (g_lyricsSettingsEpoch.load() != epoch) return;
                result = LookupLyricsOnline(title, artist, currentDuration, s,
                                            anyRemoteOk);
                if (anyRemoteOk || result.found || !result.candidates.empty() ||
                    !usesNetwork || !retryDelayMs) {
                    break;
                }
                {
                    std::lock_guard<std::mutex> lock(g_stateMutex);
                    if (g_mediaState.trackKey == trackKey) {
                        g_mediaState.lyricsLoading = false;
                        g_mediaState.version = ++g_nextVersion;
                    }
                }
                NotifyAllTaskbars();
                if (WaitForStop(retryDelayMs)) return;
            }
            Wh_Log(L"Better Media Player: Lyrics('%s' - '%s', dur=%.0f) remoteOk=%d cands=%zu pick=%d lines=%zu src='%s'",
                   title.c_str(), artist.c_str(), lookupDuration,
                   anyRemoteOk ? 1 : 0, result.candidates.size(),
                   result.selectedIdx, result.lines.size(),
                   result.source.c_str());
        }
        if (g_unloading.load() || g_lyricsSettingsEpoch.load() != epoch) return;

        // Don't poison cache with an empty result when all HTTP calls failed.
        if (result.found || anyRemoteOk || !result.candidates.empty()) {
            PutCachedLyrics(trackKey, result);
        }
        if (g_lyricsRequestSeq.load() != seq) {
            // Still update if same trackKey
            std::lock_guard<std::mutex> lock(g_stateMutex);
            if (g_mediaState.trackKey != trackKey) return;
        }
        {
            std::lock_guard<std::mutex> lock(g_stateMutex);
            if (g_mediaState.trackKey != trackKey) return;
            g_mediaState.lyricsLoading = false;
            // The browser bridge may have supplied lyrics in the meantime.
            if (g_mediaState.lyricsSource != L"YouTube Music" ||
                !BridgeLyricsWin(g_mediaState.lyricsSynced,
                                 g_mediaState.bridgeLyricsConverted ||
                                     IsNativeScript(g_mediaState.lyrics),
                                 result.synced, result.lines,
                                 s.preferRomanizedLyrics)) {
                g_mediaState.lyricsSynced = result.synced;
                g_mediaState.lyricsSource = result.source;
                g_mediaState.lyrics = std::move(result.lines);
                g_mediaState.activeLyricCandidateIdx = result.selectedIdx;
            }
            g_mediaState.lyricCandidates = std::move(result.candidates);
            g_mediaState.version = ++g_nextVersion;
        }
        NotifyAllTaskbars();
    });

    if (!started) {
        // No lookup is running, so don't leave the UI in the loading state.
        std::lock_guard<std::mutex> lock(g_stateMutex);
        if (g_mediaState.trackKey == trackKey) {
            g_mediaState.lyricsLoading = false;
            g_mediaState.version = ++g_nextVersion;
        }
    }
}

// Looks the current track up again, e.g. after the lyrics settings changed.
void RefetchLyricsForCurrentTrack() {
    g_lyricsSettingsEpoch.fetch_add(1);
    ClearLyricsCache();
    LyricsRequest last;
    {
        std::lock_guard<std::mutex> lock(g_lastLyricsRequestMutex);
        last = g_lastLyricsRequest;
    }
    {
        std::lock_guard<std::mutex> lock(g_stateMutex);
        if (last.trackKey.empty() || g_mediaState.trackKey != last.trackKey) {
            return;
        }
        if (g_mediaState.durationSec > 0.0) {
            last.durationSec = g_mediaState.durationSec;
        }
    }
    TriggerLyricsFetchAsync(last.trackKey, last.title, last.artist,
                            last.filePath, last.durationSec);
}

// ============================================================================
// Online Album Art Fallback (iTunes Search + Deezer)
// ============================================================================

std::mutex g_artCacheMutex;
std::unordered_map<std::wstring, std::vector<uint8_t>> g_artCache;
std::deque<std::wstring> g_artCacheOrder;
std::atomic<uint64_t> g_artworkRequestSeq{0};

std::vector<uint8_t> FetchAlbumArtFromInternet(std::wstring const& titleRaw,
                                               std::wstring const& artistRaw) {
    std::wstring cleanTitle = CleanTitleForLookup(titleRaw);
    std::wstring cleanArtist = CleanArtistForLookup(artistRaw);
    std::wstring splitArtist, splitTitle;
    if (size_t dash = cleanTitle.find(L" - "); dash != std::wstring::npos) {
        splitArtist = TrimWide(cleanTitle.substr(0, dash));
        splitTitle = TrimWide(cleanTitle.substr(dash + 3));
    }
    std::wstring effectiveArtist =
        !cleanArtist.empty() ? cleanArtist : splitArtist;
    std::wstring effectiveTitle =
        (!splitTitle.empty() && cleanArtist.empty()) ? splitTitle : cleanTitle;
    if (effectiveTitle.empty()) return {};

    std::wstring q = NormalizeSearchQuery(
        effectiveArtist.empty() ? effectiveTitle
                                : (effectiveArtist + L" " + effectiveTitle));
    if (q.empty()) return {};

    // 1. iTunes Search API (reliable, crisp 500x500 JPG)
    {
        std::string path = "/search?term=" + UrlEncode(WideToUtf8(q)) +
                           "&media=music&entity=song&limit=6";
        auto http = HttpGet(L"itunes.apple.com", INTERNET_DEFAULT_HTTPS_PORT,
                            Utf8ToWide(path), true, 4000);
        if (http.statusCode == 200) {
            auto j = JsonParser(http.body).Parse();
            if (auto const* res = j ? j->Get("results") : nullptr;
                res && res->type == JsonValue::Array) {
                std::string bestUrl;
                int bestScore = -1;
                for (auto const& r : res->arrVal) {
                    std::string art = r.GetString("artworkUrl100");
                    if (art.empty()) continue;
                    std::wstring tr = Utf8ToWide(r.GetString("trackName"));
                    std::wstring ar = Utf8ToWide(r.GetString("artistName"));
                    int score = 0;
                    if (TitleMatchesQuery(effectiveTitle, tr) ||
                        TitleMatchesQuery(cleanTitle, tr)) {
                        score += 2;
                    }
                    if (!effectiveArtist.empty() &&
                        ArtistMatchesQuery(effectiveArtist, ar)) {
                        score += 3;
                    }
                    if (score > bestScore) {
                        bestScore = score;
                        bestUrl = art;
                    }
                }
                if (!bestUrl.empty() && bestScore >= 2) {
                    size_t pos = bestUrl.find("100x100");
                    if (pos != std::string::npos) {
                        bestUrl.replace(pos, 7, "500x500");
                    }
                    auto bytes = HttpGetUrlBytes(Utf8ToWide(bestUrl), 4500);
                    if (!bytes.empty()) return bytes;
                }
            }
        }
    }

    // 2. Deezer Search API fallback
    {
        std::string path = "/search?q=" + UrlEncode(WideToUtf8(q)) + "&limit=5";
        auto http = HttpGet(L"api.deezer.com", INTERNET_DEFAULT_HTTPS_PORT,
                            Utf8ToWide(path), true, 4000);
        if (http.statusCode == 200) {
            auto j = JsonParser(http.body).Parse();
            if (auto const* arr = j ? j->Get("data") : nullptr;
                arr && arr->type == JsonValue::Array) {
                for (auto const& item : arr->arrVal) {
                    std::wstring tr = Utf8ToWide(item.GetString("title"));
                    std::wstring ar;
                    if (auto const* aObj = item.Get("artist")) {
                        ar = Utf8ToWide(aObj->GetString("name"));
                    }
                    if (!TitleMatchesQuery(effectiveTitle, tr) &&
                        !TitleMatchesQuery(cleanTitle, tr)) {
                        continue;
                    }
                    if (!effectiveArtist.empty() && !ar.empty() &&
                        !ArtistMatchesQuery(effectiveArtist, ar)) {
                        continue;
                    }
                    if (auto const* alb = item.Get("album")) {
                        std::string cover = alb->GetString("cover_big");
                        if (cover.empty()) cover = alb->GetString("cover_medium");
                        if (!cover.empty()) {
                            auto bytes = HttpGetUrlBytes(Utf8ToWide(cover), 4500);
                            if (!bytes.empty()) return bytes;
                        }
                    }
                }
            }
        }
    }
    return {};
}

void TriggerArtworkFetchAsync(std::wstring const& trackKey,
                              std::wstring const& title,
                              std::wstring const& artist,
                              int settleDelayMs) {
    Settings s = GetSettingsSnapshot();
    if (!s.showAlbumArt || !s.fetchArtworkOnline || title.empty()) return;

    std::wstring normKey = FoldAccentsLower(CleanTitleForLookup(title)) + L"|" +
                           FoldAccentsLower(CleanArtistForLookup(artist));
    {
        std::lock_guard<std::mutex> lock(g_artCacheMutex);
        if (auto it = g_artCache.find(normKey); it != g_artCache.end()) {
            if (!it->second.empty()) {
                bool applied = false;
                {
                    std::lock_guard<std::mutex> sLock(g_stateMutex);
                    if (g_mediaState.trackKey == trackKey &&
                        (g_mediaState.thumbnailBytes.empty() ||
                         g_mediaState.thumbIsStale)) {
                        g_mediaState.thumbnailBytes = it->second;
                        g_mediaState.thumbIsStale = false;
                        g_mediaState.thumbnailVersion = ++g_nextThumbVersion;
                        g_mediaState.version = ++g_nextVersion;
                        applied = true;
                    }
                }
                if (applied) NotifyAllTaskbars();
            }
            return;
        }
    }

    uint64_t seq = g_artworkRequestSeq.fetch_add(1) + 1;
    RunBackgroundTask([seq, trackKey, normKey, title, artist, settleDelayMs]() {
        if (settleDelayMs > 0 && WaitForStop((DWORD)settleDelayMs)) return;
        if (g_unloading.load() || g_artworkRequestSeq.load() != seq) return;

        {
            std::lock_guard<std::mutex> sLock(g_stateMutex);
            if (g_mediaState.trackKey != trackKey ||
                (!g_mediaState.thumbnailBytes.empty() &&
                 !g_mediaState.thumbIsStale)) {
                return;
            }
        }

        auto bytes = FetchAlbumArtFromInternet(title, artist);
        if (g_unloading.load() || bytes.empty()) return;

        {
            std::lock_guard<std::mutex> lock(g_artCacheMutex);
            if (g_artCache.find(normKey) == g_artCache.end()) {
                g_artCache[normKey] = bytes;
                g_artCacheOrder.push_back(normKey);
                if (g_artCacheOrder.size() > 48) {
                    g_artCache.erase(g_artCacheOrder.front());
                    g_artCacheOrder.pop_front();
                }
            }
        }

        bool applied = false;
        {
            std::lock_guard<std::mutex> sLock(g_stateMutex);
            if (g_mediaState.trackKey == trackKey &&
                (g_mediaState.thumbnailBytes.empty() ||
                 g_mediaState.thumbIsStale)) {
                g_mediaState.thumbnailBytes = std::move(bytes);
                g_mediaState.thumbIsStale = false;
                g_mediaState.thumbnailVersion = ++g_nextThumbVersion;
                g_mediaState.version = ++g_nextVersion;
                applied = true;
            }
        }
        if (applied) {
            Wh_Log(L"Better Media Player: Online artwork applied for '%s'",
                   title.c_str());
            NotifyAllTaskbars();
        }
    });
}

// ============================================================================
// Optional Browser Bridge (127.0.0.1 HTTP Server for YouTube Music Queue/Lyrics)
// ============================================================================

struct BridgePayload {
    bool active = false;
    ULONGLONG lastReceivedTick = 0;
    std::wstring title;
    std::wstring artist;
    double positionSec = 0.0;
    double durationSec = 0.0;
    bool isPlaying = false;
    std::vector<QueueItem> queue;
    bool lyricsSynced = false;
    std::vector<LyricLine> lyrics;
    std::wstring artworkUrl;
};

std::mutex g_bridgeMutex;
BridgePayload g_bridgeData;
std::deque<std::string> g_bridgePendingCommands;

// Bridge server thread state, guarded by g_backendMutex.
using BridgeStopFlag = std::shared_ptr<std::atomic<bool>>;
HANDLE g_bridgeThread = nullptr;
BridgeStopFlag g_bridgeStopFlag;
int g_bridgeRunningPort = 0;

// Whether the page plays the track that is shown, and not another player.
bool IsSameTrackTitle(std::wstring const& shown, std::wstring const& page) {
    if (shown.empty() || page.empty()) return false;
    return IContainsWide(shown, page) || IContainsWide(page, shown) ||
           TitleMatchScore(shown, page) > 0;
}

void EnqueueBrowserBridgeCommand(std::string jsonCmd) {
    std::lock_guard<std::mutex> lock(g_bridgeMutex);
    g_bridgePendingCommands.push_back(std::move(jsonCmd));
    if (g_bridgePendingCommands.size() > 8) g_bridgePendingCommands.pop_front();
}

void HandleBridgeHttpClient(SOCKET client, BridgeStopFlag const& stop) {
    DWORD tv = 1500;
    setsockopt(client, SOL_SOCKET, SO_RCVTIMEO, (const char*)&tv, sizeof(tv));
    setsockopt(client, SOL_SOCKET, SO_SNDTIMEO, (const char*)&tv, sizeof(tv));

    std::string req;
    char buf[4096];
    int headerEnd = -1;
    size_t contentLength = 0;
    // A slow or stalled client gets a few seconds in total, not per read, and
    // the wait is sliced so a stop request is noticed quickly: the server is
    // single-threaded and must stay stoppable.
    const ULONGLONG deadline = GetTickCount64() + 3000;
    while (req.size() < 512 * 1024) {
        if (stop->load(std::memory_order_acquire) ||
            GetTickCount64() > deadline) {
            closesocket(client);
            return;
        }
        fd_set readSet;
        FD_ZERO(&readSet);
        FD_SET(client, &readSet);
        timeval slice{0, 200 * 1000};
        int ready = select(0, &readSet, nullptr, nullptr, &slice);
        if (ready == 0) continue;  // Nothing yet: re-check stop / deadline.
        if (ready == SOCKET_ERROR) break;
        int n = recv(client, buf, sizeof(buf), 0);
        if (n <= 0) break;
        req.append(buf, n);
        if (headerEnd < 0) {
            size_t idx = req.find("\r\n\r\n");
            if (idx != std::string::npos) {
                headerEnd = (int)idx + 4;
                std::string hdrs = req.substr(0, idx);
                std::string low = hdrs;
                for (auto& c : low) c = (char)tolower((unsigned char)c);
                size_t cl = low.find("content-length:");
                if (cl != std::string::npos) {
                    contentLength = (size_t)std::strtoul(
                        low.c_str() + cl + 15, nullptr, 10);
                }
            }
        }
        if (headerEnd >= 0 && req.size() >= (size_t)headerEnd + contentLength) {
            break;
        }
    }

    std::string respBody = "{}";
    if (req.rfind("OPTIONS ", 0) == 0) {
        std::string resp =
            "HTTP/1.1 204 No Content\r\n"
            "Access-Control-Allow-Origin: *\r\n"
            "Access-Control-Allow-Methods: POST, GET, OPTIONS\r\n"
            "Access-Control-Allow-Headers: Content-Type\r\n"
            "Connection: close\r\n\r\n";
        send(client, resp.data(), (int)resp.size(), 0);
        closesocket(client);
        return;
    }

    if (headerEnd >= 0 && req.rfind("POST /ytm", 0) == 0) {
        std::string body = req.substr(headerEnd);
        auto parsed = JsonParser(body).Parse();
        if (parsed && parsed->type == JsonValue::Object) {
            BridgePayload next;
            next.active = true;
            next.lastReceivedTick = GetTickCount64();
            next.title = Utf8ToWide(parsed->GetString("title"));
            next.artist = Utf8ToWide(parsed->GetString("artist"));
            next.positionSec = parsed->GetDouble("position", 0.0);
            next.durationSec = parsed->GetDouble("duration", 0.0);
            next.isPlaying = parsed->GetBool("playing", false);
            next.artworkUrl = Utf8ToWide(parsed->GetString("artworkUrl"));

            if (auto* q = parsed->Get("queue"); q && q->type == JsonValue::Array) {
                for (size_t i = 0; i < q->arrVal.size(); i++) {
                    auto const& qi = q->arrVal[i];
                    QueueItem item;
                    item.title = Utf8ToWide(qi.GetString("title"));
                    item.artist = Utf8ToWide(qi.GetString("artist"));
                    item.durationText = Utf8ToWide(qi.GetString("duration"));
                    item.index = (int)qi.GetDouble("index", (double)i);
                    item.isCurrent = qi.GetBool("current", false);
                    if (!item.title.empty()) next.queue.push_back(std::move(item));
                }
            }

            if (auto* lyr = parsed->Get("lyrics");
                lyr && lyr->type == JsonValue::Array && !lyr->arrVal.empty()) {
                for (auto const& li : lyr->arrVal) {
                    LyricLine line;
                    line.timeSec = li.GetDouble("time", -1.0);
                    line.text = Utf8ToWide(li.GetString("text"));
                    if (line.timeSec >= 0.0) next.lyricsSynced = true;
                    if (!line.text.empty()) next.lyrics.push_back(std::move(line));
                }
            }

            {
                std::lock_guard<std::mutex> lock(g_bridgeMutex);
                g_bridgeData = next;
            }
            // Merge queue & optional YTM lyrics into active state if matching.
            // The page reports every 2 seconds: only a change is an update.
            const Settings s = GetSettingsSnapshot();
            const bool nativeLyrics = IsNativeScript(next.lyrics);
            const bool convert = s.convertLyrics && HasIndicScript(next.lyrics);
            if (convert) ConvertToEnglishLetters(next.lyrics);
            bool updated = false;
            {
                std::lock_guard<std::mutex> lock(g_stateMutex);
                if (!next.queue.empty() &&
                    IsSameTrackTitle(g_mediaState.title, next.title) &&
                    (g_mediaState.queueSource != L"YouTube Music" ||
                     g_mediaState.queue != next.queue)) {
                    g_mediaState.queueSource = L"YouTube Music";
                    g_mediaState.queue = std::move(next.queue);
                    updated = true;
                }
                if (s.enableLyrics && !next.lyrics.empty() &&
                    !g_mediaState.lyricsPicked && !next.title.empty() &&
                    !g_mediaState.title.empty() &&
                    TitleMatchScore(g_mediaState.title, next.title) >= 2) {
                    const bool shown =
                        g_mediaState.lyricsSource == L"YouTube Music";
                    if (shown ? g_mediaState.lyrics != next.lyrics
                              : BridgeLyricsWin(next.lyricsSynced, nativeLyrics,
                                                g_mediaState.lyricsSynced,
                                                g_mediaState.lyrics,
                                                s.preferRomanizedLyrics)) {
                        g_mediaState.lyricsLoading = false;
                        g_mediaState.lyricsSynced = next.lyricsSynced;
                        g_mediaState.lyricsSource = L"YouTube Music";
                        g_mediaState.lyrics = std::move(next.lyrics);
                        g_mediaState.bridgeLyricsConverted =
                            convert && nativeLyrics;
                        g_mediaState.activeLyricCandidateIdx = -1;
                        updated = true;
                    }
                }
                if (updated) g_mediaState.version = ++g_nextVersion;
            }
            if (updated) NotifyAllTaskbars();

            if (!next.artworkUrl.empty() && !g_unloading.load()) {
                bool shouldFetchArt = false;
                std::wstring targetTrackKey;
                {
                    std::lock_guard<std::mutex> lock(g_stateMutex);
                    if (IsSameTrackTitle(g_mediaState.title, next.title) &&
                        (g_mediaState.thumbnailBytes.empty() ||
                         g_mediaState.thumbIsStale)) {
                        shouldFetchArt = true;
                        targetTrackKey = g_mediaState.trackKey;
                    }
                }
                if (shouldFetchArt) {
                    static std::mutex s_artUrlMu;
                    static std::wstring s_lastArtUrl;
                    bool alreadyTried = false;
                    {
                        std::lock_guard<std::mutex> lock(s_artUrlMu);
                        if (s_lastArtUrl == next.artworkUrl) {
                            alreadyTried = true;
                        } else {
                            s_lastArtUrl = next.artworkUrl;
                        }
                    }
                    if (!alreadyTried) {
                        std::wstring artUrl = next.artworkUrl;
                        RunBackgroundTask([artUrl, targetTrackKey]() {
                            auto bytes = HttpGetUrlBytes(artUrl, 4500);
                            if (bytes.empty() || g_unloading.load()) return;
                            bool changed = false;
                            {
                                std::lock_guard<std::mutex> lock(g_stateMutex);
                                if (g_mediaState.trackKey == targetTrackKey &&
                                    (g_mediaState.thumbnailBytes.empty() ||
                                     g_mediaState.thumbIsStale)) {
                                    g_mediaState.thumbnailBytes =
                                        std::move(bytes);
                                    g_mediaState.thumbIsStale = false;
                                    g_mediaState.thumbnailVersion =
                                        ++g_nextThumbVersion;
                                    g_mediaState.version = ++g_nextVersion;
                                    changed = true;
                                }
                            }
                            if (changed) NotifyAllTaskbars();
                        });
                    }
                }
            }
        }
    }

    {
        std::lock_guard<std::mutex> lock(g_bridgeMutex);
        if (!g_bridgePendingCommands.empty()) {
            respBody = std::move(g_bridgePendingCommands.front());
            g_bridgePendingCommands.pop_front();
        }
    }

    std::string resp =
        "HTTP/1.1 200 OK\r\n"
        "Content-Type: application/json\r\n"
        "Access-Control-Allow-Origin: *\r\n"
        "Content-Length: " +
        std::to_string(respBody.size()) +
        "\r\nConnection: close\r\n\r\n" + respBody;
    send(client, resp.data(), (int)resp.size(), 0);
    closesocket(client);
}

SOCKET OpenBridgeListenSocket(int port) {
    SOCKET srv = socket(AF_INET, SOCK_STREAM, IPPROTO_TCP);
    if (srv == INVALID_SOCKET) return INVALID_SOCKET;

    // Exclusive: with SO_REUSEADDR Windows lets several sockets bind the same
    // port and hands each connection to an arbitrary one of them.
    BOOL exclusive = TRUE;
    setsockopt(srv, SOL_SOCKET, SO_EXCLUSIVEADDRUSE, (const char*)&exclusive,
               sizeof(exclusive));

    sockaddr_in addr{};
    addr.sin_family = AF_INET;
    addr.sin_addr.s_addr = htonl(INADDR_LOOPBACK);
    addr.sin_port = htons((u_short)port);

    // Non-blocking, so accept() can never park the thread (a client that
    // resets between select() and accept() would otherwise block it).
    u_long nonBlocking = 1;
    if (bind(srv, (sockaddr*)&addr, sizeof(addr)) != 0 ||
        listen(srv, 4) != 0 ||
        ioctlsocket(srv, FIONBIO, &nonBlocking) != 0) {
        closesocket(srv);
        return INVALID_SOCKET;
    }
    return srv;
}

void BrowserBridgeThreadMain(int port, BridgeStopFlag stop) {
    WSADATA wsa{};
    if (WSAStartup(MAKEWORD(2, 2), &wsa) != 0) return;

    auto stopped = [&stop]() {
        return stop->load(std::memory_order_acquire);
    };
    auto pause = [&stopped](int ms) {
        for (int waited = 0; waited < ms && !stopped(); waited += 100) {
            Sleep(100);
        }
    };

    SOCKET srv = INVALID_SOCKET;
    while (!stopped()) {
        if (srv == INVALID_SOCKET) {
            srv = OpenBridgeListenSocket(port);
            if (srv == INVALID_SOCKET) {
                // Port busy (e.g. the previous instance of the mod is still
                // closing it): keep retrying instead of giving up for good.
                pause(2000);
                continue;
            }
        }

        fd_set readSet;
        FD_ZERO(&readSet);
        FD_SET(srv, &readSet);
        timeval timeout{0, 200 * 1000};
        int ready = select(0, &readSet, nullptr, nullptr, &timeout);
        if (ready == SOCKET_ERROR) {
            closesocket(srv);
            srv = INVALID_SOCKET;
            pause(500);
            continue;
        }
        if (ready == 0) continue;

        SOCKET client = accept(srv, nullptr, nullptr);
        if (client == INVALID_SOCKET) continue;
        // Accepted sockets inherit the non-blocking mode; the handler relies
        // on blocking reads with timeouts.
        u_long blocking = 0;
        ioctlsocket(client, FIONBIO, &blocking);
        HandleBridgeHttpClient(client, stop);
    }

    if (srv != INVALID_SOCKET) closesocket(srv);
    WSACleanup();
}

// Callers hold g_backendMutex.
void StopBrowserBridgeLocked() {
    if (g_bridgeStopFlag) {
        g_bridgeStopFlag->store(true, std::memory_order_release);
        g_bridgeStopFlag.reset();
    }
    JoinModThread(g_bridgeThread, 6000);
    g_bridgeRunningPort = 0;
}

// Callers hold g_backendMutex.
void StartBrowserBridgeLocked(int port) {
    if (g_bridgeThread || port <= 0 || port > 65535) return;
    auto stop = std::make_shared<std::atomic<bool>>(false);
    g_bridgeThread = StartModThread(
        [port, stop]() { BrowserBridgeThreadMain(port, stop); }, false);
    if (g_bridgeThread) {
        g_bridgeStopFlag = stop;
        g_bridgeRunningPort = port;
    }
}

// ============================================================================
// Media Engine: SMTC + VLC + MPC-HC / K-Lite
// ============================================================================

[[clang::no_destroy]] Control::GlobalSystemMediaTransportControlsSessionManager
    g_smtcMgr{nullptr};
[[clang::no_destroy]] Control::GlobalSystemMediaTransportControlsSession
    g_smtcSession{nullptr};
winrt::event_token g_smtcSessionsChangedToken{};
winrt::event_token g_smtcCurrentChangedToken{};
winrt::event_token g_smtcMediaPropsToken{};
winrt::event_token g_smtcPlaybackToken{};
winrt::event_token g_smtcTimelineToken{};
std::mutex g_smtcMutex;

// Native VLC / MPC-HC fallback polling state
struct NativePlayerInfo {
    MediaSourceKind kind = MediaSourceKind::None;
    HWND hwnd = nullptr;
    std::wstring appName;
    std::wstring title;
    std::wstring artist;
    std::wstring filePath;
    bool isPlaying = false;
    bool hasTime = false;
    double posSec = 0.0;
    double durSec = 0.0;
    bool hasHttpApi = false;
    int httpPort = 0;
    std::vector<QueueItem> queue;
};

std::wstring GetProcessBaseNameLower(DWORD pid) {
    if (!pid) return {};

    // This is asked for every top-level window on every coordinator pass.
    // Opening each process every time was the mod's main CPU cost, so results
    // (including "cannot be opened") are remembered for a few seconds.
    struct Entry {
        std::wstring name;
        ULONGLONG tick = 0;
    };
    static std::mutex s_mutex;
    static std::unordered_map<DWORD, Entry> s_cache;
    constexpr ULONGLONG kTtlMs = 4000;

    const ULONGLONG now = GetTickCount64();
    {
        std::lock_guard<std::mutex> lock(s_mutex);
        auto it = s_cache.find(pid);
        if (it != s_cache.end() && now - it->second.tick < kTtlMs) {
            return it->second.name;
        }
    }

    std::wstring res;
    if (HANDLE hProc =
            OpenProcess(PROCESS_QUERY_LIMITED_INFORMATION, FALSE, pid)) {
        WCHAR path[MAX_PATH]{};
        DWORD sz = ARRAYSIZE(path);
        if (QueryFullProcessImageNameW(hProc, 0, path, &sz)) {
            res = ToLowerWide(PathFindFileNameW(path));
        }
        CloseHandle(hProc);
    }

    {
        std::lock_guard<std::mutex> lock(s_mutex);
        if (s_cache.size() >= 1024) {
            std::erase_if(s_cache, [now](auto const& kv) {
                return now - kv.second.tick >= kTtlMs;
            });
            if (s_cache.size() >= 1024) s_cache.clear();
        }
        s_cache[pid] = Entry{res, now};
    }
    return res;
}

void CleanMediaFilename(std::wstring const& raw,
                        std::wstring& outTitle,
                        std::wstring& outArtist) {
    std::wstring name = TrimWide(raw);
    // Strip extension if present
    static constexpr const wchar_t* exts[] = {
        L".mp3", L".flac", L".m4a", L".aac", L".ogg", L".opus", L".wav",
        L".wma", L".mp4",  L".mkv", L".avi", L".webm", L".mov",  L".ts",
        L".m4v", L".mpg",  L".mpeg"};
    std::wstring low = ToLowerWide(name);
    for (auto* ext : exts) {
        size_t len = wcslen(ext);
        if (low.size() > len && low.compare(low.size() - len, len, ext) == 0) {
            name.resize(name.size() - len);
            break;
        }
    }
    name = TrimWide(name);
    size_t dash = name.find(L" - ");
    if (dash != std::wstring::npos && dash > 0) {
        outArtist = TrimWide(name.substr(0, dash));
        outTitle = TrimWide(name.substr(dash + 3));
    } else {
        outTitle = name;
        outArtist.clear();
    }
}

int ReadMpcHttpPortFromRegistry() {
    DWORD enabled = 0, sz = sizeof(enabled);
    if (RegGetValueW(HKEY_CURRENT_USER,
                     L"Software\\MPC-HC\\MPC-HC\\Settings",
                     L"EnableWebServer", RRF_RT_REG_DWORD, nullptr, &enabled,
                     &sz) == ERROR_SUCCESS &&
        enabled == 0) {
        return 0;
    }
    DWORD port = 13579;
    sz = sizeof(port);
    if (RegGetValueW(HKEY_CURRENT_USER,
                     L"Software\\MPC-HC\\MPC-HC\\Settings",
                     L"WebServerPort", RRF_RT_REG_DWORD, nullptr, &port,
                     &sz) == ERROR_SUCCESS &&
        port > 0 && port <= 65535) {
        return (int)port;
    }
    return 13579;
}

std::wstring ExtractHtmlTagOrVar(std::string_view html, std::string_view id) {
    // Matches <p id="file">value</p>
    std::string needle = "id=\"" + std::string(id) + "\">";
    size_t p = html.find(needle);
    if (p == std::string_view::npos) return {};
    p += needle.size();
    size_t end = html.find('<', p);
    if (end == std::string_view::npos) return {};
    return TrimWide(Utf8ToWide(html.substr(p, end - p)));
}

double ParseTimeTextToSec(std::wstring_view sv) {
    int a = 0, b = 0, c = 0;
    int parts = swscanf_s(std::wstring(sv).c_str(), L"%d:%d:%d", &a, &b, &c);
    if (parts == 3) return a * 3600.0 + b * 60.0 + c;
    if (parts == 2) return a * 60.0 + b;
    return -1.0;
}

std::vector<QueueItem> ScanSiblingMediaQueue(std::wstring const& currentPath) {
    std::vector<QueueItem> items;
    if (currentPath.empty()) return items;
    try {
        std::filesystem::path cur(currentPath);
        auto dir = cur.parent_path();
        if (!std::filesystem::exists(dir)) return items;

        static const std::set<std::wstring> mediaExts = {
            L".mp3", L".flac", L".m4a", L".aac", L".ogg", L".opus", L".wav",
            L".mp4", L".mkv",  L".avi", L".webm", L".mov", L".m4v"};

        std::vector<std::filesystem::path> files;
        for (auto const& entry : std::filesystem::directory_iterator(dir)) {
            if (!entry.is_regular_file()) continue;
            auto ext = ToLowerWide(entry.path().extension().wstring());
            if (mediaExts.count(ext)) {
                files.push_back(entry.path());
                if (files.size() >= 60) break;
            }
        }
        std::sort(files.begin(), files.end());
        for (size_t i = 0; i < files.size(); i++) {
            QueueItem q;
            std::wstring title, artist;
            CleanMediaFilename(files[i].filename().wstring(), title, artist);
            q.title = title;
            q.artist = artist;
            q.actionId = files[i].wstring();
            q.index = (int)i;
            q.isCurrent = (_wcsicmp(files[i].c_str(), currentPath.c_str()) == 0);
            items.push_back(std::move(q));
        }
    } catch (...) {
    }
    return items;
}

std::optional<NativePlayerInfo> DetectMpcHc(Settings const& s) {
    if (!s.enableMpcHc) return std::nullopt;

    struct MpcFindCtx {
        HWND hwnd = nullptr;
        std::wstring proc;
        std::wstring winTitle;
    } findCtx;

    EnumWindows(
        [](HWND hWnd, LPARAM lParam) -> BOOL {
            auto* c = reinterpret_cast<MpcFindCtx*>(lParam);
            WCHAR cls[64]{};
            GetClassNameW(hWnd, cls, ARRAYSIZE(cls));
            DWORD pid = 0;
            GetWindowThreadProcessId(hWnd, &pid);
            std::wstring proc = GetProcessBaseNameLower(pid);

            bool isMpcClass = (_wcsicmp(cls, L"MediaPlayerClassicW") == 0);
            bool isMpcProc = (proc == L"mpc-hc64.exe" || proc == L"mpc-hc.exe" ||
                              proc == L"mpc-be64.exe" || proc == L"mpc-be.exe");
            if (!isMpcClass && !isMpcProc) return TRUE;

            // Skip tiny/hidden helper windows without a title bar
            if (!IsWindowVisible(hWnd) && !IsIconic(hWnd)) return TRUE;

            WCHAR titleBuf[512]{};
            if (GetWindowTextW(hWnd, titleBuf, ARRAYSIZE(titleBuf)) <= 0) {
                return TRUE;
            }
            std::wstring wt = TrimWide(titleBuf);
            if (wt.empty()) return TRUE;

            c->hwnd = hWnd;
            c->proc = proc.empty() ? L"mpc-hc64.exe" : proc;
            c->winTitle = std::move(wt);
            return FALSE;
        },
        reinterpret_cast<LPARAM>(&findCtx));

    if (!findCtx.hwnd) return std::nullopt;

    // Strip MPC suffixes (notice hyphen in "Media Player Classic - Home Cinema")
    static constexpr const wchar_t* suffixes[] = {
        L" - Media Player Classic - Home Cinema",
        L" - Media Player Classic Home Cinema",
        L" - MPC-HC",
        L" - MPC-BE",
        L"Media Player Classic - Home Cinema",
        L"Media Player Classic Home Cinema",
        L"MPC-HC",
        L"MPC-BE",
    };
    std::wstring rawMedia = findCtx.winTitle;
    for (auto* sfx : suffixes) {
        size_t len = wcslen(sfx);
        if (rawMedia.size() >= len &&
            _wcsicmp(rawMedia.c_str() + rawMedia.size() - len, sfx) == 0) {
            rawMedia.resize(rawMedia.size() - len);
            rawMedia = TrimWide(rawMedia);
            break;
        }
    }
    // Check idle titles like "MPC-HC 2.3.6" or "MPC-BE x64 1.7"
    if (rawMedia.empty() || _wcsnicmp(rawMedia.c_str(), L"MPC-HC", 6) == 0 ||
        _wcsnicmp(rawMedia.c_str(), L"MPC-BE", 6) == 0) {
        // Only treat as idle if WebUI isn't reporting an active file
        int portCheck = s.mpcHttpPort > 0 ? s.mpcHttpPort : ReadMpcHttpPortFromRegistry();
        if (portCheck <= 0) return std::nullopt;
    }

    NativePlayerInfo info;
    info.kind = MediaSourceKind::MpcHc;
    info.hwnd = findCtx.hwnd;
    info.appName = findCtx.proc;
    CleanMediaFilename(rawMedia, info.title, info.artist);
    info.isPlaying = true;  // refined below via WebUI or child status text

    // 1. Optional Web Interface
    int port = s.mpcHttpPort > 0 ? s.mpcHttpPort : ReadMpcHttpPortFromRegistry();
    if (port > 0) {
        auto http = HttpGet(L"127.0.0.1", (INTERNET_PORT)port,
                            L"/variables.html", false, 180);
        if (http.statusCode == 200) {
            info.hasHttpApi = true;
            info.httpPort = port;
            auto file = ExtractHtmlTagOrVar(http.body, "file");
            auto filepath = ExtractHtmlTagOrVar(http.body, "filepath");
            auto stateStr = ExtractHtmlTagOrVar(http.body, "state");
            auto posMs = ExtractHtmlTagOrVar(http.body, "position");
            auto durMs = ExtractHtmlTagOrVar(http.body, "duration");
            if (!file.empty()) CleanMediaFilename(file, info.title, info.artist);
            info.filePath = filepath;
            if (!stateStr.empty()) {
                int st = _wtoi(stateStr.c_str());
                info.isPlaying = (st == 2);
                if (st == 0 || info.title.empty()) return std::nullopt;
            }
            if (!posMs.empty() && !durMs.empty()) {
                info.posSec = _wtof(posMs.c_str()) / 1000.0;
                info.durSec = _wtof(durMs.c_str()) / 1000.0;
                info.hasTime = info.durSec > 0.0;
            }
            info.queue = ScanSiblingMediaQueue(filepath);
            return info;
        }
    }

    if (info.title.empty()) return std::nullopt;

    // 2. Fallback: read child status controls (Playing / Paused and HH:MM:SS / HH:MM:SS)
    struct StatusCtx {
        bool foundState = false;
        bool isPlaying = true;
        bool stopped = false;
        bool foundTime = false;
        double posSec = 0.0;
        double durSec = 0.0;
    } stCtx;

    EnumChildWindows(
        findCtx.hwnd,
        [](HWND child, LPARAM lParam) -> BOOL {
            auto* c = reinterpret_cast<StatusCtx*>(lParam);
            WCHAR text[256]{};
            DWORD_PTR resLen = 0;
            if (!SendMessageTimeoutW(child, WM_GETTEXT, ARRAYSIZE(text),
                                     (LPARAM)text, SMTO_ABORTIFHUNG, 30,
                                     &resLen)) {
                return TRUE;
            }
            std::wstring sv = TrimWide(text);
            if (sv.empty()) return TRUE;

            if (sv.starts_with(L"Playing")) {
                c->foundState = true;
                c->isPlaying = true;
            } else if (sv.starts_with(L"Paused")) {
                c->foundState = true;
                c->isPlaying = false;
            } else if (sv.starts_with(L"Stopped")) {
                c->stopped = true;
            } else if (sv.find(L'/') != std::wstring::npos &&
                       sv.find(L':') != std::wstring::npos) {
                size_t slash = sv.find(L'/');
                double p = ParseTimeTextToSec(TrimWide(sv.substr(0, slash)));
                double d = ParseTimeTextToSec(TrimWide(sv.substr(slash + 1)));
                if (p >= 0.0 && d > 0.0) {
                    c->foundTime = true;
                    c->posSec = p;
                    c->durSec = d;
                }
            }
            return TRUE;
        },
        reinterpret_cast<LPARAM>(&stCtx));

    if (stCtx.stopped) return std::nullopt;
    if (stCtx.foundState) info.isPlaying = stCtx.isPlaying;
    if (stCtx.foundTime) {
        info.hasTime = true;
        info.posSec = stCtx.posSec;
        info.durSec = stCtx.durSec;
    }
    return info;
}

std::wstring GetEffectiveVlcHttpPassword(Settings const& s) {
    if (!s.vlcHttpPassword.empty()) return s.vlcHttpPassword;
    static std::mutex s_cacheMtx;
    static ULONGLONG s_lastCheckTick = 0;
    static std::wstring s_cachedPass;
    std::lock_guard<std::mutex> lock(s_cacheMtx);
    ULONGLONG now = GetTickCount64();
    if (now - s_lastCheckTick < 5000 && s_lastCheckTick != 0) {
        return s_cachedPass;
    }
    s_lastCheckTick = now;
    s_cachedPass.clear();

    WCHAR appData[MAX_PATH]{};
    if (GetEnvironmentVariableW(L"APPDATA", appData, ARRAYSIZE(appData)) > 0) {
        std::filesystem::path vlcrc = std::filesystem::path(appData) / L"vlc" / L"vlcrc";
        std::ifstream ifs(vlcrc);
        if (ifs) {
            std::string line;
            while (std::getline(ifs, line)) {
                if (line.rfind("http-password=", 0) == 0) {
                    std::string pw = line.substr(14);
                    while (!pw.empty() && (pw.back() == '\r' || pw.back() == '\n')) {
                        pw.pop_back();
                    }
                    s_cachedPass = Utf8ToWide(pw);
                    break;
                }
            }
        }
    }
    return s_cachedPass;
}

std::optional<NativePlayerInfo> DetectVlc(Settings const& s) {
    if (!s.enableVlc) return std::nullopt;

    struct VlcFindCtx {
        HWND hwnd = nullptr;
        bool anyVlcWindow = false;
        std::wstring title;
    } findCtx;

    EnumWindows(
        [](HWND hWnd, LPARAM lParam) -> BOOL {
            auto* c = reinterpret_cast<VlcFindCtx*>(lParam);
            DWORD pid = 0;
            GetWindowThreadProcessId(hWnd, &pid);
            if (GetProcessBaseNameLower(pid) != L"vlc.exe") return TRUE;
            c->anyVlcWindow = true;

            if (!IsWindowVisible(hWnd) && !IsIconic(hWnd)) return TRUE;
            WCHAR title[512]{};
            if (GetWindowTextW(hWnd, title, ARRAYSIZE(title)) <= 0) return TRUE;
            std::wstring t(title);
            static constexpr wchar_t kVlcSuffix[] = L" - VLC media player";
            size_t sfxLen = ARRAYSIZE(kVlcSuffix) - 1;
            if (t.size() > sfxLen &&
                _wcsicmp(t.c_str() + t.size() - sfxLen, kVlcSuffix) == 0) {
                c->hwnd = hWnd;
                c->title = t.substr(0, t.size() - sfxLen);
                return FALSE;
            }
            return TRUE;
        },
        reinterpret_cast<LPARAM>(&findCtx));

    if (!findCtx.anyVlcWindow) return std::nullopt;

    // Try VLC HTTP API (also supports VLC minimized to tray while process is alive)
    static ULONGLONG s_lastVlcHttpFailTick = 0;
    static bool s_vlcHttpAvailable = false;
    bool tryHttp = s.vlcHttpPort > 0 &&
                   (s_vlcHttpAvailable ||
                    GetTickCount64() - s_lastVlcHttpFailTick > 3000);

    if (tryHttp) {
        std::wstring headers;
        std::wstring pw = GetEffectiveVlcHttpPassword(s);
        if (!pw.empty()) {
            std::string auth = ":" + WideToUtf8(pw);
            headers = L"Authorization: Basic " +
                      Utf8ToWide(Base64Encode(auth)) + L"\r\n";
        }
        auto http = HttpGet(L"127.0.0.1", (INTERNET_PORT)s.vlcHttpPort,
                            L"/requests/status.json", false, 180, headers);
        if (http.statusCode == 200) {
            s_vlcHttpAvailable = true;
            auto j = JsonParser(http.body).Parse();
            if (j && j->type == JsonValue::Object) {
                std::string st = j->GetString("state");
                if (st == "stopped") return std::nullopt;

                NativePlayerInfo info;
                info.kind = MediaSourceKind::Vlc;
                info.hwnd = findCtx.hwnd;
                info.appName = L"vlc.exe";
                info.hasHttpApi = true;
                info.httpPort = s.vlcHttpPort;
                info.isPlaying = (st == "playing");
                info.posSec = j->GetDouble("time", 0.0);
                info.durSec = j->GetDouble("length", 0.0);
                info.hasTime = info.durSec > 0.0;

                if (auto* inf = j->Get("information")) {
                    if (auto* cat = inf->Get("category")) {
                        if (auto* meta = cat->Get("meta")) {
                            info.title = Utf8ToWide(meta->GetString("title"));
                            info.artist = Utf8ToWide(meta->GetString("artist"));
                            if (info.title.empty()) {
                                auto fn = Utf8ToWide(meta->GetString("filename"));
                                CleanMediaFilename(fn, info.title, info.artist);
                            }
                        }
                    }
                }
                if (info.title.empty() && !findCtx.title.empty()) {
                    CleanMediaFilename(findCtx.title, info.title, info.artist);
                }

                // Fetch VLC playlist queue
                auto pl = HttpGet(L"127.0.0.1", (INTERNET_PORT)s.vlcHttpPort,
                                  L"/requests/playlist.json", false, 200,
                                  headers);
                if (pl.statusCode == 200) {
                    auto pj = JsonParser(pl.body).Parse();
                    if (pj) {
                        std::function<void(JsonValue const&)> walk =
                            [&](JsonValue const& node) {
                                if (node.GetString("type") == "leaf") {
                                    QueueItem qi;
                                    std::wstring rawName =
                                        Utf8ToWide(node.GetString("name"));
                                    CleanMediaFilename(rawName, qi.title,
                                                       qi.artist);
                                    double d = node.GetDouble("duration", -1.0);
                                    if (d > 0.0) qi.durationText = FormatSeconds(d);
                                    qi.actionId = Utf8ToWide(node.GetString("id"));
                                    qi.isCurrent =
                                        !node.GetString("current").empty();
                                    qi.index = (int)info.queue.size();
                                    info.queue.push_back(std::move(qi));
                                    return;
                                }
                                if (auto* ch = node.Get("children");
                                    ch && ch->type == JsonValue::Array) {
                                    for (auto const& c : ch->arrVal) {
                                        walk(c);
                                        if (info.queue.size() >= 60) break;
                                    }
                                }
                            };
                        walk(*pj);
                    }
                }
                return info;
            }
        } else {
            s_vlcHttpAvailable = false;
            s_lastVlcHttpFailTick = GetTickCount64();
        }
    }

    if (!findCtx.hwnd || findCtx.title.empty()) return std::nullopt;
    NativePlayerInfo info;
    info.kind = MediaSourceKind::Vlc;
    info.hwnd = findCtx.hwnd;
    info.appName = L"vlc.exe";
    CleanMediaFilename(findCtx.title, info.title, info.artist);
    info.isPlaying = true;
    return info;
}

// ============================================================================
// SMTC Session Management & Unified Media Synchronization
// ============================================================================

std::vector<uint8_t> ReadThumbnailBytes(
    Streams::IRandomAccessStreamReference const& thumbRef) {
    if (!thumbRef) return {};
    try {
        auto stream = WaitAsyncResult(thumbRef.OpenReadAsync(), 3000);
        if (!stream) return {};
        const uint64_t sz = stream.Size();
        constexpr uint64_t kMaxBytes = 24ULL * 1024ULL * 1024ULL;
        if (sz > kMaxBytes) return {};

        Streams::DataReader reader(stream);
        std::vector<uint8_t> bytes;
        if (sz > 0) {
            bytes.resize((size_t)sz);
            size_t got = 0;
            while (got < bytes.size()) {
                const uint32_t want =
                    (uint32_t)std::min<size_t>(bytes.size() - got, 1u << 20);
                const uint32_t n =
                    WaitAsyncResult(reader.LoadAsync(want), 3000);
                if (n == 0) break;
                reader.ReadBytes(winrt::array_view<uint8_t>(
                    bytes.data() + got, bytes.data() + got + n));
                got += n;
            }
            bytes.resize(got);
        } else {
            while (bytes.size() < kMaxBytes) {
                const uint32_t n =
                    WaitAsyncResult(reader.LoadAsync(65536), 3000);
                if (n == 0) break;
                size_t cur = bytes.size();
                bytes.resize(cur + n);
                reader.ReadBytes(winrt::array_view<uint8_t>(
                    bytes.data() + cur, bytes.data() + cur + n));
            }
        }
        try {
            reader.DetachStream();
        } catch (...) {
        }
        return bytes;
    } catch (...) {
        return {};
    }
}

double WinRtDateTimeToSecondsSinceUpdate(
    winrt::Windows::Foundation::DateTime lastUpdated) {
    try {
        auto now = winrt::clock::now();
        auto diff = std::chrono::duration_cast<std::chrono::milliseconds>(
                        now - lastUpdated)
                        .count();
        if (diff >= 0 && diff < 3600 * 1000) {
            return (double)diff / 1000.0;
        }
    } catch (...) {
    }
    return 0.0;
}

std::wstring MakeTrackKey(std::wstring_view title,
                          std::wstring_view artist,
                          std::wstring_view sourceApp) {
    return ToLowerWide(TrimWide(artist)) + L"|" +
           ToLowerWide(TrimWide(title)) + L"|" + ToLowerWide(sourceApp);
}

void UpdateFromSmtcSession(
    Control::GlobalSystemMediaTransportControlsSession const& session,
    bool forceThumb = false) {
    if (!session || g_unloading.load(std::memory_order_acquire)) return;

    // Called by the coordinator and by SMTC event callbacks on arbitrary RPC
    // threads. One update at a time: a burst of property-change events would
    // otherwise run several cross-process queries (and thumbnail reads) in
    // parallel and apply their results out of order.
    static std::mutex s_updateMutex;
    std::lock_guard<std::mutex> updateLock(s_updateMutex);
    if (g_unloading.load(std::memory_order_acquire)) return;

    std::wstring appId;
    try {
        appId = std::wstring(session.SourceAppUserModelId());
    } catch (...) {
    }

    Control::GlobalSystemMediaTransportControlsSessionMediaProperties props{
        nullptr};
    try {
        props = WaitAsyncResult(session.TryGetMediaPropertiesAsync(), 2500);
    } catch (...) {
    }
    if (!props) return;

    std::wstring title(props.Title());
    std::wstring artist(props.Artist());
    std::wstring album(props.AlbumTitle());
    if (title.empty() && artist.empty()) return;

    bool isPlaying = false;
    bool canPlayPause = true, canNext = false, canPrev = false, canSeek = false;
    try {
        auto pb = session.GetPlaybackInfo();
        if (pb) {
            isPlaying =
                pb.PlaybackStatus() ==
                Control::GlobalSystemMediaTransportControlsSessionPlaybackStatus::
                    Playing;
            auto ctrls = pb.Controls();
            if (ctrls) {
                canPlayPause = ctrls.IsPlayEnabled() || ctrls.IsPauseEnabled() ||
                               ctrls.IsPlayPauseToggleEnabled();
                canNext = ctrls.IsNextEnabled();
                canPrev = ctrls.IsPreviousEnabled();
                canSeek = ctrls.IsPlaybackPositionEnabled();
            }
        }
    } catch (...) {
    }

    double posSec = 0.0, durSec = 0.0;
    try {
        auto tl = session.GetTimelineProperties();
        if (tl) {
            posSec = (double)tl.Position().count() / 10000000.0;
            durSec = (double)tl.EndTime().count() / 10000000.0;
            if (isPlaying) {
                posSec += WinRtDateTimeToSecondsSinceUpdate(tl.LastUpdatedTime());
            }
            if (durSec > 0.0) posSec = std::clamp(posSec, 0.0, durSec);
        }
    } catch (...) {
    }

    std::wstring newTrackKey = MakeTrackKey(title, artist, appId);
    bool trackChanged = false;
    bool needThumb = false;
    uint64_t prevTrackStoredHash = 0;
    {
        std::lock_guard<std::mutex> lock(g_stateMutex);
        trackChanged = (g_mediaState.trackKey != newTrackKey ||
                        g_mediaState.source != MediaSourceKind::Smtc);
        prevTrackStoredHash = g_mediaState.thumbnailHash;
        needThumb = forceThumb || trackChanged ||
                    g_mediaState.thumbnailBytes.empty() ||
                    g_mediaState.thumbIsStale;
    }

    std::vector<uint8_t> thumbBytes;
    if (needThumb) {
        try {
            thumbBytes = ReadThumbnailBytes(props.Thumbnail());
        } catch (...) {
        }
    }

    auto computeCoverHash = [](std::vector<uint8_t> const& b) -> uint64_t {
        if (b.empty()) return 0;
        uint64_t h = 14695981039346656037ULL;
        for (uint8_t c : b) {
            h ^= c;
            h *= 1099511628211ULL;
        }
        return h ? h : 1;
    };

    static std::mutex s_smtcCoverMtx;
    static uint64_t s_prevCoverHash = 0;
    static std::wstring s_prevCoverTrack;
    static std::set<uint64_t> s_placeholderHashes;

    bool staleBrowserCover = false;
    uint64_t curHash = computeCoverHash(thumbBytes);
    if (!thumbBytes.empty()) {
        std::lock_guard<std::mutex> lk(s_smtcCoverMtx);
        if (!trackChanged && prevTrackStoredHash != 0 &&
            curHash != prevTrackStoredHash &&
            s_prevCoverTrack == newTrackKey) {
            // Same track transitioned from initial placeholder/stale cover -> real cover!
            s_placeholderHashes.insert(prevTrackStoredHash);
        }

        if (s_placeholderHashes.count(curHash) > 0 ||
            (s_prevCoverHash != 0 && curHash == s_prevCoverHash &&
             s_prevCoverTrack != newTrackKey)) {
            staleBrowserCover = true;
        } else {
            s_prevCoverHash = curHash;
            s_prevCoverTrack = newTrackKey;
        }
    }

    bool thumbUpdatedOnSameTrack = false;
    size_t storedThumbSize = 0;
    {
        std::lock_guard<std::mutex> lock(g_stateMutex);
        const bool sameApp = g_mediaState.sourceAppId == appId;
        const std::wstring prevTitle = g_mediaState.title;
        g_mediaState.source = MediaSourceKind::Smtc;
        g_mediaState.sourceAppId = appId;
        g_mediaState.sourceLabel = PathFindFileNameW(appId.c_str());
        g_mediaState.sourceHwnd = nullptr;
        g_mediaState.title = title;
        g_mediaState.artist = artist;
        g_mediaState.album = album;
        g_mediaState.filePath.clear();
        g_mediaState.isPlaying = isPlaying;
        g_mediaState.canPlayPause = canPlayPause;
        g_mediaState.canNext = canNext;
        g_mediaState.canPrev = canPrev;
        g_mediaState.canSeek = canSeek || durSec > 0.0;
        g_mediaState.positionSec = posSec;
        g_mediaState.durationSec = durSec;
        g_mediaState.positionTickMs = GetTickCount64();
        g_mediaState.lastActiveTickMs = GetTickCount64();

        if (trackChanged) {
            g_mediaState.trackKey = newTrackKey;
            g_mediaState.thumbnailBytes = std::move(thumbBytes);
            g_mediaState.thumbnailHash = curHash;
            g_mediaState.thumbIsStale = staleBrowserCover;
            g_mediaState.thumbnailVersion = ++g_nextThumbVersion;
            g_mediaState.queue.clear();
            g_mediaState.queueSource.clear();

            // Merge BrowserBridge queue if fresh (< 8s) and about this track, or
            // about the previous one of the same app: the page is a little late.
            std::lock_guard<std::mutex> bLock(g_bridgeMutex);
            if (g_bridgeData.active &&
                GetTickCount64() - g_bridgeData.lastReceivedTick < 8000 &&
                !g_bridgeData.queue.empty() &&
                (IsSameTrackTitle(title, g_bridgeData.title) ||
                 (sameApp && IsSameTrackTitle(prevTitle, g_bridgeData.title)))) {
                g_mediaState.queueSource = L"YouTube Music";
                g_mediaState.queue = g_bridgeData.queue;
            }
        } else if (needThumb && !thumbBytes.empty() && !staleBrowserCover &&
                   curHash != g_mediaState.thumbnailHash) {
            g_mediaState.thumbnailBytes = std::move(thumbBytes);
            g_mediaState.thumbnailHash = curHash;
            g_mediaState.thumbIsStale = false;
            g_mediaState.thumbnailVersion = ++g_nextThumbVersion;
            thumbUpdatedOnSameTrack = true;
        }
        g_mediaState.version = ++g_nextVersion;
        storedThumbSize = g_mediaState.thumbnailBytes.size();
    }

    NotifyAllTaskbars();
    if (trackChanged) {
        Wh_Log(L"Better Media Player: SMTC track='%s' artist='%s' thumbBytes=%zu stale=%d hash=%llu",
               title.c_str(), artist.c_str(), storedThumbSize,
               staleBrowserCover ? 1 : 0, (unsigned long long)curHash);
        TriggerLyricsFetchAsync(newTrackKey, title, artist, L"", durSec);
        bool needOnlineArt = false;
        {
            std::lock_guard<std::mutex> lock(g_stateMutex);
            needOnlineArt = g_mediaState.thumbnailBytes.empty() ||
                            g_mediaState.thumbIsStale;
        }
        if (needOnlineArt) {
            TriggerArtworkFetchAsync(newTrackKey, title, artist,
                                     staleBrowserCover ? 1100 : 450);
        }
    } else if (thumbUpdatedOnSameTrack) {
        Wh_Log(L"Better Media Player: SMTC late thumb fetched (%zu bytes)",
               storedThumbSize);
    }
}

// The session the transport buttons act on. Only this accessor and
// AttachSmtcSession touch g_smtcSession, and neither holds g_smtcMutex across
// a call into another process: the taskbar UI thread takes this mutex, so it
// must never be held while waiting on a (possibly hung) media app.
Control::GlobalSystemMediaTransportControlsSession GetAttachedSmtcSession() {
    std::lock_guard<std::mutex> lock(g_smtcMutex);
    return g_smtcSession;
}

// Coordinator thread only.
void AttachSmtcSession(
    Control::GlobalSystemMediaTransportControlsSession const& session) {
    Control::GlobalSystemMediaTransportControlsSession old{nullptr};
    winrt::event_token oldMediaProps{}, oldPlayback{}, oldTimeline{};
    {
        std::lock_guard<std::mutex> lock(g_smtcMutex);
        old = std::exchange(g_smtcSession, nullptr);
        oldMediaProps = std::exchange(g_smtcMediaPropsToken, {});
        oldPlayback = std::exchange(g_smtcPlaybackToken, {});
        oldTimeline = std::exchange(g_smtcTimelineToken, {});
    }
    if (old) {
        try {
            if (oldMediaProps.value) old.MediaPropertiesChanged(oldMediaProps);
        } catch (...) {
        }
        try {
            if (oldPlayback.value) old.PlaybackInfoChanged(oldPlayback);
        } catch (...) {
        }
        try {
            if (oldTimeline.value) old.TimelinePropertiesChanged(oldTimeline);
        } catch (...) {
        }
        old = nullptr;
    }

    if (!session || g_unloading.load(std::memory_order_acquire)) return;

    winrt::event_token mediaProps{}, playback{}, timeline{};
    try {
        mediaProps = session.MediaPropertiesChanged(
            Tracked([](Control::GlobalSystemMediaTransportControlsSession const& s,
               auto const&) {
                CallbackInFlightScope inFlight;
                if (!g_unloading.load()) UpdateFromSmtcSession(s, true);
            }));
        playback = session.PlaybackInfoChanged(
            Tracked([](Control::GlobalSystemMediaTransportControlsSession const& s,
               auto const&) {
                CallbackInFlightScope inFlight;
                if (!g_unloading.load()) UpdateFromSmtcSession(s);
            }));
        timeline = session.TimelinePropertiesChanged(
            Tracked([](Control::GlobalSystemMediaTransportControlsSession const& s,
               auto const&) {
                CallbackInFlightScope inFlight;
                if (!g_unloading.load()) UpdateFromSmtcSession(s);
            }));
    } catch (...) {
    }

    std::lock_guard<std::mutex> lock(g_smtcMutex);
    g_smtcSession = session;
    g_smtcMediaPropsToken = mediaProps;
    g_smtcPlaybackToken = playback;
    g_smtcTimelineToken = timeline;
}

Control::GlobalSystemMediaTransportControlsSession PickBestSmtcSession(
    Control::GlobalSystemMediaTransportControlsSessionManager const& mgr) {
    if (!mgr) return nullptr;
    try {
        auto current = mgr.GetCurrentSession();
        auto sessions = mgr.GetSessions();
        Control::GlobalSystemMediaTransportControlsSession fallback{nullptr};
        for (auto const& s : sessions) {
            try {
                auto pb = s.GetPlaybackInfo();
                if (pb &&
                    pb.PlaybackStatus() ==
                        Control::GlobalSystemMediaTransportControlsSessionPlaybackStatus::
                            Playing) {
                    return s;
                }
                if (!fallback) fallback = s;
            } catch (...) {
            }
        }
        return current ? current : fallback;
    } catch (...) {
        return nullptr;
    }
}

void ApplyNativePlayerInfo(NativePlayerInfo const& info) {
    std::wstring key = MakeTrackKey(info.title, info.artist, info.appName);
    bool trackChanged = false;
    {
        std::lock_guard<std::mutex> lock(g_stateMutex);
        trackChanged = (g_mediaState.trackKey != key ||
                        g_mediaState.source != info.kind);
        g_mediaState.source = info.kind;
        g_mediaState.sourceAppId = info.appName;
        g_mediaState.sourceLabel =
            (info.kind == MediaSourceKind::Vlc) ? L"VLC" : L"MPC-HC";
        g_mediaState.sourceHwnd = info.hwnd;
        g_mediaState.title = info.title;
        g_mediaState.artist =
            info.artist.empty() && info.hasTime
                ? (FormatSeconds(info.posSec) + L" / " +
                   FormatSeconds(info.durSec))
                : info.artist;
        g_mediaState.album.clear();
        g_mediaState.filePath = info.filePath;
        g_mediaState.isPlaying = info.isPlaying;
        g_mediaState.canPlayPause = true;
        g_mediaState.canNext = true;
        g_mediaState.canPrev = true;
        g_mediaState.canSeek = info.hasHttpApi && info.hasTime;
        g_mediaState.positionSec = info.posSec;
        g_mediaState.durationSec = info.durSec;
        g_mediaState.positionTickMs = GetTickCount64();
        g_mediaState.lastActiveTickMs = GetTickCount64();

        if (!info.queue.empty()) {
            g_mediaState.queueSource = g_mediaState.sourceLabel;
            g_mediaState.queue = info.queue;
        } else if (trackChanged) {
            g_mediaState.queue.clear();
            g_mediaState.queueSource.clear();
        }

        if (trackChanged) {
            g_mediaState.trackKey = key;
            g_mediaState.thumbnailBytes.clear();
            g_mediaState.thumbnailHash = 0;
            g_mediaState.thumbIsStale = false;
            g_mediaState.thumbnailVersion = ++g_nextThumbVersion;
        }
        g_mediaState.version = ++g_nextVersion;
    }
    NotifyAllTaskbars();
    if (trackChanged) {
        TriggerLyricsFetchAsync(key, info.title, info.artist, info.filePath,
                                info.durSec);
        TriggerArtworkFetchAsync(key, info.title, info.artist, 0);
    }
}

void ClearActiveMediaIfStale(bool immediate = false) {
    Settings s = GetSettingsSnapshot();
    bool changed = false;
    {
        std::lock_guard<std::mutex> lock(g_stateMutex);
        if (g_mediaState.source != MediaSourceKind::None) {
            bool nativeGone = (g_mediaState.source == MediaSourceKind::Vlc ||
                               g_mediaState.source == MediaSourceKind::MpcHc);
            ULONGLONG elapsed = GetTickCount64() - g_mediaState.lastActiveTickMs;
            if (immediate || nativeGone ||
                elapsed >= (ULONGLONG)s.idleHideDelaySeconds * 1000ULL) {
                g_mediaState.source = MediaSourceKind::None;
                g_mediaState.trackKey.clear();
                g_mediaState.title.clear();
                g_mediaState.artist.clear();
                g_mediaState.isPlaying = false;
                g_mediaState.lyrics.clear();
                g_mediaState.queue.clear();
                g_mediaState.thumbnailBytes.clear();
                g_mediaState.thumbnailHash = 0;
                g_mediaState.thumbIsStale = false;
                g_mediaState.thumbnailVersion = ++g_nextThumbVersion;
                g_mediaState.version = ++g_nextVersion;
                changed = true;
            }
        }
    }
    if (changed) NotifyAllTaskbars();
}

// ============================================================================
// Transport Control Actions (Play/Pause, Next, Prev, Seek, Queue Jump)
// ============================================================================

// These run on the taskbar UI thread (button clicks, lyric drags). Anything
// that talks to another process - SMTC calls into the media app, HTTP to a
// player's web interface - is handed to a background task, so an unresponsive
// player can never freeze the taskbar.

using SmtcSession = Control::GlobalSystemMediaTransportControlsSession;

void RunSmtcCommand(std::function<void(SmtcSession const&)> command) {
    auto session = GetAttachedSmtcSession();
    if (!session) return;
    RunBackgroundTask([session, command = std::move(command)]() mutable {
        MtaScope mta;
        // Released before the apartment is left.
        SmtcSession target = std::move(session);
        try {
            command(target);
        } catch (...) {
        }
    });
}

void SendPlayerPlayPause() {
    MediaState st = GetMediaStateSnapshot();
    if (st.source == MediaSourceKind::Smtc) {
        RunSmtcCommand(
            [](SmtcSession const& s) { s.TryTogglePlayPauseAsync(); });
    } else if (st.source == MediaSourceKind::Vlc) {
        Settings s = GetSettingsSnapshot();
        {
            std::lock_guard<std::mutex> lock(g_stateMutex);
            if (g_mediaState.source == MediaSourceKind::Vlc) {
                g_mediaState.isPlaying = !g_mediaState.isPlaying;
                g_mediaState.version = ++g_nextVersion;
            }
        }
        NotifyAllTaskbars();
        RunBackgroundTask([hwnd = st.sourceHwnd, s]() {
            if (s.vlcHttpPort > 0) {
                std::wstring hdr;
                std::wstring pw = GetEffectiveVlcHttpPassword(s);
                if (!pw.empty()) {
                    hdr = L"Authorization: Basic " +
                          Utf8ToWide(Base64Encode(":" + WideToUtf8(pw))) +
                          L"\r\n";
                }
                auto r = HttpGet(L"127.0.0.1", (INTERNET_PORT)s.vlcHttpPort,
                                 L"/requests/status.json?command=pl_pause",
                                 false, 200, hdr);
                if (r.statusCode == 200) {
                    WakeCoordinator();
                    return;
                }
            }
            if (hwnd && IsWindow(hwnd)) {
                PostMessageW(hwnd, WM_APPCOMMAND, (WPARAM)hwnd,
                             MAKELPARAM(0, APPCOMMAND_MEDIA_PLAY_PAUSE));
            }
            WakeCoordinator();
        });
    } else if (st.source == MediaSourceKind::MpcHc && st.sourceHwnd &&
               IsWindow(st.sourceHwnd)) {
        PostMessageW(st.sourceHwnd, WM_COMMAND, 889, 0);  // ID_PLAY_PLAYPAUSE
        WakeCoordinatorIn(80);
    }
}

// Shared by Next / Previous: VLC web interface first, WM_APPCOMMAND fallback.
void SendVlcTrackCommand(HWND hwnd, PCWSTR httpCommandPath, int appCommand) {
    Settings s = GetSettingsSnapshot();
    RunBackgroundTask(
        [hwnd, s, path = std::wstring(httpCommandPath), appCommand]() {
            if (s.vlcHttpPort > 0) {
                std::wstring hdr;
                std::wstring pw = GetEffectiveVlcHttpPassword(s);
                if (!pw.empty()) {
                    hdr = L"Authorization: Basic " +
                          Utf8ToWide(Base64Encode(":" + WideToUtf8(pw))) +
                          L"\r\n";
                }
                auto r = HttpGet(L"127.0.0.1", (INTERNET_PORT)s.vlcHttpPort,
                                 path, false, 200, hdr);
                if (r.statusCode == 200) {
                    WakeCoordinatorIn(80);
                    return;
                }
            }
            if (hwnd && IsWindow(hwnd)) {
                PostMessageW(hwnd, WM_APPCOMMAND, (WPARAM)hwnd,
                             MAKELPARAM(0, appCommand));
                WakeCoordinatorIn(120);
            }
        });
}

void SendPlayerNext() {
    MediaState st = GetMediaStateSnapshot();
    if (st.source == MediaSourceKind::Smtc) {
        RunSmtcCommand([](SmtcSession const& s) { s.TrySkipNextAsync(); });
    } else if (st.source == MediaSourceKind::Vlc) {
        SendVlcTrackCommand(st.sourceHwnd,
                            L"/requests/status.json?command=pl_next",
                            APPCOMMAND_MEDIA_NEXTTRACK);
    } else if (st.source == MediaSourceKind::MpcHc && st.sourceHwnd &&
               IsWindow(st.sourceHwnd)) {
        PostMessageW(st.sourceHwnd, WM_APPCOMMAND, (WPARAM)st.sourceHwnd,
                     MAKELPARAM(0, APPCOMMAND_MEDIA_NEXTTRACK));
        WakeCoordinatorIn(120);
    }
}

void SendPlayerPrev() {
    MediaState st = GetMediaStateSnapshot();
    if (st.source == MediaSourceKind::Smtc) {
        RunSmtcCommand([](SmtcSession const& s) { s.TrySkipPreviousAsync(); });
    } else if (st.source == MediaSourceKind::Vlc) {
        SendVlcTrackCommand(st.sourceHwnd,
                            L"/requests/status.json?command=pl_previous",
                            APPCOMMAND_MEDIA_PREVIOUSTRACK);
    } else if (st.source == MediaSourceKind::MpcHc && st.sourceHwnd &&
               IsWindow(st.sourceHwnd)) {
        PostMessageW(st.sourceHwnd, WM_APPCOMMAND, (WPARAM)st.sourceHwnd,
                     MAKELPARAM(0, APPCOMMAND_MEDIA_PREVIOUSTRACK));
        WakeCoordinatorIn(120);
    }
}

void SendPlayerSeekSeconds(double targetSec) {
    if (targetSec < 0.0) targetSec = 0.0;
    MediaState st = GetMediaStateSnapshot();
    if (st.durationSec > 0.0 && targetSec > st.durationSec) {
        targetSec = st.durationSec;
    }

    // Optimistically snap local position so lyrics stay instant even before SMTC ack
    {
        std::lock_guard<std::mutex> lock(g_stateMutex);
        g_mediaState.positionSec = targetSec;
        g_mediaState.positionTickMs = GetTickCount64();
        g_mediaState.version = ++g_nextVersion;
    }
    NotifyAllTaskbars();

    if (st.source == MediaSourceKind::Smtc) {
        int64_t ticks = (int64_t)std::llround(targetSec * 10000000.0);
        RunSmtcCommand([ticks](SmtcSession const& s) {
            s.TryChangePlaybackPositionAsync(ticks);
        });
    } else if (st.source == MediaSourceKind::Vlc) {
        Settings s = GetSettingsSnapshot();
        RunBackgroundTask([s, targetSec]() {
            if (s.vlcHttpPort <= 0) return;
            std::wstring hdr;
            std::wstring pw = GetEffectiveVlcHttpPassword(s);
            if (!pw.empty()) {
                hdr = L"Authorization: Basic " +
                      Utf8ToWide(Base64Encode(":" + WideToUtf8(pw))) +
                      L"\r\n";
            }
            std::wstring path = L"/requests/status.json?command=seek&val=" +
                                std::to_wstring((long long)std::llround(targetSec));
            HttpGet(L"127.0.0.1", (INTERNET_PORT)s.vlcHttpPort, path, false, 200,
                    hdr);
        });
    } else if (st.source == MediaSourceKind::MpcHc) {
        Settings s = GetSettingsSnapshot();
        int port = s.mpcHttpPort > 0 ? s.mpcHttpPort : ReadMpcHttpPortFromRegistry();
        if (port > 0) {
            RunBackgroundTask([port, targetSec]() {
                std::wstring path = L"/command.html?wm_command=-1&position=" +
                                    FormatHmsPadded(targetSec);
                HttpGet(L"127.0.0.1", (INTERNET_PORT)port, path, false, 200);
            });
        }
    }
}

void SendPlayerSeekDelta(double deltaSec) {
    MediaState st = GetMediaStateSnapshot();
    if (st.source == MediaSourceKind::None) return;
    double cur = ComputeLivePositionSec(st);
    double target = cur + deltaSec;
    if (target < 0.0) target = 0.0;
    if (st.durationSec > 0.0 && target > st.durationSec) {
        target = st.durationSec;
    }
    SendPlayerSeekSeconds(target);
}

void SendQueueItemActivate(QueueItem const& item) {
    MediaState st = GetMediaStateSnapshot();
    if (st.queueSource == L"YouTube Music") {
        EnqueueBrowserBridgeCommand("{\"action\":\"playIndex\",\"index\":" +
                                    std::to_string(item.index) + "}");
    } else if (st.source == MediaSourceKind::Vlc && !item.actionId.empty()) {
        Settings s = GetSettingsSnapshot();
        RunBackgroundTask([s, id = item.actionId]() {
            if (s.vlcHttpPort <= 0) return;
            std::wstring hdr;
            std::wstring pw = GetEffectiveVlcHttpPassword(s);
            if (!pw.empty()) {
                hdr = L"Authorization: Basic " +
                      Utf8ToWide(Base64Encode(":" + WideToUtf8(pw))) +
                      L"\r\n";
            }
            HttpGet(L"127.0.0.1", (INTERNET_PORT)s.vlcHttpPort,
                    L"/requests/status.json?command=pl_play&id=" + id, false,
                    200, hdr);
        });
    } else if (st.source == MediaSourceKind::MpcHc && !item.actionId.empty()) {
        // Launch file in existing MPC-HC instance
        ShellExecuteW(nullptr, L"open", item.actionId.c_str(), nullptr, nullptr,
                      SW_SHOWNOACTIVATE);
    }
}

// ============================================================================
// Background Coordinator Thread (SMTC + Native Players + Fullscreen Check)
// ============================================================================

// Backend threads. They are started lazily, when a taskbar UI is created in
// this process, so the other explorer.exe processes (folder windows, etc.)
// that load the mod run nothing at all. Guarded by g_backendMutex.
std::mutex g_backendMutex;
std::atomic<bool> g_backendStarted{false};
HANDLE g_workerThread = nullptr;
HANDLE g_eventThread = nullptr;
std::atomic<DWORD> g_eventThreadId{0};

// ----------------------------------------------------------------------------
// WinEvent monitor thread
// ----------------------------------------------------------------------------
//
// Out-of-context WinEvent callbacks are delivered through the message loop of
// the thread that installed the hook, and only that thread can remove the
// hook. The hooks therefore live on a dedicated thread. (Installing them from
// Wh_ModAfterInit put a system-wide EVENT_OBJECT_LOCATIONCHANGE stream - every
// mouse move - on explorer's main UI thread, and left the hooks installed on
// unload, so the next event called into the unmapped DLL and crashed the
// shell.)
//
// Only cheap, low-frequency signals are used: foreground changes, minimize /
// restore, and location changes of the foreground window's process, which are
// filtered down to "the foreground window started / stopped covering its
// monitor". Everything else is picked up by the coordinator's regular poll.

struct WinEventState {  // Event thread only.
    HWINEVENTHOOK hookForeground = nullptr;
    HWINEVENTHOOK hookMinimize = nullptr;
    HWINEVENTHOOK hookFgLocation = nullptr;
    HWND fgRoot = nullptr;
    DWORD fgPid = 0;
    bool fgCoversMonitor = false;
};
WinEventState g_winEventState;

bool WindowCoversItsMonitor(HWND hWnd) {
    if (!hWnd || !IsWindowVisible(hWnd) || IsIconic(hWnd)) return false;
    RECT rc{};
    if (!GetWindowRect(hWnd, &rc)) return false;
    HMONITOR hMon = MonitorFromWindow(hWnd, MONITOR_DEFAULTTONULL);
    MONITORINFO mi{};
    mi.cbSize = sizeof(mi);
    if (!hMon || !GetMonitorInfoW(hMon, &mi)) return false;
    RECT const& m = mi.rcMonitor;
    return rc.left <= m.left + 2 && rc.top <= m.top + 2 &&
           rc.right >= m.right - 2 && rc.bottom >= m.bottom - 2;
}

void CALLBACK WinEventMonitorProc(HWINEVENTHOOK,
                                  DWORD event,
                                  HWND hwnd,
                                  LONG idObject,
                                  LONG idChild,
                                  DWORD,
                                  DWORD);

void RetargetForegroundLocationHook() {
    auto& st = g_winEventState;
    HWND fg = GetForegroundWindow();
    HWND root = fg ? GetAncestor(fg, GA_ROOT) : nullptr;
    DWORD pid = 0;
    if (root) GetWindowThreadProcessId(root, &pid);
    if (pid == GetCurrentProcessId()) {
        // Explorer's own windows never count as fullscreen apps.
        root = nullptr;
        pid = 0;
    }

    st.fgRoot = root;
    st.fgCoversMonitor = WindowCoversItsMonitor(root);
    if (pid == st.fgPid && (st.hookFgLocation || !pid)) return;

    if (st.hookFgLocation) {
        UnhookWinEvent(st.hookFgLocation);
        st.hookFgLocation = nullptr;
    }
    st.fgPid = pid;
    if (pid) {
        st.hookFgLocation = SetWinEventHook(
            EVENT_OBJECT_LOCATIONCHANGE, EVENT_OBJECT_LOCATIONCHANGE, nullptr,
            WinEventMonitorProc, pid, 0, WINEVENT_OUTOFCONTEXT);
    }
}

void CALLBACK WinEventMonitorProc(HWINEVENTHOOK,
                                  DWORD event,
                                  HWND hwnd,
                                  LONG idObject,
                                  LONG idChild,
                                  DWORD,
                                  DWORD) {
    if (g_unloading.load(std::memory_order_acquire)) return;
    auto& st = g_winEventState;
    switch (event) {
        case EVENT_SYSTEM_FOREGROUND:
            RetargetForegroundLocationHook();
            WakeCoordinator();
            break;

        case EVENT_SYSTEM_MINIMIZESTART:
        case EVENT_SYSTEM_MINIMIZEEND:
            WakeCoordinatorForLayout();
            break;

        case EVENT_OBJECT_LOCATIONCHANGE: {
            if (idObject != OBJID_WINDOW || idChild != CHILDID_SELF || !hwnd ||
                hwnd != st.fgRoot) {
                break;
            }
            bool covers = WindowCoversItsMonitor(hwnd);
            if (covers != st.fgCoversMonitor) {
                st.fgCoversMonitor = covers;
                WakeCoordinatorForLayout();
            }
            break;
        }
    }
}

void WinEventThreadMain() {
    MSG msg;
    // Create the message queue before publishing the thread id, so the
    // WM_QUIT that stops this thread cannot be lost.
    PeekMessageW(&msg, nullptr, WM_USER, WM_USER, PM_NOREMOVE);
    g_eventThreadId.store(GetCurrentThreadId(), std::memory_order_release);

    auto& st = g_winEventState;
    st = WinEventState{};
    st.hookForeground = SetWinEventHook(
        EVENT_SYSTEM_FOREGROUND, EVENT_SYSTEM_FOREGROUND, nullptr,
        WinEventMonitorProc, 0, 0, WINEVENT_OUTOFCONTEXT);
    st.hookMinimize = SetWinEventHook(
        EVENT_SYSTEM_MINIMIZESTART, EVENT_SYSTEM_MINIMIZEEND, nullptr,
        WinEventMonitorProc, 0, 0,
        WINEVENT_OUTOFCONTEXT | WINEVENT_SKIPOWNPROCESS);
    RetargetForegroundLocationHook();

    while (!g_unloading.load(std::memory_order_acquire)) {
        BOOL got = GetMessageW(&msg, nullptr, 0, 0);
        if (got == 0 || got == -1) break;  // WM_QUIT or failure.
        DispatchMessageW(&msg);
    }

    // Same thread that installed them: the only place this can succeed.
    if (st.hookFgLocation) UnhookWinEvent(st.hookFgLocation);
    if (st.hookMinimize) UnhookWinEvent(st.hookMinimize);
    if (st.hookForeground) UnhookWinEvent(st.hookForeground);
    st = WinEventState{};
}

// Callers hold g_backendMutex.
void StopWinEventThreadLocked() {
    if (!g_eventThread) return;
    // The thread id cannot be reused while the handle is open and the thread
    // has not exited, so posting to it is safe. Posting is repeated in case
    // the thread had not published its id yet.
    for (int attempt = 0; attempt < 50; attempt++) {
        if (WaitForSingleObject(g_eventThread, 0) == WAIT_OBJECT_0) break;
        if (DWORD tid = g_eventThreadId.load(std::memory_order_acquire)) {
            PostThreadMessageW(tid, WM_QUIT, 0, 0);
        }
        if (WaitForSingleObject(g_eventThread, 100) == WAIT_OBJECT_0) break;
    }
    JoinModThread(g_eventThread, 0);
    g_eventThreadId.store(0, std::memory_order_release);
}

// ----------------------------------------------------------------------------
// Coordinator thread
// ----------------------------------------------------------------------------

// Sleeps until the next pass is due. Returns false when the mod is unloading.
// Wake-ups are rate limited: however many events arrive, full passes stay at
// least kMinFullSpacingMs apart, and layout-only wake-ups just re-check the
// monitors instead of re-scanning every media source.
bool CoordinatorWait(DWORD intervalMs) {
    constexpr DWORD kMinFullSpacingMs = 200;
    constexpr DWORD kLayoutSettleMs = 60;

    const ULONGLONG start = GetTickCount64();
    HANDLE handles[2] = {g_stopEvent, g_workerWakeEvent};
    for (;;) {
        const ULONGLONG now = GetTickCount64();
        ULONGLONG deadline = start + intervalMs;
        const ULONGLONG wakeAt = g_wakeAtTick.load(std::memory_order_acquire);
        if (wakeAt && wakeAt < deadline) deadline = wakeAt;
        if (now >= deadline) break;

        DWORD r = WaitForMultipleObjects(2, handles, FALSE,
                                         (DWORD)(deadline - now));
        if (r == WAIT_TIMEOUT) break;
        if (r != WAIT_OBJECT_0 + 1) return false;  // Stop requested / failure.

        const uint32_t reasons =
            g_wakeReasons.exchange(0, std::memory_order_acq_rel);
        if (reasons & kWakeFull) {
            const ULONGLONG elapsed = GetTickCount64() - start;
            if (elapsed < kMinFullSpacingMs &&
                WaitForStop((DWORD)(kMinFullSpacingMs - elapsed))) {
                return false;
            }
            break;
        }
        if (reasons & kWakeLayout) {
            // Let the window finish its transition, then re-check.
            if (WaitForStop(kLayoutSettleMs)) return false;
            if (RefreshMonitorAndFullscreenState()) NotifyAllTaskbars();
        }
        // Otherwise a delayed wake was scheduled: loop to pick up the deadline.
    }

    // A full pass follows; requests made up to now are covered by it.
    g_wakeReasons.store(0, std::memory_order_release);
    ULONGLONG wakeAt = g_wakeAtTick.load(std::memory_order_acquire);
    if (wakeAt && wakeAt <= GetTickCount64()) {
        g_wakeAtTick.compare_exchange_strong(wakeAt, 0,
                                             std::memory_order_acq_rel);
    }
    return !g_unloading.load(std::memory_order_acquire);
}

// Coordinator thread only. Retried periodically: at sign-in the request can
// fail because the media session service is not up yet, and giving up for good
// left SMTC sources dead until the mod was restarted.
void TryAcquireSmtcManager() {
    static ULONGLONG s_lastAttemptTick = 0;
    const ULONGLONG now = GetTickCount64();
    if (s_lastAttemptTick && now - s_lastAttemptTick < 5000) return;
    s_lastAttemptTick = now;

    try {
        auto mgr = WaitAsyncResult(
            Control::GlobalSystemMediaTransportControlsSessionManager::
                RequestAsync(),
            5000);
        if (!mgr) return;
        g_smtcSessionsChangedToken =
            mgr.SessionsChanged(Tracked([](auto const&, auto const&) {
                CallbackInFlightScope inFlight;
                WakeCoordinator();
            }));
        g_smtcCurrentChangedToken =
            mgr.CurrentSessionChanged(Tracked([](auto const&, auto const&) {
                CallbackInFlightScope inFlight;
                WakeCoordinator();
            }));
        g_smtcMgr = mgr;
    } catch (...) {
    }
}

// One evaluation of all media sources. Returns whether a native player (VLC,
// MPC-HC) is the active source.
bool CoordinatorPass() {
    Settings s = GetSettingsSnapshot();
    if (s.enableSmtc && !g_smtcMgr) TryAcquireSmtcManager();

    // 1. Check Fullscreen & Monitor Topology
    if (RefreshMonitorAndFullscreenState()) {
        NotifyAllTaskbars();
    }

    // 2. Evaluate Active Media Source
    bool smtcHasActive = false;
    bool smtcIsPlaying = false;
    Control::GlobalSystemMediaTransportControlsSession smtcBest{nullptr};
    if (s.enableSmtc && g_smtcMgr) {
        smtcBest = PickBestSmtcSession(g_smtcMgr);
        if (smtcBest) {
            try {
                auto pb = smtcBest.GetPlaybackInfo();
                auto status = pb ? pb.PlaybackStatus()
                                 : Control::GlobalSystemMediaTransportControlsSessionPlaybackStatus::
                                       Stopped;
                if (status !=
                    Control::GlobalSystemMediaTransportControlsSessionPlaybackStatus::
                        Closed) {
                    smtcHasActive = true;
                    smtcIsPlaying =
                        (status ==
                         Control::GlobalSystemMediaTransportControlsSessionPlaybackStatus::
                             Playing);
                }
            } catch (...) {
            }
        }
    }

    // Priority: Playing SMTC > Playing MPC-HC/VLC > Foreground/Last-active player
    bool nativeMatched = false;
    static HWND s_lastPlayerFgHwnd = nullptr;
    HWND fgWnd = GetForegroundWindow();
    if (fgWnd) {
        DWORD fgPid = 0;
        GetWindowThreadProcessId(fgWnd, &fgPid);
        if (fgPid != GetCurrentProcessId()) {
            s_lastPlayerFgHwnd = fgWnd;
        }
    }

    if (!smtcIsPlaying) {
        auto mpc = DetectMpcHc(s);
        auto vlc = DetectVlc(s);
        MediaSourceKind curSource = GetMediaStateSnapshot().source;

        auto pickNative = [&](std::optional<NativePlayerInfo> const& p,
                              MediaSourceKind kind) -> bool {
            if (!p) return false;
            if (p->isPlaying || !smtcHasActive || curSource == kind ||
                (p->hwnd && s_lastPlayerFgHwnd == p->hwnd)) {
                ApplyNativePlayerInfo(*p);
                return true;
            }
            return false;
        };

        // Check whichever native player is playing or currently foreground/active
        if (mpc && mpc->isPlaying) {
            ApplyNativePlayerInfo(*mpc);
            nativeMatched = true;
        } else if (vlc && vlc->isPlaying) {
            ApplyNativePlayerInfo(*vlc);
            nativeMatched = true;
        } else if (pickNative(mpc, MediaSourceKind::MpcHc)) {
            nativeMatched = true;
        } else if (pickNative(vlc, MediaSourceKind::Vlc)) {
            nativeMatched = true;
        }
    }

    static std::wstring s_thumbRetryTrackKey;
    static int s_thumbRetryCount = 0;

    if (!nativeMatched && smtcHasActive && smtcBest) {
        bool needAttach = false;
        {
            std::lock_guard<std::mutex> lock(g_smtcMutex);
            needAttach = (g_smtcSession != smtcBest);
        }
        if (needAttach) {
            s_thumbRetryTrackKey.clear();
            s_thumbRetryCount = 0;
            AttachSmtcSession(smtcBest);
            UpdateFromSmtcSession(smtcBest);
        } else {
            MediaState snap = GetMediaStateSnapshot();
            if (snap.source == MediaSourceKind::Smtc &&
                (snap.thumbnailBytes.empty() || snap.thumbIsStale)) {
                if (snap.trackKey != s_thumbRetryTrackKey) {
                    s_thumbRetryTrackKey = snap.trackKey;
                    s_thumbRetryCount = 0;
                }
                if (s_thumbRetryCount < 8) {
                    s_thumbRetryCount++;
                    UpdateFromSmtcSession(smtcBest);
                }
            }
        }
    } else if (!smtcHasActive) {
        s_thumbRetryTrackKey.clear();
        s_thumbRetryCount = 0;
        AttachSmtcSession(nullptr);
    }

    if (!smtcHasActive && !nativeMatched) {
        ClearActiveMediaIfStale();
    }
    return nativeMatched;
}

void CoordinatorThreadMain() {
    winrt::init_apartment(winrt::apartment_type::multi_threaded);

    RefreshMonitorAndFullscreenState();

    while (!g_unloading.load(std::memory_order_acquire)) {
        bool nativeMatched = false;
        try {
            nativeMatched = CoordinatorPass();
        } catch (...) {
            // Ending this thread would leave the player dead until a restart.
            Wh_Log(L"Better Media Player: Media source check failed 0x%08X",
                   winrt::to_hresult());
        }

        // Idle wait: 450ms when native player active (fast close/time sync),
        // 950ms otherwise, woken early by SMTC or WinEvent notifications.
        if (!CoordinatorWait(nativeMatched ? 450 : 950)) break;
    }

    // Detach from SMTC. g_unloading is set, so this only revokes the handlers.
    AttachSmtcSession(nullptr);
    if (g_smtcMgr) {
        try {
            if (g_smtcSessionsChangedToken.value)
                g_smtcMgr.SessionsChanged(g_smtcSessionsChangedToken);
        } catch (...) {
        }
        try {
            if (g_smtcCurrentChangedToken.value)
                g_smtcMgr.CurrentSessionChanged(g_smtcCurrentChangedToken);
        } catch (...) {
        }
        g_smtcSessionsChangedToken = {};
        g_smtcCurrentChangedToken = {};
        g_smtcMgr = nullptr;
    }

    winrt::uninit_apartment();
}

// Starts the coordinator, the WinEvent thread and the browser bridge the first
// time a taskbar UI exists in this process. Called on taskbar UI threads, so
// it never waits: if the lock is busy the next refresh simply tries again.
void EnsureBackendStarted() {
    if (g_backendStarted.load(std::memory_order_acquire) ||
        g_unloading.load(std::memory_order_acquire)) {
        return;
    }
    std::unique_lock<std::mutex> lock(g_backendMutex, std::try_to_lock);
    if (!lock.owns_lock()) return;
    if (g_backendStarted.load(std::memory_order_acquire) ||
        g_unloading.load(std::memory_order_acquire)) {
        return;
    }
    g_backendStarted.store(true, std::memory_order_release);

    g_workerThread = StartModThread(CoordinatorThreadMain, false);
    g_eventThread = StartModThread(WinEventThreadMain, false);

    Settings s = GetSettingsSnapshot();
    if (s.enableBrowserBridge) StartBrowserBridgeLocked(s.browserBridgePort);
    Wh_Log(L"Better Media Player: Backend started");
}

// Applies a changed bridge port / enable setting without touching the server
// when nothing relevant changed.
void SyncBrowserBridgeWithSettings() {
    std::lock_guard<std::mutex> lock(g_backendMutex);
    if (!g_backendStarted.load(std::memory_order_acquire) ||
        g_unloading.load(std::memory_order_acquire)) {
        return;
    }
    Settings s = GetSettingsSnapshot();
    int wantPort = s.enableBrowserBridge ? s.browserBridgePort : 0;
    if (wantPort == g_bridgeRunningPort) return;
    StopBrowserBridgeLocked();
    StartBrowserBridgeLocked(wantPort);
}

// Unload: stops every backend thread. g_unloading is already set.
void StopBackend() {
    std::lock_guard<std::mutex> lock(g_backendMutex);
    if (g_stopEvent) SetEvent(g_stopEvent);
    if (g_workerWakeEvent) SetEvent(g_workerWakeEvent);
    if (g_bridgeStopFlag) {
        g_bridgeStopFlag->store(true, std::memory_order_release);
    }

    StopWinEventThreadLocked();
    JoinModThread(g_workerThread, 12000);
    StopBrowserBridgeLocked();
}

// ============================================================================
// Taskbar XAML Discovery (Windows 11 21H2 - 26H2+)
// ============================================================================

void* CTaskBand_ITaskListWndSite_vftable = nullptr;
void* CSecondaryTaskBand_ITaskListWndSite_vftable = nullptr;

using CTaskBand_GetTaskbarHost_t = void*(WINAPI*)(void* pThis, void** result);
CTaskBand_GetTaskbarHost_t CTaskBand_GetTaskbarHost_Original = nullptr;
void* TaskbarHost_FrameHeight_Original = nullptr;
using CSecondaryTaskBand_GetTaskbarHost_t = void*(WINAPI*)(void* pThis,
                                                           void** result);
CSecondaryTaskBand_GetTaskbarHost_t CSecondaryTaskBand_GetTaskbarHost_Original =
    nullptr;
using std__Ref_count_base__Decref_t = void(WINAPI*)(void* pThis);
std__Ref_count_base__Decref_t std__Ref_count_base__Decref_Original = nullptr;

size_t ResolveTaskbarElementIUnknownOffset() {
    static const size_t offset = []() -> size_t {
        size_t resolved = 0x48;
#if defined(_M_X64)
        const BYTE* b =
            reinterpret_cast<const BYTE*>(TaskbarHost_FrameHeight_Original);
        if (b) {
            for (int i = 0; i + 4 <= 32; i++) {
                if (b[i] == 0x48 && b[i + 1] == 0x83 && b[i + 2] == 0xC1 &&
                    b[i + 3] <= 0x7F) {
                    resolved = b[i + 3];
                    break;
                }
                if (i + 7 <= 32 && b[i] == 0x48 && b[i + 1] == 0x81 &&
                    b[i + 2] == 0xC1) {
                    uint32_t imm = *reinterpret_cast<const uint32_t*>(b + i + 3);
                    if (imm <= 0x200) {
                        resolved = imm;
                        break;
                    }
                }
            }
        }
#endif
        return resolved;
    }();
    return offset;
}

XamlRoot XamlRootFromTaskbarHostSharedPtr(void* taskbarHostSharedPtr[2]) {
    void* hostPtr = taskbarHostSharedPtr[0];
    void* refCountPtr = taskbarHostSharedPtr[1];
    XamlRoot result{nullptr};
    if (hostPtr) {
        size_t offset = ResolveTaskbarElementIUnknownOffset();
        auto* taskbarElementIUnknown = *reinterpret_cast<IUnknown**>(
            reinterpret_cast<BYTE*>(hostPtr) + offset);
        if (taskbarElementIUnknown) {
            try {
                FrameworkElement taskbarElement{nullptr};
                taskbarElementIUnknown->QueryInterface(
                    winrt::guid_of<FrameworkElement>(),
                    winrt::put_abi(taskbarElement));
                if (taskbarElement) result = taskbarElement.XamlRoot();
            } catch (...) {
            }
        }
    }
    if (refCountPtr && std__Ref_count_base__Decref_Original) {
        std__Ref_count_base__Decref_Original(refCountPtr);
    }
    return result;
}

bool IsReadableMemoryRange(void const* ptr, size_t size) {
    if (!ptr) return false;
    MEMORY_BASIC_INFORMATION mbi{};
    if (VirtualQuery(ptr, &mbi, sizeof(mbi)) == 0) return false;
    if (mbi.State != MEM_COMMIT) return false;
    constexpr DWORD kReadable = PAGE_READONLY | PAGE_READWRITE | PAGE_WRITECOPY |
                                PAGE_EXECUTE_READ | PAGE_EXECUTE_READWRITE |
                                PAGE_EXECUTE_WRITECOPY;
    if ((mbi.Protect & kReadable) == 0 || (mbi.Protect & PAGE_GUARD) != 0)
        return false;
    uintptr_t end = reinterpret_cast<uintptr_t>(mbi.BaseAddress) + mbi.RegionSize;
    return reinterpret_cast<uintptr_t>(ptr) + size <= end;
}

void* FindInterfacePtrInBand(void* taskBand, void* expectedVftable) {
    if (!taskBand || !expectedVftable) return nullptr;
    void** cur = reinterpret_cast<void**>(taskBand);
    for (int i = 0; i < 48; i++, cur++) {
        if (!IsReadableMemoryRange(cur, sizeof(void*))) return nullptr;
        if (*cur == expectedVftable) return cur;
    }
    return nullptr;
}

XamlRoot GetTaskbarXamlRoot(HWND hTaskbarWnd) {
    HWND hTaskSwWnd =
        reinterpret_cast<HWND>(GetPropW(hTaskbarWnd, L"TaskbandHWND"));
    if (!hTaskSwWnd) return nullptr;
    void* taskBand = reinterpret_cast<void*>(GetWindowLongPtrW(hTaskSwWnd, 0));
    void* sitePtr =
        FindInterfacePtrInBand(taskBand, CTaskBand_ITaskListWndSite_vftable);
    if (!sitePtr || !CTaskBand_GetTaskbarHost_Original) return nullptr;
    void* ptrs[2]{};
    CTaskBand_GetTaskbarHost_Original(sitePtr, ptrs);
    return XamlRootFromTaskbarHostSharedPtr(ptrs);
}

XamlRoot GetSecondaryTaskbarXamlRoot(HWND hSecondaryTaskbarWnd) {
    HWND hWorker = nullptr;
    int workerIdx = 0;
    while ((hWorker = FindWindowExW(hSecondaryTaskbarWnd, hWorker, L"WorkerW",
                                    nullptr)) != nullptr) {
        workerIdx++;
        void* taskBand =
            reinterpret_cast<void*>(GetWindowLongPtrW(hWorker, 0));
        void* sitePtr = FindInterfacePtrInBand(
            taskBand, CSecondaryTaskBand_ITaskListWndSite_vftable);
        if (sitePtr && CSecondaryTaskBand_GetTaskbarHost_Original) {
            void* ptrs[2]{};
            CSecondaryTaskBand_GetTaskbarHost_Original(sitePtr, ptrs);
            if (auto xr = XamlRootFromTaskbarHostSharedPtr(ptrs)) {
                return xr;
            }
        }
    }
    static bool s_loggedSecFail = false;
    if (!s_loggedSecFail) {
        s_loggedSecFail = true;
        Wh_Log(L"Better Media Player: GetSecondaryTaskbarXamlRoot failed hwnd=%p workers=%d symVft=%p symHost=%p",
               hSecondaryTaskbarWnd, workerIdx,
               CSecondaryTaskBand_ITaskListWndSite_vftable,
               (void*)CSecondaryTaskBand_GetTaskbarHost_Original);
    }
    return nullptr;
}

FrameworkElement FindChildByName(DependencyObject const& root, PCWSTR name,
                                 int depth = 24) {
    if (!root || depth <= 0) return nullptr;
    int count = Media::VisualTreeHelper::GetChildrenCount(root);
    for (int i = 0; i < count; i++) {
        auto child = Media::VisualTreeHelper::GetChild(root, i);
        if (auto fe = child.try_as<FrameworkElement>();
            fe && fe.Name() == name) {
            return fe;
        }
        if (auto found = FindChildByName(child, name, depth - 1)) return found;
    }
    return nullptr;
}

FrameworkElement FindChildByClassName(DependencyObject const& root,
                                      PCWSTR className,
                                      int depth = 24) {
    if (!root || depth <= 0) return nullptr;
    int count = Media::VisualTreeHelper::GetChildrenCount(root);
    for (int i = 0; i < count; i++) {
        auto child = Media::VisualTreeHelper::GetChild(root, i);
        if (auto fe = child.try_as<FrameworkElement>();
            fe && winrt::get_class_name(fe) == className) {
            return fe;
        }
        if (auto found = FindChildByClassName(child, className, depth - 1))
            return found;
    }
    return nullptr;
}

Controls::Grid FindTaskbarRootGrid(FrameworkElement const& root) {
    if (!root) return nullptr;
    FrameworkElement tf{nullptr};
    if (winrt::get_class_name(root) == L"Taskbar.TaskbarFrame" ||
        root.Name() == L"TaskbarFrame") {
        tf = root;
    } else {
        tf = FindChildByClassName(root, L"Taskbar.TaskbarFrame", 16);
    }
    if (tf) {
        if (auto g = FindChildByName(tf, L"RootGrid", 16).try_as<Controls::Grid>()) {
            return g;
        }
    }
    if (auto repeater = FindChildByName(root, L"TaskbarFrameRepeater", 20)) {
        for (auto up = Media::VisualTreeHelper::GetParent(repeater); up;
             up = Media::VisualTreeHelper::GetParent(up)) {
            if (auto g = up.try_as<Controls::Grid>()) {
                return g;
            }
        }
    }
    return FindChildByName(root, L"RootGrid", 20).try_as<Controls::Grid>();
}

FrameworkElement FindTrayFrameGrid(FrameworkElement const& root) {
    if (!root) return nullptr;
    if (auto f = FindChildByName(root, L"SystemTrayFrameGrid", 20)) return f;
    for (PCWSTR inner :
         {L"NotificationCenterButton", L"ClockButton", L"ShowDesktopStack"}) {
        auto el = FindChildByName(root, inner, 20);
        if (!el) continue;
        for (auto up = Media::VisualTreeHelper::GetParent(el); up;
             up = Media::VisualTreeHelper::GetParent(up)) {
            auto panel = up.try_as<Controls::Panel>();
            if (panel && (up.try_as<Controls::Grid>() ||
                          up.try_as<Controls::StackPanel>()) &&
                panel.Children().Size() >= 2) {
                return panel.as<FrameworkElement>();
            }
        }
    }
    return nullptr;
}

// Set as Tag on a widget that got its own column in the system tray grid.
constexpr wchar_t TRAY_COLUMN_TAG[] = L"BetterMediaPlayer_TrayColumn";

// Removes one of our elements, and the tray column that was added for it.
bool RemoveFromPanel(Controls::Panel const& panel, FrameworkElement const& el) {
    uint32_t idx = 0;
    if (!panel.Children().IndexOf(el, idx)) return false;
    panel.Children().RemoveAt(idx);

    auto grid = panel.try_as<Controls::Grid>();
    if (grid && winrt::unbox_value_or<winrt::hstring>(el.Tag(), L"") ==
                    TRAY_COLUMN_TAG) {
        const int col = Controls::Grid::GetColumn(el);
        if (col < (int)grid.ColumnDefinitions().Size()) {
            grid.ColumnDefinitions().RemoveAt(col);
            for (auto const& child : grid.Children()) {
                auto fe = child.try_as<FrameworkElement>();
                if (fe && Controls::Grid::GetColumn(fe) > col) {
                    Controls::Grid::SetColumn(
                        fe, Controls::Grid::GetColumn(fe) - 1);
                }
            }
        }
    }
    el.Tag(nullptr);
    return true;
}

// Whether the element is still part of the tree below `root`.
bool IsInTree(FrameworkElement const& element, FrameworkElement const& root) {
    for (DependencyObject node = element; node;
         node = Media::VisualTreeHelper::GetParent(node)) {
        if (node == root) return true;
    }
    return false;
}

int SweepModElements(DependencyObject const& node, int depth = 32) {
    if (!node || depth <= 0) return 0;
    int removed = 0;
    auto panel = node.try_as<Controls::Panel>();
    for (int i = Media::VisualTreeHelper::GetChildrenCount(node) - 1; i >= 0;
         --i) {
        auto child = Media::VisualTreeHelper::GetChild(node, i);
        if (auto fe = child.try_as<FrameworkElement>(); fe && panel) {
            auto name = fe.Name();
            if (std::wstring_view{name}.starts_with(MOD_PREFIX) &&
                RemoveFromPanel(panel, fe)) {
                removed++;
                continue;
            }
        }
        removed += SweepModElements(child, depth - 1);
    }
    return removed;
}

// ============================================================================
// Per-Taskbar XAML UI (Player Pill + Draggable Lyrics Pill + Flyout Popup)
// ============================================================================

// A drag on the lyrics pill. Moving only previews a line; the song seeks once,
// to the position that Release() returns.
struct LyricsDrag {
    bool pressed = false;
    bool moved = false;
    double startX = 0.0;
    double startY = 0.0;
    int startLine = 0;
    int targetLine = 0;
    std::wstring trackKey;
    std::vector<LyricLine> lines;  // The lyrics when the drag started.

    void Press(double x, double y, MediaState const& ms) {
        pressed = true;
        moved = false;
        startX = x;
        startY = y;
        startLine = ms.lyricsSynced
                        ? std::max(0, FindActiveLyricIndex(
                                          ms.lyrics, ComputeLivePositionSec(ms)))
                        : 0;
        targetLine = startLine;
        trackKey = ms.trackKey;
        lines = ms.lyricsSynced ? ms.lyrics : std::vector<LyricLine>{};
    }

    // Dragging right goes to earlier lines, dragging left to later ones.
    // Returns the text to preview when another line is reached.
    std::optional<std::wstring> Move(double x, double y, bool seekEnabled,
                                     int thresholdPx) {
        if (!pressed) return std::nullopt;
        const double dx = x - startX;
        if (std::abs(dx) >= 6.0 || std::abs(y - startY) >= 6.0) moved = true;
        if (!moved || !seekEnabled || lines.empty()) return std::nullopt;

        // Truncates towards zero, so nothing happens below the threshold.
        const int step = -(int)(dx / std::max(12, thresholdPx));
        const int target =
            std::clamp(startLine + step, 0, (int)lines.size() - 1);
        if (target == targetLine) return std::nullopt;
        targetLine = target;
        return (step < 0 ? L"◀ " : step > 0 ? L"▶ " : L"") +
               FormatSeconds(lines[target].timeSec) + L"  " +
               lines[target].text;
    }

    // Returns the position to seek to, if any. Dragging back to the start
    // line, or a track change meanwhile, leaves the song alone.
    std::optional<double> Release(std::wstring const& currentTrackKey) {
        if (!pressed) return std::nullopt;
        std::optional<double> seekTo;
        if (moved && targetLine != startLine && targetLine >= 0 &&
            targetLine < (int)lines.size() && lines[targetLine].timeSec >= 0.0 &&
            currentTrackKey == trackKey) {
            seekTo = lines[targetLine].timeSec;
        }
        Cancel();
        return seekTo;
    }

    void Cancel() {
        pressed = false;
        lines.clear();
    }
};

struct TaskbarUiInstance {
    HWND hWnd = nullptr;
    bool isSecondary = false;
    XamlRoot xamlRoot{nullptr};

    // Player Pill
    Controls::Border playerBorder{nullptr};
    Controls::Border artBorder{nullptr};
    Controls::Image artImage{nullptr};
    Controls::FontIcon artPlaceholder{nullptr};
    Controls::StackPanel infoStack{nullptr};
    Controls::TextBlock titleText{nullptr};
    Controls::TextBlock artistText{nullptr};
    Controls::Button seekBack10Btn{nullptr};
    Controls::Button prevBtn{nullptr};
    Controls::Button playPauseBtn{nullptr};
    Controls::FontIcon playPauseIcon{nullptr};
    Controls::Button nextBtn{nullptr};
    Controls::Button seekFwd10Btn{nullptr};

    // Lyrics Pill
    Controls::Border lyricsBorder{nullptr};
    Controls::TextBlock lyricsGlyph{nullptr};
    Controls::ScrollViewer lyricsClipScroll{nullptr};
    Controls::TextBlock lyricsText{nullptr};
    Media::TranslateTransform lyricsDragTransform{nullptr};
    Media::TranslateTransform lyricsMarqueeTransform{nullptr};
    Media::Animation::Storyboard marqueeStoryboard{nullptr};
    std::wstring lastMarqueeText;

    // Drag tracking state for lyrics seeking
    LyricsDrag drag;

    // Flyout Popups (separate: Lyrics-only popup vs Media Album Art & Info popup)
    enum class PopupKind { None, LyricsOnly, MediaInfo };
    Controls::Flyout flyout{nullptr};
    winrt::event_token flyoutClosedToken{};
    winrt::weak_ref<Controls::Border> popupCard;  // Of the last popup.
    bool flyoutOpen = false;
    PopupKind popupKind = PopupKind::None;
    Controls::Border popupArtBorder{nullptr};
    Controls::Image popupArtImage{nullptr};
    Controls::FontIcon popupArtPlaceholder{nullptr};
    Controls::TextBlock popupTitle{nullptr};
    Controls::TextBlock popupSubtitle{nullptr};
    Controls::TextBlock popupSwitchLabel{nullptr};
    Controls::StackPanel popupSwitchRow{nullptr};

    // Custom Seek Section (track + actively animating Samsung-style wave + circular thumb + times)
    Controls::Grid popupSeekHitArea{nullptr};
    Controls::Border popupFlatFill{nullptr};
    Controls::Grid popupWaveHost{nullptr};
    Shapes::Path popupWaveFill{nullptr};
    Media::TranslateTransform popupWaveShift{nullptr};
    Media::Animation::Storyboard popupWaveStoryboard{nullptr};
    bool popupWaveRunning = false;
    Media::RectangleGeometry popupWaveClip{nullptr};
    Shapes::Ellipse popupSeekThumb{nullptr};
    Controls::TextBlock popupPosText{nullptr};
    Controls::TextBlock popupDurText{nullptr};
    double popupSeekRatio = 0.0;
    double popupTrackWidth = 288.0;
    bool userSeekingSlider = false;
    std::wstring sliderTrackKey;

    Controls::FontIcon popupPlayPauseIcon{nullptr};
    Controls::ScrollViewer lyricsScroll{nullptr};
    Controls::StackPanel lyricsListPanel{nullptr};
    Controls::StackPanel mediaMainContent{nullptr};
    Controls::StackPanel queueSection{nullptr};
    Controls::StackPanel queueListPanel{nullptr};
    bool showingQueueView = false;
    uint64_t popupThumbVersion = 0;
    int highlightedLyricLine = -1;

    ULONGLONG builtTick = 0;
    DWORD rebuildDelayMs = 0;

    // Cached render state
    uint64_t lastMediaVersion = 0;
    uint64_t lastThumbVersion = 0;
    uint64_t lastRoutingVersion = 0;
    std::wstring lastTrackKey;
    size_t lastListsHash = 0;
    std::wstring lastLyricsSource;
    bool lastLyricsLoading = false;
    int lastActiveLyricIdx = -2;
    PlayerPlacement placedPlayerMode = PlayerPlacement::TrayLeft;
    LyricsPlacement placedLyricsMode = LyricsPlacement::TaskbarLeft;

    DispatcherTimer lyricTimer{nullptr};
    winrt::event_token lyricTickToken{};
    std::list<FrameworkElement::Loaded_revoker> loadedRevokers;
};

// Forgets a closed popup, including everything that was in it.
void ReleasePopup(TaskbarUiInstance& ui) {
    if (ui.popupWaveStoryboard) {
        try { ui.popupWaveStoryboard.Stop(); } catch (...) {}
    }
    ui.popupWaveStoryboard = nullptr;
    ui.popupWaveRunning = false;
    ui.flyout = nullptr;
    ui.flyoutOpen = false;
    ui.popupKind = TaskbarUiInstance::PopupKind::None;
    ui.popupArtBorder = nullptr;
    ui.popupArtImage = nullptr;
    ui.popupArtPlaceholder = nullptr;
    ui.popupTitle = nullptr;
    ui.popupSubtitle = nullptr;
    ui.popupSwitchLabel = nullptr;
    ui.popupSwitchRow = nullptr;
    ui.popupSeekHitArea = nullptr;
    ui.popupFlatFill = nullptr;
    ui.popupWaveHost = nullptr;
    ui.popupWaveFill = nullptr;
    ui.popupWaveShift = nullptr;
    ui.popupWaveClip = nullptr;
    ui.popupSeekThumb = nullptr;
    ui.popupPosText = nullptr;
    ui.popupDurText = nullptr;
    ui.popupPlayPauseIcon = nullptr;
    ui.lyricsScroll = nullptr;
    ui.lyricsListPanel = nullptr;
    ui.mediaMainContent = nullptr;
    ui.queueSection = nullptr;
    ui.queueListPanel = nullptr;
    ui.userSeekingSlider = false;
    ui.showingQueueView = false;
}

struct ThreadUiStorage {
    std::unordered_map<HWND, TaskbarUiInstance> instances;
    bool applyQueued = false;
};

[[clang::no_destroy]] thread_local std::optional<ThreadUiStorage> t_uiStorage;

ThreadUiStorage& GetThreadUiStorage() {
    if (!t_uiStorage.has_value()) t_uiStorage.emplace();
    return *t_uiStorage;
}

bool IsSystemDarkTheme() {
    DWORD val = 1, sz = sizeof(val);
    if (RegGetValueW(
            HKEY_CURRENT_USER,
            L"Software\\Microsoft\\Windows\\CurrentVersion\\Themes\\Personalize",
            L"SystemUsesLightTheme", RRF_RT_REG_DWORD, nullptr, &val,
            &sz) == ERROR_SUCCESS) {
        return val == 0;
    }
    return true;
}

winrt::Windows::UI::Color ThemeFg(uint8_t alpha = 255) {
    return IsSystemDarkTheme() ? winrt::Windows::UI::Color{alpha, 255, 255, 255}
                               : winrt::Windows::UI::Color{alpha, 20, 20, 20};
}

winrt::Windows::UI::Color ThemeHoverBg(uint8_t alpha = 24) {
    return IsSystemDarkTheme() ? winrt::Windows::UI::Color{alpha, 255, 255, 255}
                               : winrt::Windows::UI::Color{alpha, 0, 0, 0};
}

winrt::Windows::UI::Color GetAccentColor() {
    try {
        ViewManagement::UISettings ui;
        return ui.GetColorValue(ViewManagement::UIColorType::AccentLight2);
    } catch (...) {
        return {255, 96, 205, 255};
    }
}

Media::SolidColorBrush Brush(winrt::Windows::UI::Color c) {
    return Media::SolidColorBrush(c);
}

void ApplyPillRestBackground(Controls::Border const& border, BgStyle style) {
    if (!border) return;
    if (style == BgStyle::Pill) {
        border.Background(Brush(ThemeHoverBg(18)));
    } else {
        border.Background(Brush({0, 0, 0, 0}));
    }
}

Streams::IRandomAccessStream MakeBytesRasStream(
    std::vector<uint8_t> const& bytes) {
    Streams::IRandomAccessStream stream{nullptr};
    if (bytes.empty()) return stream;
    winrt::com_ptr<IStream> mem;
    mem.attach(SHCreateMemStream(bytes.data(), (UINT)bytes.size()));
    if (mem) {
        ::CreateRandomAccessStreamOverStream(
            mem.get(), BSOS_DEFAULT,
            winrt::guid_of<Streams::IRandomAccessStream>(),
            winrt::put_abi(stream));
    }
    return stream;
}

Media::Imaging::WriteableBitmap DecodeBytesWithWicToWriteableBitmap(
    std::vector<uint8_t> const& bytes,
    int maxDimPx) {
    if (bytes.empty()) return nullptr;
    try {
        winrt::com_ptr<IStream> mem;
        mem.attach(SHCreateMemStream(bytes.data(), (UINT)bytes.size()));
        if (!mem) return nullptr;

        winrt::com_ptr<IWICImagingFactory> factory;
        if (FAILED(CoCreateInstance(CLSID_WICImagingFactory, nullptr,
                                    CLSCTX_INPROC_SERVER,
                                    IID_PPV_ARGS(factory.put()))) ||
            !factory) {
            return nullptr;
        }
        winrt::com_ptr<IWICBitmapDecoder> decoder;
        if (FAILED(factory->CreateDecoderFromStream(
                mem.get(), nullptr, WICDecodeMetadataCacheOnDemand,
                decoder.put())) ||
            !decoder) {
            return nullptr;
        }
        winrt::com_ptr<IWICBitmapFrameDecode> frame;
        if (FAILED(decoder->GetFrame(0, frame.put())) || !frame) return nullptr;

        UINT srcW = 0, srcH = 0;
        if (FAILED(frame->GetSize(&srcW, &srcH)) || srcW == 0 || srcH == 0) {
            return nullptr;
        }
        UINT dstW = srcW, dstH = srcH;
        UINT maxDim = (maxDimPx > 0) ? (UINT)maxDimPx : 512U;
        if (srcW > maxDim || srcH > maxDim) {
            if (srcW >= srcH) {
                dstW = maxDim;
                dstH = std::max(1U, (UINT)((uint64_t)srcH * maxDim / srcW));
            } else {
                dstH = maxDim;
                dstW = std::max(1U, (UINT)((uint64_t)srcW * maxDim / srcH));
            }
        }
        winrt::com_ptr<IWICBitmapSource> source = frame;
        if (dstW != srcW || dstH != srcH) {
            winrt::com_ptr<IWICBitmapScaler> scaler;
            if (SUCCEEDED(factory->CreateBitmapScaler(scaler.put())) && scaler &&
                SUCCEEDED(scaler->Initialize(frame.get(), dstW, dstH,
                                             WICBitmapInterpolationModeFant))) {
                source = scaler;
            } else {
                dstW = srcW;
                dstH = srcH;
            }
        }
        winrt::com_ptr<IWICFormatConverter> converter;
        if (FAILED(factory->CreateFormatConverter(converter.put())) ||
            !converter ||
            FAILED(converter->Initialize(source.get(),
                                         GUID_WICPixelFormat32bppPBGRA,
                                         WICBitmapDitherTypeNone, nullptr, 0.0,
                                         WICBitmapPaletteTypeCustom))) {
            return nullptr;
        }
        Media::Imaging::WriteableBitmap wb((int32_t)dstW, (int32_t)dstH);
        auto pixelBuf = wb.PixelBuffer();
        winrt::com_ptr<::Windows::Storage::Streams::IBufferByteAccess> ba;
        byte* dstPtr = nullptr;
        if (FAILED(pixelBuf.as<IUnknown>()->QueryInterface(
                IID_PPV_ARGS(ba.put()))) ||
            !ba || FAILED(ba->Buffer(&dstPtr)) || !dstPtr) {
            return nullptr;
        }
        UINT stride = dstW * 4;
        UINT bufSize = stride * dstH;
        if (FAILED(converter->CopyPixels(nullptr, stride, bufSize, dstPtr))) {
            return nullptr;
        }
        pixelBuf.Length(bufSize);
        wb.Invalidate();
        return wb;
    } catch (...) {
        return nullptr;
    }
}

void ApplyImageBytesToImage(Controls::Image const& img,
                            std::vector<uint8_t> const& bytes,
                            Controls::FontIcon const& placeholder,
                            int decodeWidth = 64) {
    if (!img || !placeholder) return;
    auto resetToPlaceholder = [&]() {
        img.Source(nullptr);
        placeholder.Visibility(Visibility::Visible);
    };
    if (bytes.empty()) {
        resetToPlaceholder();
        return;
    }

    // Salyts Taskbar Fluent Media Player pattern:
    // BitmapImage -> img.Source(bmp) -> ImageFailed WIC WriteableBitmap fallback -> SetSourceAsync(BytesStream)
    try {
        auto rasStream = MakeBytesRasStream(bytes);
        if (rasStream) {
            Media::Imaging::BitmapImage bmp;
            if (decodeWidth > 0) bmp.DecodePixelHeight(decodeWidth);

            auto weakImg = winrt::make_weak(img);
            auto weakBmp = winrt::make_weak(bmp);
            auto weakPh = winrt::make_weak(placeholder);
            auto sharedBytes = std::make_shared<const std::vector<uint8_t>>(bytes);

            bmp.ImageOpened(Tracked([weakImg, bytesLen = bytes.size(), decodeWidth](
                                auto const&, RoutedEventArgs const&) {
                if (g_unloading.load(std::memory_order_acquire)) return;
                Wh_Log(L"Better Media Player: ImageOpened OK (%zu bytes, targetPx=%d)",
                       bytesLen, decodeWidth);
                if (auto im = weakImg.get()) {
                    try {
                        im.UpdateLayout();
                    } catch (...) {
                    }
                }
            }));

            bmp.ImageFailed(Tracked([weakImg, weakBmp, weakPh, sharedBytes, decodeWidth](
                                auto const&, ExceptionRoutedEventArgs const& e) {
                if (g_unloading.load(std::memory_order_acquire)) return;
                auto im = weakImg.get();
                auto failed = weakBmp.get();
                auto ph = weakPh.get();
                if (!im || !failed) return;
                auto cur = im.Source().try_as<Media::Imaging::BitmapImage>();
                if (!cur || cur != failed) return;

                Wh_Log(L"Better Media Player: BitmapImage failed (%s), trying WIC fallback (%zu bytes)",
                       e.ErrorMessage().c_str(), sharedBytes->size());
                if (auto wb = DecodeBytesWithWicToWriteableBitmap(*sharedBytes,
                                                                 decodeWidth)) {
                    im.Source(wb);
                    im.Visibility(Visibility::Visible);
                    if (ph) ph.Visibility(Visibility::Collapsed);
                } else {
                    im.Source(nullptr);
                    if (ph) ph.Visibility(Visibility::Visible);
                }
            }));

            img.Source(bmp);
            img.Visibility(Visibility::Visible);
            placeholder.Visibility(Visibility::Collapsed);
            bmp.SetSourceAsync(rasStream);
            return;
        }
        Wh_Log(L"Better Media Player: MakeBytesRasStream returned null (%zu bytes)",
               bytes.size());
    } catch (...) {
    }

    if (auto wb = DecodeBytesWithWicToWriteableBitmap(bytes, decodeWidth)) {
        img.Source(wb);
        img.Visibility(Visibility::Visible);
        placeholder.Visibility(Visibility::Collapsed);
        return;
    }
    Wh_Log(L"Better Media Player: Failed to decode album art (%zu bytes)",
           bytes.size());
    resetToPlaceholder();
}

Controls::Border BuildRoundedArtBox(double sizePx,
                                    double radiusPx,
                                    double glyphPx,
                                    winrt::Windows::UI::Color bgColor,
                                    winrt::Windows::UI::Color fgColor,
                                    Controls::Image& outImage,
                                    Controls::FontIcon& outPlaceholder) {
    Controls::Border artBorder;
    artBorder.Width(sizePx);
    artBorder.Height(sizePx);
    artBorder.CornerRadius({radiusPx, radiusPx, radiusPx, radiusPx});
    artBorder.Background(Brush(bgColor));

    Controls::Grid container;
    container.Width(sizePx);
    container.Height(sizePx);

    Controls::FontIcon placeholder;
    placeholder.FontFamily(
        Media::FontFamily(L"Segoe Fluent Icons, Segoe MDL2 Assets"));
    placeholder.Glyph(L"\uE8D6");
    placeholder.FontSize(glyphPx);
    placeholder.Foreground(Brush(fgColor));
    placeholder.HorizontalAlignment(HorizontalAlignment::Center);
    placeholder.VerticalAlignment(VerticalAlignment::Center);

    Controls::Image artImg;
    artImg.Width(sizePx);
    artImg.Height(sizePx);
    artImg.Stretch(Media::Stretch::UniformToFill);
    Media::RectangleGeometry artClip;
    artClip.Rect({0.0f, 0.0f, (float)sizePx, (float)sizePx});
    artImg.Clip(artClip);

    container.Children().Append(placeholder);
    container.Children().Append(artImg);
    artBorder.Child(container);

    outImage = artImg;
    outPlaceholder = placeholder;
    return artBorder;
}

Style MakeTransparentFlyoutStyle() {
    Style s(winrt::xaml_typename<Controls::FlyoutPresenter>());
    s.Setters().Append(Setter(
        Controls::Control::BackgroundProperty(),
        winrt::box_value(Brush({0, 0, 0, 0}))));
    s.Setters().Append(Setter(
        FrameworkElement::MarginProperty(),
        winrt::box_value(Thickness{0, 0, 0, 0})));
    s.Setters().Append(Setter(
        Controls::Control::PaddingProperty(),
        winrt::box_value(Thickness{0, 0, 0, 0})));
    s.Setters().Append(Setter(
        Controls::Control::BorderThicknessProperty(),
        winrt::box_value(Thickness{0, 0, 0, 0})));
    s.Setters().Append(Setter(
        Controls::Control::BorderBrushProperty(),
        winrt::box_value(Brush({0, 0, 0, 0}))));
    s.Setters().Append(Setter(
        FrameworkElement::MaxWidthProperty(),
        winrt::box_value(10000.0)));
    s.Setters().Append(Setter(
        FrameworkElement::MaxHeightProperty(),
        winrt::box_value(10000.0)));
    return s;
}

Media::Brush MakeBlurredWindowBackdropBrush() {
    try {
        Media::AcrylicBrush acrylic;
        acrylic.BackgroundSource(Media::AcrylicBackgroundSource::HostBackdrop);
        acrylic.TintColor({255, 20, 18, 18});
        acrylic.TintOpacity(0.68);
        acrylic.TintLuminosityOpacity(0.75);
        acrylic.FallbackColor({235, 18, 18, 20});
        return acrylic;
    } catch (...) {
        return Brush({235, 18, 18, 20});
    }
}

Media::PathGeometry BuildWavePathGeometry(double width, double centerY) {
    Media::PathGeometry geo;
    Media::PathFigure fig;
    fig.StartPoint({0.0, (float)centerY});
    fig.IsClosed(false);
    fig.IsFilled(false);

    // Smooth Samsung One UI sine-wave curve (wavelength 26px)
    constexpr double wavelength = 26.0;
    constexpr double amplitude = 2.8;
    constexpr double step = 2.5;
    for (double x = step; x <= width + 1.0; x += step) {
        double cx = std::min(x, width);
        double y = centerY + amplitude * std::sin((cx / wavelength) * 6.28318530718);
        Media::LineSegment seg;
        seg.Point({(float)cx, (float)y});
        fig.Segments().Append(seg);
    }
    geo.Figures().Append(fig);
    return geo;
}

void UpdateCustomSeekVisual(TaskbarUiInstance& ui,
                            double posSec,
                            double durSec,
                            bool isPlaying) {
    double ratio = (durSec > 0.0) ? std::clamp(posSec / durSec, 0.0, 1.0) : 0.0;
    ui.popupSeekRatio = ratio;
    double fillW = ratio * ui.popupTrackWidth;

    if (ui.popupWaveHost && ui.popupFlatFill && ui.popupWaveClip) {
        if (isPlaying && durSec > 0.0) {
            ui.popupWaveHost.Visibility(Visibility::Visible);
            ui.popupFlatFill.Visibility(Visibility::Collapsed);
            ui.popupWaveClip.Rect({0.0f, 0.0f, (float)fillW, 24.0f});
            if (ui.popupWaveStoryboard && !ui.popupWaveRunning) {
                try {
                    ui.popupWaveStoryboard.Begin();
                    ui.popupWaveRunning = true;
                } catch (...) {
                }
            }
        } else {
            if (ui.popupWaveStoryboard && ui.popupWaveRunning) {
                try { ui.popupWaveStoryboard.Stop(); } catch (...) {}
                ui.popupWaveRunning = false;
            }
            ui.popupWaveHost.Visibility(Visibility::Collapsed);
            ui.popupFlatFill.Visibility(Visibility::Visible);
            ui.popupFlatFill.Width(std::max(0.0, fillW));
        }
    }
    if (ui.popupSeekThumb) {
        double left = std::clamp(fillW - 6.0, 0.0, std::max(0.0, ui.popupTrackWidth - 12.0));
        ui.popupSeekThumb.Margin({left, 0, 0, 0});
    }
    if (ui.popupPosText) {
        ui.popupPosText.Text(FormatSeconds(posSec));
    }
    if (ui.popupDurText) {
        ui.popupDurText.Text(durSec > 0.0 ? FormatSeconds(durSec) : L"--:--");
    }
}

Controls::Button MakeIconButton(wchar_t const* glyph,
                                double size,
                                double fontSize,
                                bool forceWhite = false) {
    Controls::Button btn;
    btn.Width(size);
    btn.Height(size);
    btn.Padding({0, 0, 0, 0});
    btn.Margin({1, 0, 1, 0});
    btn.CornerRadius({5, 5, 5, 5});
    btn.Background(Brush({0, 0, 0, 0}));
    btn.BorderThickness({0, 0, 0, 0});
    btn.VerticalAlignment(VerticalAlignment::Center);

    Controls::FontIcon icon;
    icon.FontFamily(Media::FontFamily(L"Segoe Fluent Icons, Segoe MDL2 Assets"));
    icon.Glyph(glyph);
    icon.FontSize(fontSize);
    icon.Foreground(Brush(forceWhite ? winrt::Windows::UI::Color{240, 255, 255, 255}
                                     : ThemeFg(235)));
    btn.Content(icon);
    return btn;
}

void ShowLyricsOnlyFlyout(TaskbarUiInstance& ui,
                          FrameworkElement const& anchor);
void ShowMediaInfoFlyout(TaskbarUiInstance& ui,
                         FrameworkElement const& anchor);

void RefreshPopupUi(TaskbarUiInstance& ui,
                    MediaState const& st,
                    bool rebuildLists) {
    if (!ui.flyoutOpen || !ui.flyout) return;

    double pos = ComputeLivePositionSec(st);

    if (ui.popupKind == TaskbarUiInstance::PopupKind::LyricsOnly) {
        if (ui.popupSwitchRow && ui.popupSwitchLabel) {
            int total = (int)st.lyricCandidates.size();
            if (total > 0) {
                ui.popupSwitchRow.Visibility(Visibility::Visible);
                if (st.activeLyricCandidateIdx >= 0 &&
                    st.activeLyricCandidateIdx < total) {
                    auto const& c = st.lyricCandidates[st.activeLyricCandidateIdx];
                    std::wstring lbl = std::to_wstring(st.activeLyricCandidateIdx + 1) +
                                       L"/" + std::to_wstring(total);
                    if (c.converted) lbl += L" · converted";
                    if (!c.artistName.empty()) lbl += L" · " + c.artistName;
                    ui.popupSwitchLabel.Text(lbl);
                } else if (!st.lyrics.empty()) {
                    ui.popupSwitchLabel.Text(st.lyricsSource + L" (" +
                                             std::to_wstring(total) + L" more)");
                } else {
                    ui.popupSwitchLabel.Text(L"Off (" + std::to_wstring(total) +
                                             L" found)");
                }
            } else {
                ui.popupSwitchRow.Visibility(Visibility::Collapsed);
            }
        }

        if (rebuildLists && ui.lyricsListPanel) {
            ui.lyricsListPanel.Children().Clear();
            ui.highlightedLyricLine = -1;
            if (st.lyricsLoading) {
                Controls::TextBlock tb;
                tb.Text(L"Finding lyrics...");
                tb.FontSize(15);
                tb.Foreground(Brush({170, 255, 255, 255}));
                tb.Margin({8, 28, 8, 28});
                ui.lyricsListPanel.Children().Append(tb);
            } else if (st.lyrics.empty()) {
                Controls::TextBlock tb;
                tb.Text(st.lyricCandidates.empty()
                            ? L"No lyrics found for this track."
                            : L"No exact artist match — use ‹ › above to switch.");
                tb.FontSize(15);
                tb.TextWrapping(TextWrapping::Wrap);
                tb.Foreground(Brush({170, 255, 255, 255}));
                tb.Margin({8, 28, 8, 28});
                ui.lyricsListPanel.Children().Append(tb);
            } else {
                for (int i = 0; i < (int)st.lyrics.size(); i++) {
                    auto const& line = st.lyrics[i];
                    Controls::Button rowBtn;
                    rowBtn.HorizontalAlignment(HorizontalAlignment::Stretch);
                    rowBtn.HorizontalContentAlignment(HorizontalAlignment::Left);
                    rowBtn.Background(Brush({0, 0, 0, 0}));
                    rowBtn.BorderThickness({0, 0, 0, 0});
                    rowBtn.Padding({8, 7, 8, 7});
                    rowBtn.Margin({0, 1, 0, 1});
                    rowBtn.CornerRadius({8, 8, 8, 8});

                    Controls::TextBlock textTb;
                    textTb.Text(line.text);
                    textTb.FontSize(15.5);
                    textTb.FontWeight(winrt::Windows::UI::Text::FontWeights::Medium());
                    textTb.TextWrapping(TextWrapping::Wrap);
                    textTb.Foreground(Brush({140, 255, 255, 255}));
                    rowBtn.Content(textTb);

                    double targetSec = line.timeSec;
                    rowBtn.Click(Tracked([targetSec](auto const&, auto const&) {
                        if (targetSec >= 0.0) {
                            SendPlayerSeekSeconds(targetSec);
                        }
                    }));
                    ui.lyricsListPanel.Children().Append(rowBtn);
                }
            }
        }

        int activeIdx = st.lyricsSynced ? FindActiveLyricIndex(st.lyrics, pos) : -1;
        if (ui.lyricsListPanel && activeIdx != ui.highlightedLyricLine &&
            activeIdx >= 0 &&
            activeIdx < (int)ui.lyricsListPanel.Children().Size()) {
            auto normalFg = Brush({140, 255, 255, 255});
            auto activeFg = Brush({255, 255, 255, 255});
            auto setRowActive = [&](int idx, bool active) {
                if (idx < 0 || idx >= (int)ui.lyricsListPanel.Children().Size())
                    return;
                auto btn = ui.lyricsListPanel.Children()
                               .GetAt(idx)
                               .try_as<Controls::Button>();
                if (!btn) return;
                if (auto tb = btn.Content().try_as<Controls::TextBlock>()) {
                    tb.Foreground(active ? activeFg : normalFg);
                    tb.FontSize(active ? 16.5 : 15.5);
                    tb.FontWeight(active
                                      ? winrt::Windows::UI::Text::FontWeights::Bold()
                                      : winrt::Windows::UI::Text::FontWeights::Medium());
                }
            };

            setRowActive(ui.highlightedLyricLine, false);
            setRowActive(activeIdx, true);

            if (auto btn = ui.lyricsListPanel.Children()
                               .GetAt(activeIdx)
                               .try_as<Controls::Button>();
                btn && ui.lyricsScroll) {
                try {
                    auto pt = btn.TransformToVisual(ui.lyricsListPanel)
                                  .TransformPoint({0, 0});
                    double targetY = std::max(0.0, pt.Y - 140.0);
                    ui.lyricsScroll.ChangeView(nullptr, targetY, nullptr, false);
                } catch (...) {
                }
            }
            ui.highlightedLyricLine = activeIdx;
        }
        return;
    }

    // Media Overview Popup (Black Card + Large Album Art + Title/Artist + Wavy Seek + Controls)
    if (ui.popupTitle) {
        ui.popupTitle.Text(st.title.empty() ? L"No media playing" : st.title);
    }
    if (ui.popupSubtitle) {
        ui.popupSubtitle.Text(st.artist.empty() ? st.sourceLabel : st.artist);
    }
    if (ui.popupThumbVersion != st.thumbnailVersion) {
        ui.popupThumbVersion = st.thumbnailVersion;
        Wh_Log(L"Better Media Player: Popup applying art bytes=%zu tv=%llu",
               st.thumbnailBytes.size(),
               (unsigned long long)st.thumbnailVersion);
        ApplyImageBytesToImage(ui.popupArtImage, st.thumbnailBytes,
                               ui.popupArtPlaceholder, 320);
    }
    if (ui.popupPlayPauseIcon) {
        ui.popupPlayPauseIcon.Glyph(st.isPlaying ? L"\uE769" : L"\uE768");
    }
    if (!ui.userSeekingSlider) {
        UpdateCustomSeekVisual(ui, pos, st.durationSec, st.isPlaying);
    }

    if (rebuildLists && ui.queueListPanel) {
        ui.queueListPanel.Children().Clear();
        if (st.queue.empty()) {
            Controls::TextBlock emptyTb;
            emptyTb.Text(L"No queue available for this player.");
            emptyTb.FontSize(12);
            emptyTb.Foreground(Brush({150, 255, 255, 255}));
            emptyTb.Margin({8, 12, 8, 12});
            ui.queueListPanel.Children().Append(emptyTb);
        } else {
            auto accent = GetAccentColor();
            for (auto const& qi : st.queue) {
                Controls::Button qBtn;
                qBtn.HorizontalAlignment(HorizontalAlignment::Stretch);
                qBtn.HorizontalContentAlignment(HorizontalAlignment::Stretch);
                qBtn.Padding({8, 6, 8, 6});
                qBtn.CornerRadius({6, 6, 6, 6});
                qBtn.BorderThickness({0, 0, 0, 0});
                qBtn.Background(Brush(qi.isCurrent ? winrt::Windows::UI::Color{28, 255, 255, 255}
                                                   : winrt::Windows::UI::Color{0, 0, 0, 0}));

                Controls::Grid g;
                Controls::ColumnDefinition c1, c2;
                c1.Width({1.0, GridUnitType::Star});
                c2.Width({1.0, GridUnitType::Auto});
                g.ColumnDefinitions().Append(c1);
                g.ColumnDefinitions().Append(c2);

                Controls::StackPanel sp;
                Controls::TextBlock t1;
                t1.Text((qi.isCurrent ? L"▶ " : L"") + qi.title);
                t1.FontSize(12.5);
                t1.TextTrimming(TextTrimming::CharacterEllipsis);
                t1.Foreground(Brush(qi.isCurrent ? accent : winrt::Windows::UI::Color{245, 255, 255, 255}));
                if (qi.isCurrent) {
                    t1.FontWeight(winrt::Windows::UI::Text::FontWeights::SemiBold());
                }
                sp.Children().Append(t1);
                if (!qi.artist.empty()) {
                    Controls::TextBlock t2;
                    t2.Text(qi.artist);
                    t2.FontSize(11);
                    t2.TextTrimming(TextTrimming::CharacterEllipsis);
                    t2.Foreground(Brush({155, 255, 255, 255}));
                    sp.Children().Append(t2);
                }
                Controls::Grid::SetColumn(sp, 0);
                g.Children().Append(sp);

                if (!qi.durationText.empty()) {
                    Controls::TextBlock dTb;
                    dTb.Text(qi.durationText);
                    dTb.FontSize(11);
                    dTb.Foreground(Brush({145, 255, 255, 255}));
                    dTb.VerticalAlignment(VerticalAlignment::Center);
                    dTb.Margin({8, 0, 0, 0});
                    Controls::Grid::SetColumn(dTb, 1);
                    g.Children().Append(dTb);
                }

                qBtn.Content(g);
                qBtn.Click(Tracked([qi](auto const&, auto const&) {
                    SendQueueItemActivate(qi);
                }));
                ui.queueListPanel.Children().Append(qBtn);
            }
        }
    }
}

void ShowLyricsOnlyFlyout(TaskbarUiInstance& ui,
                          FrameworkElement const& anchor) {
    if (!anchor || g_unloading.load()) return;
    bool sameOpen = (ui.flyout && ui.flyoutOpen &&
                     ui.popupKind == TaskbarUiInstance::PopupKind::LyricsOnly);
    if (ui.flyout && ui.flyoutOpen) {
        try { ui.flyout.Hide(); } catch (...) {}
        if (sameOpen) return;
    }

    Controls::Flyout flyout;
    try {
        flyout.ShouldConstrainToRootBounds(false);
        flyout.Placement(Controls::Primitives::FlyoutPlacementMode::Top);
        flyout.FlyoutPresenterStyle(MakeTransparentFlyoutStyle());
    } catch (...) {
    }

    Controls::Border card;
    card.Width(350);
    card.MaxHeight(490);
    card.CornerRadius({14, 14, 14, 14});
    card.BorderThickness({1, 1, 1, 1});
    card.BorderBrush(Brush({38, 255, 255, 255}));
    card.Background(MakeBlurredWindowBackdropBrush());

    Controls::Grid root;
    Controls::RowDefinition rHandle, rHeader, rDiv, rBody;
    rHandle.Height({1.0, GridUnitType::Auto});
    rHeader.Height({1.0, GridUnitType::Auto});
    rDiv.Height({1.0, GridUnitType::Auto});
    rBody.Height({1.0, GridUnitType::Star});
    root.RowDefinitions().Append(rHandle);
    root.RowDefinitions().Append(rHeader);
    root.RowDefinitions().Append(rDiv);
    root.RowDefinitions().Append(rBody);

    // Top grab pill
    Controls::Border pill;
    pill.Width(34);
    pill.Height(4);
    pill.CornerRadius({2, 2, 2, 2});
    pill.Background(Brush({85, 255, 255, 255}));
    pill.HorizontalAlignment(HorizontalAlignment::Center);
    pill.Margin({0, 8, 0, 2});
    Controls::Grid::SetRow(pill, 0);
    root.Children().Append(pill);

    // Header: "Lyrics" on left, switcher + Close X on right
    Controls::Grid hdr;
    hdr.Margin({16, 4, 10, 10});
    Controls::ColumnDefinition hc0, hc1, hc2;
    hc0.Width({1.0, GridUnitType::Auto});
    hc1.Width({1.0, GridUnitType::Star});
    hc2.Width({1.0, GridUnitType::Auto});
    hdr.ColumnDefinitions().Append(hc0);
    hdr.ColumnDefinitions().Append(hc1);
    hdr.ColumnDefinitions().Append(hc2);

    Controls::TextBlock titleTb;
    titleTb.Text(L"Lyrics");
    titleTb.FontSize(15);
    titleTb.FontWeight(winrt::Windows::UI::Text::FontWeights::SemiBold());
    titleTb.Foreground(Brush({245, 255, 255, 255}));
    titleTb.VerticalAlignment(VerticalAlignment::Center);
    Controls::Grid::SetColumn(titleTb, 0);

    // Candidate switcher ("‹ 1/5 ›") centered/right when wrong lyrics or alternatives exist
    Controls::StackPanel switchRow;
    switchRow.Orientation(Controls::Orientation::Horizontal);
    switchRow.HorizontalAlignment(HorizontalAlignment::Right);
    switchRow.VerticalAlignment(VerticalAlignment::Center);
    switchRow.Margin({8, 0, 6, 0});

    auto prevCandBtn = MakeIconButton(L"\uE76B", 24, 10, true);
    Controls::TextBlock switchLbl;
    switchLbl.FontSize(11);
    switchLbl.Foreground(Brush({175, 255, 255, 255}));
    switchLbl.VerticalAlignment(VerticalAlignment::Center);
    switchLbl.MaxWidth(145);
    switchLbl.TextTrimming(TextTrimming::CharacterEllipsis);
    switchLbl.Margin({2, 0, 2, 0});
    auto nextCandBtn = MakeIconButton(L"\uE76C", 24, 10, true);

    prevCandBtn.Click(Tracked([](auto const&, auto const&) {
        auto ms = GetMediaStateSnapshot();
        SelectLyricsCandidate(ms.activeLyricCandidateIdx - 1);
        NotifyAllTaskbars();
    }));
    nextCandBtn.Click(Tracked([](auto const&, auto const&) {
        auto ms = GetMediaStateSnapshot();
        SelectLyricsCandidate(ms.activeLyricCandidateIdx + 1);
        NotifyAllTaskbars();
    }));

    switchRow.Children().Append(prevCandBtn);
    switchRow.Children().Append(switchLbl);
    switchRow.Children().Append(nextCandBtn);
    Controls::Grid::SetColumn(switchRow, 1);

    auto closeBtn = MakeIconButton(L"\uE8BB", 28, 12, true);
    HWND hWndKey = ui.hWnd;
    closeBtn.Click(Tracked([hWndKey](auto const&, auto const&) {
        auto& st = GetThreadUiStorage();
        if (auto it = st.instances.find(hWndKey); it != st.instances.end()) {
            if (it->second.flyout) {
                try { it->second.flyout.Hide(); } catch (...) {}
            }
        }
    }));
    Controls::Grid::SetColumn(closeBtn, 2);

    hdr.Children().Append(titleTb);
    hdr.Children().Append(switchRow);
    hdr.Children().Append(closeBtn);
    Controls::Grid::SetRow(hdr, 1);
    root.Children().Append(hdr);

    // Subtle divider
    Controls::Border divider;
    divider.Height(1);
    divider.Background(Brush({26, 255, 255, 255}));
    Controls::Grid::SetRow(divider, 2);
    root.Children().Append(divider);

    // Lyrics list
    Controls::ScrollViewer lyrScroll;
    lyrScroll.MaxHeight(410);
    lyrScroll.Padding({12, 10, 12, 16});
    Controls::StackPanel lyrPanel;
    lyrScroll.Content(lyrPanel);
    Controls::Grid::SetRow(lyrScroll, 3);
    root.Children().Append(lyrScroll);

    card.Child(root);
    flyout.Content(card);
    ui.flyoutClosedToken = flyout.Closed(Tracked([hWndKey](auto const& sender, auto const&) {
        auto& st = GetThreadUiStorage();
        if (auto it = st.instances.find(hWndKey); it != st.instances.end()) {
            // This may arrive after another popup has already been opened.
            if (it->second.flyout &&
                it->second.flyout != sender.template try_as<Controls::Flyout>()) {
                return;
            }
            ReleasePopup(it->second);
        }
    }));

    ui.flyout = flyout;
    ui.popupCard = card;
    ui.flyoutOpen = true;
    ui.popupKind = TaskbarUiInstance::PopupKind::LyricsOnly;
    ui.popupArtBorder = nullptr;
    ui.popupArtImage = nullptr;
    ui.popupArtPlaceholder = nullptr;
    ui.popupTitle = nullptr;
    ui.popupSubtitle = nullptr;
    ui.popupSwitchLabel = switchLbl;
    ui.popupSwitchRow = switchRow;
    ui.popupSeekHitArea = nullptr;
    ui.popupFlatFill = nullptr;
    ui.popupWaveHost = nullptr;
    ui.popupWaveFill = nullptr;
    ui.popupWaveShift = nullptr;
    if (ui.popupWaveStoryboard) {
        try { ui.popupWaveStoryboard.Stop(); } catch (...) {}
        ui.popupWaveStoryboard = nullptr;
    }
    ui.popupWaveRunning = false;
    ui.popupWaveClip = nullptr;
    ui.popupSeekThumb = nullptr;
    ui.popupPosText = nullptr;
    ui.popupDurText = nullptr;
    ui.popupPlayPauseIcon = nullptr;
    ui.lyricsScroll = lyrScroll;
    ui.lyricsListPanel = lyrPanel;
    ui.mediaMainContent = nullptr;
    ui.queueSection = nullptr;
    ui.queueListPanel = nullptr;

    RefreshPopupUi(ui, GetMediaStateSnapshot(), true);
    try {
        flyout.ShowAt(anchor);
    } catch (...) {
        ReleasePopup(ui);
    }
}

void ShowMediaInfoFlyout(TaskbarUiInstance& ui,
                         FrameworkElement const& anchor) {
    if (!anchor || g_unloading.load()) return;
    bool sameOpen = (ui.flyout && ui.flyoutOpen &&
                     ui.popupKind == TaskbarUiInstance::PopupKind::MediaInfo);
    if (ui.flyout && ui.flyoutOpen) {
        try { ui.flyout.Hide(); } catch (...) {}
        if (sameOpen) return;
    }

    Controls::Flyout flyout;
    try {
        flyout.ShouldConstrainToRootBounds(false);
        flyout.Placement(Controls::Primitives::FlyoutPlacementMode::Top);
        flyout.FlyoutPresenterStyle(MakeTransparentFlyoutStyle());
    } catch (...) {
    }

    // Black card matching reference Media Overview screenshot
    Controls::Border card;
    card.Width(320);
    card.CornerRadius({14, 14, 14, 14});
    card.BorderThickness({1, 1, 1, 1});
    card.BorderBrush(Brush({32, 255, 255, 255}));
    card.Background(Brush({255, 14, 14, 16}));
    card.Padding({14, 14, 14, 16});

    Controls::StackPanel root;

    // 1. Main Media Overview View
    Controls::StackPanel mainView;

    // Large Square Rounded Album Art
    Controls::Image artImage{nullptr};
    Controls::FontIcon artPlaceholder{nullptr};
    Controls::Border artBorder = BuildRoundedArtBox(
        290.0, 10.0, 64.0, {255, 28, 28, 32}, {150, 255, 255, 255}, artImage,
        artPlaceholder);
    artBorder.Margin({0, 0, 0, 14});
    mainView.Children().Append(artBorder);

    // Title + Queue Chevron (`>`) + Artist
    Controls::Grid titleRow;
    Controls::ColumnDefinition tc0, tc1;
    tc0.Width({1.0, GridUnitType::Star});
    tc1.Width({1.0, GridUnitType::Auto});
    titleRow.ColumnDefinitions().Append(tc0);
    titleRow.ColumnDefinitions().Append(tc1);

    Controls::TextBlock pTitle;
    pTitle.FontSize(15.5);
    pTitle.FontWeight(winrt::Windows::UI::Text::FontWeights::Bold());
    pTitle.Foreground(Brush({255, 255, 255, 255}));
    pTitle.TextTrimming(TextTrimming::CharacterEllipsis);
    Controls::Grid::SetColumn(pTitle, 0);

    auto queueToggleBtn = MakeIconButton(L"\uE76C", 26, 12, true);
    queueToggleBtn.Margin({6, 0, 0, 0});
    Controls::ToolTip qTip;
    qTip.Content(winrt::box_value(L"View Up Next Queue"));
    Controls::ToolTipService::SetToolTip(queueToggleBtn, qTip);
    Controls::Grid::SetColumn(queueToggleBtn, 1);

    titleRow.Children().Append(pTitle);
    titleRow.Children().Append(queueToggleBtn);
    mainView.Children().Append(titleRow);

    Controls::TextBlock pSub;
    pSub.FontSize(12.5);
    pSub.Foreground(Brush({175, 255, 255, 255}));
    pSub.Margin({0, 2, 0, 12});
    pSub.TextTrimming(TextTrimming::CharacterEllipsis);
    mainView.Children().Append(pSub);

    // Custom Seek Section (Wavy active line + dot thumb + timestamps below)
    constexpr double kTrackW = 290.0;
    ui.popupTrackWidth = kTrackW;

    Controls::Grid seekHit;
    seekHit.Width(kTrackW);
    seekHit.Height(24);
    seekHit.Background(Brush({0, 0, 0, 0}));

    Controls::Border bgTrack;
    bgTrack.Height(4);
    bgTrack.CornerRadius({2, 2, 2, 2});
    bgTrack.Background(Brush({55, 255, 255, 255}));
    bgTrack.VerticalAlignment(VerticalAlignment::Center);

    Controls::Border flatFill;
    flatFill.Height(4);
    flatFill.Width(0);
    flatFill.CornerRadius({2, 2, 2, 2});
    flatFill.HorizontalAlignment(HorizontalAlignment::Left);
    flatFill.VerticalAlignment(VerticalAlignment::Center);
    flatFill.Background(Brush({255, 245, 224, 200}));

    Controls::Grid waveHost;
    waveHost.Width(kTrackW);
    waveHost.Height(24);
    waveHost.HorizontalAlignment(HorizontalAlignment::Left);
    waveHost.VerticalAlignment(VerticalAlignment::Center);
    Media::RectangleGeometry waveClip;
    waveClip.Rect({0.0f, 0.0f, 0.0f, 24.0f});
    waveHost.Clip(waveClip);

    Shapes::Path waveFill;
    waveFill.Width(kTrackW + 26.0);
    waveFill.Height(24);
    waveFill.HorizontalAlignment(HorizontalAlignment::Left);
    waveFill.Data(BuildWavePathGeometry(kTrackW + 26.0, 12.0));
    waveFill.Stroke(Brush({255, 245, 224, 200}));
    waveFill.StrokeThickness(3.5);
    waveFill.StrokeStartLineCap(Media::PenLineCap::Round);
    waveFill.StrokeEndLineCap(Media::PenLineCap::Round);

    Media::TranslateTransform waveShift;
    waveFill.RenderTransform(waveShift);
    waveHost.Children().Append(waveFill);

    Media::Animation::DoubleAnimation waveAnim;
    waveAnim.From(0.0);
    waveAnim.To(-26.0);
    waveAnim.Duration(DurationHelper::FromTimeSpan(std::chrono::milliseconds(850)));
    waveAnim.RepeatBehavior(Media::Animation::RepeatBehaviorHelper::Forever());
    Media::Animation::Storyboard waveSb;
    Media::Animation::Storyboard::SetTarget(waveAnim, waveShift);
    Media::Animation::Storyboard::SetTargetProperty(waveAnim, L"X");
    waveSb.Children().Append(waveAnim);

    Shapes::Ellipse thumb;
    thumb.Width(12);
    thumb.Height(12);
    thumb.Fill(Brush({255, 245, 224, 200}));
    thumb.HorizontalAlignment(HorizontalAlignment::Left);
    thumb.VerticalAlignment(VerticalAlignment::Center);

    seekHit.Children().Append(bgTrack);
    seekHit.Children().Append(flatFill);
    seekHit.Children().Append(waveHost);
    seekHit.Children().Append(thumb);
    mainView.Children().Append(seekHit);

    // Time Row below seek bar
    Controls::Grid timeRow;
    timeRow.Margin({0, 2, 0, 10});
    Controls::TextBlock posTb;
    posTb.FontSize(11);
    posTb.Foreground(Brush({160, 255, 255, 255}));
    posTb.HorizontalAlignment(HorizontalAlignment::Left);
    Controls::TextBlock durTb;
    durTb.FontSize(11);
    durTb.Foreground(Brush({160, 255, 255, 255}));
    durTb.HorizontalAlignment(HorizontalAlignment::Right);
    timeRow.Children().Append(posTb);
    timeRow.Children().Append(durTb);
    mainView.Children().Append(timeRow);

    HWND hWndKey = ui.hWnd;
    auto updateDragFromPoint = [hWndKey](winrt::Windows::Foundation::Point pt) {
        auto& st = GetThreadUiStorage();
        auto it = st.instances.find(hWndKey);
        if (it == st.instances.end()) return;
        auto& inst = it->second;
        auto ms = GetMediaStateSnapshot();
        double ratio = std::clamp(pt.X / inst.popupTrackWidth, 0.0, 1.0);
        double targetSec = ms.durationSec > 0.0 ? ratio * ms.durationSec : 0.0;
        UpdateCustomSeekVisual(inst, targetSec, ms.durationSec, ms.isPlaying);
    };

    seekHit.PointerPressed(Tracked([hWndKey, updateDragFromPoint](
                               winrt::Windows::Foundation::IInspectable const& sender,
                               Input::PointerRoutedEventArgs const& e) {
        auto& st = GetThreadUiStorage();
        auto it = st.instances.find(hWndKey);
        if (it == st.instances.end()) return;
        auto ms = GetMediaStateSnapshot();
        if (ms.durationSec <= 0.0 || !ms.canSeek) return;
        if (auto g = sender.try_as<Controls::Grid>()) {
            if (!e.GetCurrentPoint(g).Properties().IsLeftButtonPressed()) return;
            it->second.userSeekingSlider = true;
            it->second.sliderTrackKey = ms.trackKey;
            g.CapturePointer(e.Pointer());
            updateDragFromPoint(e.GetCurrentPoint(g).Position());
            e.Handled(true);
        }
    }));
    seekHit.PointerMoved(Tracked([hWndKey, updateDragFromPoint](
                             winrt::Windows::Foundation::IInspectable const& sender,
                             Input::PointerRoutedEventArgs const& e) {
        auto& st = GetThreadUiStorage();
        auto it = st.instances.find(hWndKey);
        if (it == st.instances.end() || !it->second.userSeekingSlider) return;
        if (auto g = sender.try_as<Controls::Grid>()) {
            updateDragFromPoint(e.GetCurrentPoint(g).Position());
            e.Handled(true);
        }
    }));
    auto finishSeek = [hWndKey, updateDragFromPoint](
                          winrt::Windows::Foundation::IInspectable const& sender,
                          Input::PointerRoutedEventArgs const& e) {
        auto& st = GetThreadUiStorage();
        auto it = st.instances.find(hWndKey);
        if (it == st.instances.end() || !it->second.userSeekingSlider) return;
        it->second.userSeekingSlider = false;
        if (auto g = sender.try_as<Controls::Grid>()) {
            try { g.ReleasePointerCapture(e.Pointer()); } catch (...) {}
            updateDragFromPoint(e.GetCurrentPoint(g).Position());
        }
        auto ms = GetMediaStateSnapshot();
        if (ms.durationSec > 0.0 && ms.trackKey == it->second.sliderTrackKey) {
            SendPlayerSeekSeconds(it->second.popupSeekRatio * ms.durationSec);
        }
        e.Handled(true);
    };
    // Taken away without a release: no seek, and the bar follows the song again.
    auto cancelSeek = [hWndKey](auto const&, auto const&) {
        auto& st = GetThreadUiStorage();
        auto it = st.instances.find(hWndKey);
        if (it != st.instances.end()) it->second.userSeekingSlider = false;
    };
    seekHit.PointerReleased(Tracked(finishSeek));
    seekHit.PointerCanceled(Tracked(cancelSeek));
    seekHit.PointerCaptureLost(Tracked(cancelSeek));

    // Transport Controls Row: -10s + Prev + Big White Circle Play/Pause + Next + +10s
    Controls::StackPanel ctrlRow;
    ctrlRow.Orientation(Controls::Orientation::Horizontal);
    ctrlRow.HorizontalAlignment(HorizontalAlignment::Center);
    ctrlRow.Margin({0, 2, 0, 2});

    auto pBack10 = MakeIconButton(L"\uED3C", 38, 17, true);
    pBack10.Margin({0, 0, 8, 0});
    Controls::ToolTip back10Tip;
    back10Tip.Content(winrt::box_value(L"-10 seconds"));
    Controls::ToolTipService::SetToolTip(pBack10, back10Tip);

    auto pPrev = MakeIconButton(L"\uE892", 42, 18, true);
    pPrev.Margin({0, 0, 12, 0});

    Controls::Button pPlay;
    pPlay.Width(52);
    pPlay.Height(52);
    pPlay.CornerRadius({26, 26, 26, 26});
    pPlay.Background(Brush({255, 255, 255, 255}));
    pPlay.BorderThickness({0, 0, 0, 0});
    pPlay.Padding({0, 0, 0, 0});
    Controls::FontIcon playGlyph;
    playGlyph.FontFamily(
        Media::FontFamily(L"Segoe Fluent Icons, Segoe MDL2 Assets"));
    playGlyph.Glyph(L"\uE768");
    playGlyph.FontSize(20);
    playGlyph.Foreground(Brush({255, 16, 16, 18}));
    pPlay.Content(playGlyph);

    auto pNext = MakeIconButton(L"\uE893", 42, 18, true);
    pNext.Margin({12, 0, 0, 0});

    auto pFwd10 = MakeIconButton(L"\uED3D", 38, 17, true);
    pFwd10.Margin({8, 0, 0, 0});
    Controls::ToolTip fwd10Tip;
    fwd10Tip.Content(winrt::box_value(L"+10 seconds"));
    Controls::ToolTipService::SetToolTip(pFwd10, fwd10Tip);

    pBack10.Click(Tracked([](auto const&, auto const&) { SendPlayerSeekDelta(-10.0); }));
    pPrev.Click(Tracked([](auto const&, auto const&) { SendPlayerPrev(); }));
    pPlay.Click(Tracked([](auto const&, auto const&) { SendPlayerPlayPause(); }));
    pNext.Click(Tracked([](auto const&, auto const&) { SendPlayerNext(); }));
    pFwd10.Click(Tracked([](auto const&, auto const&) { SendPlayerSeekDelta(10.0); }));

    ctrlRow.Children().Append(pBack10);
    ctrlRow.Children().Append(pPrev);
    ctrlRow.Children().Append(pPlay);
    ctrlRow.Children().Append(pNext);
    ctrlRow.Children().Append(pFwd10);
    mainView.Children().Append(ctrlRow);

    // 2. Inline Queue View (toggled by `>` chevron next to title)
    Controls::StackPanel qSection;
    qSection.Visibility(Visibility::Collapsed);

    Controls::Grid qTop;
    qTop.Margin({0, 0, 0, 8});
    auto qBackBtn = MakeIconButton(L"\uE76B", 28, 12, true);
    qBackBtn.HorizontalAlignment(HorizontalAlignment::Left);
    Controls::TextBlock qHeader;
    qHeader.Text(L"Up Next");
    qHeader.FontSize(14);
    qHeader.FontWeight(winrt::Windows::UI::Text::FontWeights::SemiBold());
    qHeader.Foreground(Brush({255, 255, 255, 255}));
    qHeader.VerticalAlignment(VerticalAlignment::Center);
    qHeader.Margin({34, 0, 0, 0});
    qTop.Children().Append(qBackBtn);
    qTop.Children().Append(qHeader);

    Controls::ScrollViewer qScroll;
    qScroll.Height(360);
    Controls::StackPanel qPanel;
    qScroll.Content(qPanel);
    qSection.Children().Append(qTop);
    qSection.Children().Append(qScroll);

    queueToggleBtn.Click(Tracked([hWndKey](auto const&, auto const&) {
        auto& st = GetThreadUiStorage();
        if (auto it = st.instances.find(hWndKey); it != st.instances.end()) {
            it->second.showingQueueView = true;
            if (it->second.mediaMainContent)
                it->second.mediaMainContent.Visibility(Visibility::Collapsed);
            if (it->second.queueSection)
                it->second.queueSection.Visibility(Visibility::Visible);
        }
    }));
    qBackBtn.Click(Tracked([hWndKey](auto const&, auto const&) {
        auto& st = GetThreadUiStorage();
        if (auto it = st.instances.find(hWndKey); it != st.instances.end()) {
            it->second.showingQueueView = false;
            if (it->second.queueSection)
                it->second.queueSection.Visibility(Visibility::Collapsed);
            if (it->second.mediaMainContent)
                it->second.mediaMainContent.Visibility(Visibility::Visible);
        }
    }));

    root.Children().Append(mainView);
    root.Children().Append(qSection);
    card.Child(root);

    flyout.Content(card);
    ui.flyoutClosedToken = flyout.Closed(Tracked([hWndKey](auto const& sender, auto const&) {
        auto& st = GetThreadUiStorage();
        if (auto it = st.instances.find(hWndKey); it != st.instances.end()) {
            // This may arrive after another popup has already been opened.
            if (it->second.flyout &&
                it->second.flyout != sender.template try_as<Controls::Flyout>()) {
                return;
            }
            ReleasePopup(it->second);
        }
    }));

    ui.flyout = flyout;
    ui.popupCard = card;
    ui.flyoutOpen = true;
    ui.popupKind = TaskbarUiInstance::PopupKind::MediaInfo;
    ui.showingQueueView = false;
    ui.popupArtBorder = artBorder;
    ui.popupArtImage = artImage;
    ui.popupArtPlaceholder = artPlaceholder;
    ui.popupTitle = pTitle;
    ui.popupSubtitle = pSub;
    ui.popupSwitchLabel = nullptr;
    ui.popupSwitchRow = nullptr;
    ui.popupSeekHitArea = seekHit;
    ui.popupFlatFill = flatFill;
    ui.popupWaveHost = waveHost;
    ui.popupWaveFill = waveFill;
    ui.popupWaveShift = waveShift;
    ui.popupWaveStoryboard = waveSb;
    ui.popupWaveRunning = false;
    ui.popupWaveClip = waveClip;
    ui.popupSeekThumb = thumb;
    ui.popupPosText = posTb;
    ui.popupDurText = durTb;
    ui.popupPlayPauseIcon = playGlyph;
    ui.lyricsScroll = nullptr;
    ui.lyricsListPanel = nullptr;
    ui.mediaMainContent = mainView;
    ui.queueSection = qSection;
    ui.queueListPanel = qPanel;
    ui.popupThumbVersion = 0;

    RefreshPopupUi(ui, GetMediaStateSnapshot(), true);
    try {
        flyout.ShowAt(anchor);
    } catch (...) {
        ReleasePopup(ui);
    }
}

void BuildPlayerWidget(TaskbarUiInstance& ui, Settings const& s) {
    Controls::Border border;
    border.Name(PLAYER_GRID_NAME);
    border.CornerRadius({6, 6, 6, 6});
    border.Padding({6, 2, 4, 2});
    border.Margin({4, 4, 4, 4});
    border.MaxWidth((double)std::clamp(s.playerMaxWidth, 160, 600));
    border.VerticalAlignment(VerticalAlignment::Center);
    ApplyPillRestBackground(border, s.backgroundStyle);

    Controls::StackPanel row;
    row.Orientation(Controls::Orientation::Horizontal);
    row.VerticalAlignment(VerticalAlignment::Center);

    // Album art
    Controls::Image artImg{nullptr};
    Controls::FontIcon placeholder{nullptr};
    Controls::Border artBorder =
        BuildRoundedArtBox(30.0, 4.0, 14.0, ThemeHoverBg(20), ThemeFg(200),
                           artImg, placeholder);
    artBorder.Margin({0, 0, 8, 0});
    artBorder.VerticalAlignment(VerticalAlignment::Center);
    if (!s.showAlbumArt) artBorder.Visibility(Visibility::Collapsed);

    // Song info stack
    Controls::StackPanel infoStack;
    infoStack.VerticalAlignment(VerticalAlignment::Center);
    infoStack.Margin({0, 0, 6, 0});
    infoStack.MaxWidth((double)std::max(80,
        s.playerMaxWidth - (s.showTaskbarSeek10 ? 185 : 140)));

    Controls::TextBlock titleTb;
    titleTb.FontSize(12.5);
    titleTb.FontWeight(winrt::Windows::UI::Text::FontWeights::SemiBold());
    titleTb.Foreground(Brush(ThemeFg(245)));
    titleTb.TextTrimming(TextTrimming::CharacterEllipsis);

    Controls::TextBlock artistTb;
    artistTb.FontSize(11);
    artistTb.Foreground(Brush(ThemeFg(170)));
    artistTb.TextTrimming(TextTrimming::CharacterEllipsis);
    if (!s.showArtist) artistTb.Visibility(Visibility::Collapsed);

    infoStack.Children().Append(titleTb);
    infoStack.Children().Append(artistTb);

    // Controls: -10s, Prev, Play/Pause, Next, +10s
    auto back10Btn = MakeIconButton(L"\uED3C", 24, 12);
    auto prevBtn = MakeIconButton(L"\uE892", 26, 12);
    auto playBtn = MakeIconButton(L"\uE768", 28, 13);
    auto nextBtn = MakeIconButton(L"\uE893", 26, 12);
    auto fwd10Btn = MakeIconButton(L"\uED3D", 24, 12);

    Controls::ToolTip tbBack10Tip;
    tbBack10Tip.Content(winrt::box_value(L"-10 seconds"));
    Controls::ToolTipService::SetToolTip(back10Btn, tbBack10Tip);
    Controls::ToolTip tbFwd10Tip;
    tbFwd10Tip.Content(winrt::box_value(L"+10 seconds"));
    Controls::ToolTipService::SetToolTip(fwd10Btn, tbFwd10Tip);

    if (!s.showTaskbarSeek10) {
        back10Btn.Visibility(Visibility::Collapsed);
        fwd10Btn.Visibility(Visibility::Collapsed);
    }

    back10Btn.Click(Tracked([](auto const&, auto const&) { SendPlayerSeekDelta(-10.0); }));
    prevBtn.Click(Tracked([](auto const&, auto const&) { SendPlayerPrev(); }));
    playBtn.Click(Tracked([](auto const&, auto const&) { SendPlayerPlayPause(); }));
    nextBtn.Click(Tracked([](auto const&, auto const&) { SendPlayerNext(); }));
    fwd10Btn.Click(Tracked([](auto const&, auto const&) { SendPlayerSeekDelta(10.0); }));

    row.Children().Append(artBorder);
    row.Children().Append(infoStack);
    row.Children().Append(back10Btn);
    row.Children().Append(prevBtn);
    row.Children().Append(playBtn);
    row.Children().Append(nextBtn);
    row.Children().Append(fwd10Btn);
    border.Child(row);

    HWND hWndKey = ui.hWnd;
    border.PointerEntered(Tracked([](winrt::Windows::Foundation::IInspectable const& sender, auto const&) {
        if (auto b = sender.try_as<Controls::Border>()) {
            b.Background(Brush(ThemeHoverBg(22)));
        }
    }));
    border.PointerExited(Tracked([](winrt::Windows::Foundation::IInspectable const& sender, auto const&) {
        if (auto b = sender.try_as<Controls::Border>()) {
            ApplyPillRestBackground(b, GetSettingsSnapshot().backgroundStyle);
        }
    }));

    // Click album art or info text -> open Media Album Art & Info popup
    auto openPopup = [hWndKey](auto const&, Input::PointerRoutedEventArgs const& e) {
        auto& st = GetThreadUiStorage();
        if (auto it = st.instances.find(hWndKey); it != st.instances.end()) {
            if (it->second.playerBorder) {
                ShowMediaInfoFlyout(it->second, it->second.playerBorder);
                e.Handled(true);
            }
        }
    };
    artBorder.PointerPressed(Tracked(openPopup));
    infoStack.PointerPressed(Tracked(openPopup));

    ui.playerBorder = border;
    ui.artBorder = artBorder;
    ui.artImage = artImg;
    ui.artPlaceholder = placeholder;
    ui.infoStack = infoStack;
    ui.titleText = titleTb;
    ui.artistText = artistTb;
    ui.seekBack10Btn = back10Btn;
    ui.prevBtn = prevBtn;
    ui.playPauseBtn = playBtn;
    ui.playPauseIcon = playBtn.Content().try_as<Controls::FontIcon>();
    ui.nextBtn = nextBtn;
    ui.seekFwd10Btn = fwd10Btn;
}

void BuildLyricsWidget(TaskbarUiInstance& ui, Settings const& s) {
    Controls::Border border;
    border.Name(LYRICS_GRID_NAME);
    border.CornerRadius({6, 6, 6, 6});
    border.Padding({10, 4, 10, 4});
    border.Margin({8, 4, 8, 4});
    border.MaxWidth((double)std::clamp(s.lyricsMaxWidth, 160, 800));
    border.VerticalAlignment(VerticalAlignment::Center);
    ApplyPillRestBackground(border, s.backgroundStyle);

    Controls::ToolTip tip;
    tip.Content(winrt::box_value(
        L"Click: open clickable lyrics & queue • Drag right: previous line • Drag left: next line"));
    Controls::ToolTipService::SetToolTip(border, tip);

    Controls::StackPanel row;
    row.Orientation(Controls::Orientation::Horizontal);
    row.VerticalAlignment(VerticalAlignment::Center);

    Controls::TextBlock glyph;
    glyph.Text(L"♪");
    glyph.FontSize((double)s.lyricsFontSize);
    glyph.Foreground(Brush(GetAccentColor()));
    glyph.Margin({0, 0, 7, 0});
    glyph.VerticalAlignment(VerticalAlignment::Center);

    Controls::ScrollViewer clipScroll;
    clipScroll.HorizontalScrollBarVisibility(Controls::ScrollBarVisibility::Hidden);
    clipScroll.VerticalScrollBarVisibility(Controls::ScrollBarVisibility::Disabled);
    clipScroll.HorizontalScrollMode(Controls::ScrollMode::Disabled);
    clipScroll.VerticalScrollMode(Controls::ScrollMode::Disabled);
    clipScroll.MaxWidth((double)std::max(100, s.lyricsMaxWidth - 40));
    clipScroll.VerticalAlignment(VerticalAlignment::Center);

    Controls::TextBlock lyricTb;
    lyricTb.FontSize((double)s.lyricsFontSize);
    lyricTb.Foreground(Brush(ThemeFg(240)));
    lyricTb.TextWrapping(TextWrapping::NoWrap);
    lyricTb.VerticalAlignment(VerticalAlignment::Center);

    Media::TranslateTransform dragXf;
    Media::TranslateTransform marqueeXf;
    Media::TransformGroup tg;
    tg.Children().Append(marqueeXf);
    tg.Children().Append(dragXf);
    lyricTb.RenderTransform(tg);

    clipScroll.Content(lyricTb);
    row.Children().Append(glyph);
    row.Children().Append(clipScroll);
    border.Child(row);

    HWND hWndKey = ui.hWnd;

    border.PointerEntered(Tracked([](winrt::Windows::Foundation::IInspectable const& sender, auto const&) {
        if (auto b = sender.try_as<Controls::Border>()) {
            b.Background(Brush(ThemeHoverBg(22)));
        }
    }));
    border.PointerExited(Tracked([](winrt::Windows::Foundation::IInspectable const& sender, auto const&) {
        if (auto b = sender.try_as<Controls::Border>()) {
            ApplyPillRestBackground(b, GetSettingsSnapshot().backgroundStyle);
        }
    }));

    border.PointerPressed(Tracked([hWndKey](winrt::Windows::Foundation::IInspectable const& sender,
                                    Input::PointerRoutedEventArgs const& e) {
        auto& store = GetThreadUiStorage();
        auto it = store.instances.find(hWndKey);
        if (it == store.instances.end()) return;
        auto& inst = it->second;
        auto b = sender.try_as<Controls::Border>();
        if (!b) return;

        auto point = e.GetCurrentPoint(b);
        if (!point.Properties().IsLeftButtonPressed()) return;
        auto pt = point.Position();
        inst.drag.Press(pt.X, pt.Y, GetMediaStateSnapshot());
        if (inst.marqueeStoryboard) {
            try { inst.marqueeStoryboard.Stop(); } catch (...) {}
        }
        if (inst.lyricsMarqueeTransform) {
            inst.lyricsMarqueeTransform.X(0.0);
        }

        b.CapturePointer(e.Pointer());
        e.Handled(true);
    }));

    border.PointerMoved(Tracked([hWndKey](winrt::Windows::Foundation::IInspectable const& sender,
                                  Input::PointerRoutedEventArgs const& e) {
        auto& store = GetThreadUiStorage();
        auto it = store.instances.find(hWndKey);
        if (it == store.instances.end()) return;
        auto& inst = it->second;
        if (!inst.drag.pressed) return;

        auto b = sender.try_as<Controls::Border>();
        if (!b) return;

        Settings curS = GetSettingsSnapshot();
        auto pt = e.GetCurrentPoint(b).Position();
        auto preview = inst.drag.Move(pt.X, pt.Y, curS.lyricsDragSeek,
                                      curS.lyricsDragThresholdPx);
        if (!inst.drag.moved || !curS.lyricsDragSeek ||
            inst.drag.lines.empty()) {
            return;
        }
        if (inst.lyricsDragTransform) {
            inst.lyricsDragTransform.X(
                std::clamp((pt.X - inst.drag.startX) * 0.35, -36.0, 36.0));
        }
        if (preview && inst.lyricsText) inst.lyricsText.Text(*preview);
        e.Handled(true);
    }));

    auto finishDrag = [hWndKey](winrt::Windows::Foundation::IInspectable const& sender,
                                Input::PointerRoutedEventArgs const& e) {
        auto& store = GetThreadUiStorage();
        auto it = store.instances.find(hWndKey);
        if (it == store.instances.end()) return;
        auto& inst = it->second;
        if (!inst.drag.pressed) return;
        auto seekTo = inst.drag.Release(GetMediaStateSnapshot().trackKey);
        inst.lastMarqueeText.clear();

        if (auto b = sender.try_as<Controls::Border>()) {
            try { b.ReleasePointerCapture(e.Pointer()); } catch (...) {}
        }
        if (inst.lyricsDragTransform) inst.lyricsDragTransform.X(0.0);
        e.Handled(true);

        if (!inst.drag.moved) {
            // Simple click -> open lyrics-only popup!
            if (inst.lyricsBorder) {
                ShowLyricsOnlyFlyout(inst, inst.lyricsBorder);
            }
            return;
        }
        if (seekTo) SendPlayerSeekSeconds(*seekTo);
        inst.lastActiveLyricIdx = -2;
        RefreshUiOnCurrentThread();
    };

    // The drag was taken away (not released): no seek.
    auto cancelDrag = [hWndKey](winrt::Windows::Foundation::IInspectable const&,
                                Input::PointerRoutedEventArgs const&) {
        auto& store = GetThreadUiStorage();
        auto it = store.instances.find(hWndKey);
        if (it == store.instances.end() || !it->second.drag.pressed) return;
        auto& inst = it->second;
        inst.drag.Cancel();
        inst.lastMarqueeText.clear();
        if (inst.lyricsDragTransform) inst.lyricsDragTransform.X(0.0);
        inst.lastActiveLyricIdx = -2;
        RefreshUiOnCurrentThread();
    };
    border.PointerReleased(Tracked(finishDrag));
    border.PointerCanceled(Tracked(cancelDrag));
    border.PointerCaptureLost(Tracked(cancelDrag));

    border.PointerWheelChanged(Tracked([](winrt::Windows::Foundation::IInspectable const&,
                                  Input::PointerRoutedEventArgs const& e) {
        Settings curS = GetSettingsSnapshot();
        if (!curS.lyricsWheelSeek) return;
        auto ms = GetMediaStateSnapshot();
        if (!ms.lyricsSynced || ms.lyrics.empty()) return;
        int delta = e.GetCurrentPoint(nullptr).Properties().MouseWheelDelta();
        int cur = FindActiveLyricIndex(ms.lyrics, ComputeLivePositionSec(ms));
        if (cur < 0) cur = 0;
        int target = std::clamp(cur + (delta > 0 ? -1 : 1), 0,
                                (int)ms.lyrics.size() - 1);
        if (ms.lyrics[target].timeSec >= 0.0) {
            SendPlayerSeekSeconds(ms.lyrics[target].timeSec);
            e.Handled(true);
        }
    }));

    ui.lyricsBorder = border;
    ui.lyricsGlyph = glyph;
    ui.lyricsClipScroll = clipScroll;
    ui.lyricsText = lyricTb;
    ui.lyricsDragTransform = dragXf;
    ui.lyricsMarqueeTransform = marqueeXf;
}

void AttachWidgetToTaskbar(FrameworkElement const& root,
                           Controls::Border const& widget,
                           bool preferTrayLeft,
                           HorizontalAlignment fallbackAlign) {
    if (!root || !widget) return;

    if (preferTrayLeft) {
        if (auto tray = FindTrayFrameGrid(root)) {
            if (auto trayStack = tray.try_as<Controls::StackPanel>()) {
                trayStack.Children().InsertAt(0, widget);
                return;
            }
            if (auto trayGrid = tray.try_as<Controls::Grid>()) {
                Controls::ColumnDefinition newCol;
                newCol.Width({1.0, GridUnitType::Auto});
                trayGrid.ColumnDefinitions().InsertAt(0, newCol);
                for (uint32_t i = 0; i < trayGrid.Children().Size(); i++) {
                    if (auto ch = trayGrid.Children()
                                      .GetAt(i)
                                      .try_as<FrameworkElement>()) {
                        Controls::Grid::SetColumn(ch,
                                                  Controls::Grid::GetColumn(ch) +
                                                      1);
                    }
                }
                Controls::Grid::SetColumn(widget, 0);
                widget.Tag(winrt::box_value(TRAY_COLUMN_TAG));
                trayGrid.Children().Append(widget);
                return;
            }
        }
    }

    if (auto rootGrid = FindTaskbarRootGrid(root)) {
        widget.HorizontalAlignment(fallbackAlign);
        widget.VerticalAlignment(VerticalAlignment::Center);
        if (fallbackAlign == HorizontalAlignment::Right) {
            double trayOffset = 12.0;
            if (auto tray = FindTrayFrameGrid(root)) {
                trayOffset += tray.ActualWidth();
            } else if (auto clock = FindChildByName(root, L"ClockButton", 20)) {
                trayOffset += clock.ActualWidth();
            }
            widget.Margin({4, 4, trayOffset, 4});
        }
        int cols = (int)rootGrid.ColumnDefinitions().Size();
        int rows = (int)rootGrid.RowDefinitions().Size();
        Controls::Grid::SetColumn(widget, 0);
        Controls::Grid::SetColumnSpan(widget, std::max(1, cols));
        Controls::Grid::SetRow(widget, 0);
        Controls::Grid::SetRowSpan(widget, std::max(1, rows));
        Controls::Canvas::SetZIndex(widget, 8);
        rootGrid.Children().Append(widget);
        Wh_Log(L"Better Media Player: Attached %s to RootGrid (cols=%d rows=%d align=%d)",
               widget.Name().c_str(), cols, rows, (int)fallbackAlign);
    } else {
        Wh_Log(L"Better Media Player: AttachWidgetToTaskbar found NO RootGrid for %s (root=%s)",
               widget.Name().c_str(), winrt::get_class_name(root).c_str());
    }
}

void RemoveWidgetFromParent(Controls::Border const& widget) {
    if (!widget) return;
    try {
        auto parent = Media::VisualTreeHelper::GetParent(widget);
        if (auto panel = parent.try_as<Controls::Panel>()) {
            RemoveFromPanel(panel, widget);
        }
    } catch (...) {
    }
}

void StartLyricsMarqueeIfNeeded(TaskbarUiInstance& ui, std::wstring const& text) {
    if (!ui.lyricsText || !ui.lyricsClipScroll || !ui.lyricsMarqueeTransform) return;
    if (ui.lastMarqueeText == text) return;
    ui.lastMarqueeText = text;

    if (ui.marqueeStoryboard) {
        try { ui.marqueeStoryboard.Stop(); } catch (...) {}
        ui.marqueeStoryboard = nullptr;
    }
    ui.lyricsMarqueeTransform.X(0.0);

    HWND hWndKey = ui.hWnd;
    if (auto dq = winrt::Windows::System::DispatcherQueue::GetForCurrentThread()) {
        dq.TryEnqueue(Tracked([hWndKey, text]() {
            if (g_unloading.load(std::memory_order_acquire)) return;
            auto& store = GetThreadUiStorage();
            auto it = store.instances.find(hWndKey);
            if (it == store.instances.end()) return;
            auto& inst = it->second;
            if (inst.drag.pressed || inst.lastMarqueeText != text ||
                !inst.lyricsText || !inst.lyricsClipScroll ||
                !inst.lyricsMarqueeTransform) {
                return;
            }
            try {
                inst.lyricsClipScroll.UpdateLayout();
                double textW = inst.lyricsText.ActualWidth();
                double viewW = inst.lyricsClipScroll.ActualWidth();
                double overflow = textW - viewW;
                if (overflow <= 4.0 || viewW <= 0.0) return;

                double msDouble = std::clamp((overflow / 44.0) * 1000.0, 900.0, 14000.0);
                Media::Animation::DoubleAnimation anim;
                anim.From(0.0);
                anim.To(-overflow - 4.0);
                anim.BeginTime(winrt::Windows::Foundation::TimeSpan{
                    std::chrono::milliseconds(550)});
                anim.Duration(DurationHelper::FromTimeSpan(
                    std::chrono::milliseconds((int)msDouble)));
                anim.FillBehavior(Media::Animation::FillBehavior::HoldEnd);

                Media::Animation::Storyboard sb;
                Media::Animation::Storyboard::SetTarget(anim, inst.lyricsMarqueeTransform);
                Media::Animation::Storyboard::SetTargetProperty(anim, L"X");
                sb.Children().Append(anim);
                inst.marqueeStoryboard = sb;
                sb.Begin();
            } catch (...) {
            }
        }));
    }
}

void UpdateLyricsDisplayOnUi(TaskbarUiInstance& ui, MediaState const& st) {
    if (!ui.lyricsText || ui.drag.pressed) return;

    auto setText = [&](std::wstring const& txt) {
        ui.lyricsText.Text(txt);
        StartLyricsMarqueeIfNeeded(ui, txt);
    };

    if (st.lyrics.empty()) {
        setText(L"");
        ui.lastActiveLyricIdx = -2;
        return;
    }
    if (!st.lyricsSynced) {
        if (ui.lastActiveLyricIdx != -3) {
            setText(st.lyrics[0].text);
            ui.lastActiveLyricIdx = -3;
        }
        return;
    }

    double pos = ComputeLivePositionSec(st);
    int idx = FindActiveLyricIndex(st.lyrics, pos);
    if (idx < 0) idx = 0;
    if (idx != ui.lastActiveLyricIdx && idx < (int)st.lyrics.size()) {
        setText(st.lyrics[idx].text);
        ui.lastActiveLyricIdx = idx;
    }
}

// Takes the widgets of one taskbar down and resets its state.
void DestroyTaskbarUi(TaskbarUiInstance& ui) {
    if (ui.lyricTimer) {
        try {
            ui.lyricTimer.Stop();
            if (ui.lyricTickToken.value) ui.lyricTimer.Tick(ui.lyricTickToken);
        } catch (...) {
        }
    }
    if (ui.marqueeStoryboard) {
        try { ui.marqueeStoryboard.Stop(); } catch (...) {}
    }
    if (ui.popupWaveStoryboard) {
        try { ui.popupWaveStoryboard.Stop(); } catch (...) {}
    }
    if (ui.flyout) {
        try {
            ui.flyout.Closed(ui.flyoutClosedToken);
            ui.flyout.Hide();
        } catch (...) {
        }
    }
    // XAML never releases a popup that was open when its taskbar went away: at
    // least empty it.
    if (auto card = ui.popupCard.get()) {
        try { card.Child(nullptr); } catch (...) {}
    }
    RemoveWidgetFromParent(ui.playerBorder);
    RemoveWidgetFromParent(ui.lyricsBorder);
    ui = TaskbarUiInstance{};
}

void EnsureTaskbarUiCreated(HWND hWnd, bool isSecondary, XamlRoot const& xr) {
    if (!xr || g_unloading.load(std::memory_order_acquire)) return;
    auto root = xr.Content().try_as<FrameworkElement>();
    if (!root) return;

    RegisterTaskbarDispatchTarget(hWnd, isSecondary,
                                  winrt::Windows::System::DispatcherQueue::GetForCurrentThread());
    // This process owns a taskbar: make sure the media backend is running.
    EnsureBackendStarted();

    auto& store = GetThreadUiStorage();
    auto& ui = store.instances[hWnd];

    // Windows rebuilds the taskbar's contents for some display changes, and at
    // sign-in they may not exist yet. Widgets that are not in the current tree
    // are built again, at growing intervals if that keeps failing.
    if (ui.playerBorder) {
        if (IsInTree(ui.playerBorder, root) && IsInTree(ui.lyricsBorder, root)) {
            ui.rebuildDelayMs = 0;
        } else if (GetTickCount64() - ui.builtTick >= ui.rebuildDelayMs) {
            Wh_Log(L"Better Media Player: Widgets lost their taskbar, rebuilding");
            const DWORD nextDelay =
                std::clamp<DWORD>(ui.rebuildDelayMs * 2, 1000, 60000);
            DestroyTaskbarUi(ui);
            ui.rebuildDelayMs = nextDelay;
        }
    }

    ui.hWnd = hWnd;
    ui.isSecondary = isSecondary;
    ui.xamlRoot = xr;

    Settings s = GetSettingsSnapshot();

    if (!ui.playerBorder) {
        Wh_Log(L"Better Media Player: Creating UI hwnd=%p secondary=%d root=%s",
               hWnd, isSecondary ? 1 : 0,
               winrt::get_class_name(root).c_str());
        ui.builtTick = GetTickCount64();
        SweepModElements(root);
        BuildPlayerWidget(ui, s);
        BuildLyricsWidget(ui, s);

        AttachWidgetToTaskbar(
            root, ui.playerBorder,
            s.playerPosition == PlayerPlacement::TrayLeft,
            s.playerPosition == PlayerPlacement::TaskbarLeft
                ? HorizontalAlignment::Left
                : HorizontalAlignment::Right);
        ui.placedPlayerMode = s.playerPosition;

        AttachWidgetToTaskbar(
            root, ui.lyricsBorder,
            s.lyricsPosition == LyricsPlacement::TrayLeft,
            HorizontalAlignment::Left);
        ui.placedLyricsMode = s.lyricsPosition;
    } else if (ui.placedPlayerMode != s.playerPosition ||
               ui.placedLyricsMode != s.lyricsPosition) {
        RemoveWidgetFromParent(ui.playerBorder);
        RemoveWidgetFromParent(ui.lyricsBorder);

        AttachWidgetToTaskbar(
            root, ui.playerBorder,
            s.playerPosition == PlayerPlacement::TrayLeft,
            s.playerPosition == PlayerPlacement::TaskbarLeft
                ? HorizontalAlignment::Left
                : HorizontalAlignment::Right);
        ui.placedPlayerMode = s.playerPosition;

        AttachWidgetToTaskbar(
            root, ui.lyricsBorder,
            s.lyricsPosition == LyricsPlacement::TrayLeft,
            HorizontalAlignment::Left);
        ui.placedLyricsMode = s.lyricsPosition;
    }

    if (!ui.lyricTimer) {
        DispatcherTimer timer;
        timer.Interval(std::chrono::milliseconds(200));
        HWND hWndKey = hWnd;
        ui.lyricTickToken = timer.Tick(Tracked([hWndKey](auto const&, auto const&) {
            if (g_unloading.load(std::memory_order_acquire)) return;
            auto& stStore = GetThreadUiStorage();
            auto it = stStore.instances.find(hWndKey);
            if (it == stStore.instances.end()) return;
            auto ms = GetMediaStateSnapshot();
            UpdateLyricsDisplayOnUi(it->second, ms);
            if (it->second.flyoutOpen) {
                RefreshPopupUi(it->second, ms, false);
            }
        }));
        ui.lyricTimer = timer;
    }
}

void RefreshSingleUi(TaskbarUiInstance& ui) {
    if (g_unloading.load(std::memory_order_acquire)) return;
    Settings s = GetSettingsSnapshot();
    MediaState ms = GetMediaStateSnapshot();

    HMONITOR myMon = MonitorFromWindow(ui.hWnd, MONITOR_DEFAULTTONEAREST);
    auto playerMons = ComputeEffectiveMonitors(
        s.playerMonitor, s.autoMoveOnFullscreen, s.hideIfAllFullscreen);
    auto lyricsMons = ComputeEffectiveMonitors(
        s.lyricsMonitor, s.autoMoveOnFullscreen, s.hideIfAllFullscreen);

    bool hasMedia = (ms.source != MediaSourceKind::None && !ms.title.empty());
    bool idleHidden = false;
    if (s.hideWhenIdle && !hasMedia) {
        idleHidden = true;
    } else if (s.hideWhenIdle && !ms.isPlaying && ms.lastActiveTickMs > 0) {
        ULONGLONG elapsed = GetTickCount64() - ms.lastActiveTickMs;
        if (s.idleHideDelaySeconds > 0 &&
            ms.source == MediaSourceKind::None &&
            elapsed >= (ULONGLONG)s.idleHideDelaySeconds * 1000ULL) {
            idleHidden = true;
        }
    }

    bool hasLyricsToShow = !ms.lyrics.empty();
    bool showPlayer = hasMedia && !idleHidden && playerMons.count(myMon) > 0;
    bool showLyrics = s.enableLyrics && hasMedia && !idleHidden &&
                      hasLyricsToShow && lyricsMons.count(myMon) > 0;

    if (ui.playerBorder) {
        ui.playerBorder.Visibility(showPlayer ? Visibility::Visible
                                              : Visibility::Collapsed);
        ui.playerBorder.MaxWidth((double)std::clamp(s.playerMaxWidth, 160, 600));
    }
    if (ui.infoStack) {
        ui.infoStack.MaxWidth((double)std::max(80,
            s.playerMaxWidth - (s.showTaskbarSeek10 ? 185 : 140)));
    }
    if (ui.seekBack10Btn) {
        ui.seekBack10Btn.Visibility(s.showTaskbarSeek10 ? Visibility::Visible
                                                        : Visibility::Collapsed);
    }
    if (ui.seekFwd10Btn) {
        ui.seekFwd10Btn.Visibility(s.showTaskbarSeek10 ? Visibility::Visible
                                                       : Visibility::Collapsed);
    }
    if (ui.lyricsBorder) {
        ui.lyricsBorder.Visibility(showLyrics ? Visibility::Visible
                                              : Visibility::Collapsed);
        ui.lyricsBorder.MaxWidth((double)std::clamp(s.lyricsMaxWidth, 160, 800));
    }

    // By content: another version of the lyrics, or the queue of the next song,
    // often has the same number of lines.
    const size_t listsHash = ui.lastMediaVersion == ms.version
                                 ? ui.lastListsHash
                                 : HashLyricsAndQueue(ms);
    bool listChanged = (ui.lastTrackKey != ms.trackKey ||
                        ui.lastListsHash != listsHash ||
                        ui.lastLyricsSource != ms.lyricsSource ||
                        ui.lastLyricsLoading != ms.lyricsLoading);
    if (listChanged) {
        ui.lastTrackKey = ms.trackKey;
        ui.lastListsHash = listsHash;
        ui.lastLyricsSource = ms.lyricsSource;
        ui.lastLyricsLoading = ms.lyricsLoading;
        ui.lastActiveLyricIdx = -2;
    }

    if (ui.lastMediaVersion != ms.version) {
        ui.lastMediaVersion = ms.version;

        if (ui.titleText) {
            ui.titleText.Text(ms.title.empty() ? L"Nothing playing" : ms.title);
        }
        if (ui.artistText) {
            ui.artistText.Text(ms.artist);
            ui.artistText.Visibility(s.showArtist && !ms.artist.empty()
                                         ? Visibility::Visible
                                         : Visibility::Collapsed);
        }
        if (ui.artBorder) {
            ui.artBorder.Visibility(s.showAlbumArt ? Visibility::Visible
                                                   : Visibility::Collapsed);
        }
        if (ui.playPauseIcon) {
            ui.playPauseIcon.Glyph(ms.isPlaying ? L"\uE769" : L"\uE768");
        }
        if (ui.lastThumbVersion != ms.thumbnailVersion) {
            ui.lastThumbVersion = ms.thumbnailVersion;
            Wh_Log(L"Better Media Player: Taskbar UI[%p] showArt=%d artImg=%d bytes=%zu tv=%llu",
                   ui.hWnd, s.showAlbumArt ? 1 : 0, ui.artImage ? 1 : 0,
                   ms.thumbnailBytes.size(),
                   (unsigned long long)ms.thumbnailVersion);
            ApplyImageBytesToImage(ui.artImage, ms.thumbnailBytes,
                                   ui.artPlaceholder, 64);
        }
        if (ui.lyricsText) {
            ui.lyricsText.FontSize((double)s.lyricsFontSize);
        }
        if (ui.lyricsGlyph) {
            ui.lyricsGlyph.FontSize((double)s.lyricsFontSize);
        }
        if (ui.lyricsClipScroll) {
            ui.lyricsClipScroll.MaxWidth(
                (double)std::max(100, s.lyricsMaxWidth - 40));
        }
    }

    UpdateLyricsDisplayOnUi(ui, ms);
    if (ui.flyoutOpen) {
        RefreshPopupUi(ui, ms, listChanged);
    }

    if (ui.lyricTimer) {
        bool wantTimer = (showLyrics && ms.isPlaying && ms.lyricsSynced) ||
                         (ui.flyoutOpen && ms.isPlaying);
        if (wantTimer && !ui.lyricTimer.IsEnabled()) {
            ui.lyricTimer.Start();
        } else if (!wantTimer && ui.lyricTimer.IsEnabled()) {
            ui.lyricTimer.Stop();
        }
    }
}

void CleanupUiOnCurrentThread() {
    if (!t_uiStorage.has_value()) return;
    auto& store = *t_uiStorage;
    for (auto& [hwnd, ui] : store.instances) {
        DestroyTaskbarUi(ui);
    }
    store.instances.clear();
}

void RefreshUiOnCurrentThread() {
    if (g_unloading.load(std::memory_order_acquire)) {
        CleanupUiOnCurrentThread();
        return;
    }

    // Forget taskbars that are gone (monitor unplugged).
    auto& store = GetThreadUiStorage();
    std::erase_if(store.instances, [](auto& entry) {
        if (IsWindow(entry.first)) return false;
        DestroyTaskbarUi(entry.second);
        return true;
    });

    EnumThreadWindows(
        GetCurrentThreadId(),
        [](HWND hWnd, LPARAM) -> BOOL {
            WCHAR cls[32]{};
            if (!GetClassNameW(hWnd, cls, ARRAYSIZE(cls))) return TRUE;
            // This runs inside window messages and dispatcher calls, where an
            // exception would take Explorer down.
            try {
                if (_wcsicmp(cls, L"Shell_TrayWnd") == 0) {
                    if (auto xr = GetTaskbarXamlRoot(hWnd)) {
                        EnsureTaskbarUiCreated(hWnd, false, xr);
                    }
                } else if (_wcsicmp(cls, L"Shell_SecondaryTrayWnd") == 0) {
                    if (auto xr = GetSecondaryTaskbarXamlRoot(hWnd)) {
                        EnsureTaskbarUiCreated(hWnd, true, xr);
                    }
                }
            } catch (...) {
                Wh_Log(L"Better Media Player: Creating UI failed 0x%08X",
                       winrt::to_hresult());
            }
            return TRUE;
        },
        0);

    for (auto& [hwnd, ui] : store.instances) {
        try {
            RefreshSingleUi(ui);
        } catch (...) {
            Wh_Log(L"Better Media Player: Refreshing UI failed 0x%08X",
                   winrt::to_hresult());
        }
    }
}

void QueueRefreshOnCurrentThread() {
    auto& store = GetThreadUiStorage();
    if (store.applyQueued || g_unloading.load(std::memory_order_acquire)) return;
    auto dq = winrt::Windows::System::DispatcherQueue::GetForCurrentThread();
    if (!dq) {
        RefreshUiOnCurrentThread();
        return;
    }
    // Stays false if the queue is shutting down and refuses the call.
    try {
        store.applyQueued = dq.TryEnqueue(Tracked([]() {
            GetThreadUiStorage().applyQueued = false;
            if (!g_unloading.load(std::memory_order_acquire)) {
                RefreshUiOnCurrentThread();
            }
        }));
    } catch (...) {
    }
}

// ============================================================================
// Taskbar Thread Dispatch & Hooks
// ============================================================================

using RunFromWindowThreadProc_t = void(WINAPI*)(void* parameter);

bool RunFromWindowThread(HWND hWnd,
                         RunFromWindowThreadProc_t proc,
                         void* procParam) {
    if (!hWnd || !IsWindow(hWnd)) return false;
    static const UINT runMsg =
        RegisterWindowMessageW(L"Windhawk_RunFromWindowThread_" WH_MOD_ID);

    struct Param {
        RunFromWindowThreadProc_t proc;
        void* procParam;
        HWND targetHwnd;
    };

    DWORD tid = GetWindowThreadProcessId(hWnd, nullptr);
    if (!tid) return false;
    if (tid == GetCurrentThreadId()) {
        proc(procParam);
        return true;
    }

    HHOOK hook = SetWindowsHookExW(
        WH_CALLWNDPROC,
        [](int nCode, WPARAM wParam, LPARAM lParam) -> LRESULT {
            if (nCode == HC_ACTION) {
                const auto* cwp = reinterpret_cast<const CWPSTRUCT*>(lParam);
                if (cwp->message == runMsg) {
                    auto* p = reinterpret_cast<Param*>(cwp->lParam);
                    if (p && cwp->hwnd == p->targetHwnd) p->proc(p->procParam);
                }
            }
            return CallNextHookEx(nullptr, nCode, wParam, lParam);
        },
        nullptr, tid);
    if (!hook) return false;

    Param p{proc, procParam, hWnd};
    SendMessageW(hWnd, runMsg, 0, reinterpret_cast<LPARAM>(&p));
    UnhookWindowsHookEx(hook);
    return true;
}

void ApplyToAllTaskbars() {
    struct Target {
        DWORD tid;
        HWND hWnd;
    };
    std::vector<Target> targets;
    EnumWindows(
        [](HWND hWnd, LPARAM lParam) -> BOOL {
            DWORD pid = 0;
            DWORD tid = GetWindowThreadProcessId(hWnd, &pid);
            if (!tid || pid != GetCurrentProcessId()) return TRUE;
            WCHAR cls[32]{};
            if (!GetClassNameW(hWnd, cls, ARRAYSIZE(cls))) return TRUE;
            if (_wcsicmp(cls, L"Shell_TrayWnd") == 0 ||
                _wcsicmp(cls, L"Shell_SecondaryTrayWnd") == 0) {
                auto* list = reinterpret_cast<std::vector<Target>*>(lParam);
                for (auto const& t : *list) {
                    if (t.tid == tid) return TRUE;
                }
                list->push_back({tid, hWnd});
            }
            return TRUE;
        },
        reinterpret_cast<LPARAM>(&targets));

    for (auto const& t : targets) {
        RunFromWindowThread(
            t.hWnd, [](void*) { RefreshUiOnCurrentThread(); }, nullptr);
    }
}

using TaskbarBackground_OnApplyTemplate_t = void(WINAPI*)(void* pThis);
TaskbarBackground_OnApplyTemplate_t TaskbarBackground_OnApplyTemplate_Original =
    nullptr;
void WINAPI TaskbarBackground_OnApplyTemplate_Hook(void* pThis) {
    TaskbarBackground_OnApplyTemplate_Original(pThis);
    if (!g_unloading.load(std::memory_order_acquire)) {
        QueueRefreshOnCurrentThread();
    }
}

using ExperienceToggleButton_InitializeAnimatedVisualPlayer_t =
    void(WINAPI*)(void* pThis);
ExperienceToggleButton_InitializeAnimatedVisualPlayer_t
    ExperienceToggleButton_InitializeAnimatedVisualPlayer_Original = nullptr;
void WINAPI
ExperienceToggleButton_InitializeAnimatedVisualPlayer_Hook(void* pThis) {
    ExperienceToggleButton_InitializeAnimatedVisualPlayer_Original(pThis);
    if (!g_unloading.load(std::memory_order_acquire)) {
        QueueRefreshOnCurrentThread();
    }
}

HMODULE GetTaskbarViewModuleHandle() {
    HMODULE m = GetModuleHandleW(L"Taskbar.View.dll");
    if (!m) m = GetModuleHandleW(L"ExplorerExtensions.dll");
    return m;
}

bool HookTaskbarViewDllSymbols(HMODULE module) {
    WindhawkUtils::SYMBOL_HOOK hooks[] = {
        {
            {LR"(private: void __cdecl winrt::Taskbar::implementation::ExperienceToggleButton::InitializeAnimatedVisualPlayer(void))"},
            &ExperienceToggleButton_InitializeAnimatedVisualPlayer_Original,
            ExperienceToggleButton_InitializeAnimatedVisualPlayer_Hook,
        },
        {
            {
                LR"(public: void __cdecl winrt::Taskbar::implementation::TaskbarBackground::OnApplyTemplate(void))",
                LR"(public: virtual void __cdecl winrt::Taskbar::implementation::TaskbarBackground::OnApplyTemplate(void))",
                LR"(protected: virtual void __cdecl winrt::Taskbar::implementation::TaskbarBackground::OnApplyTemplate(void))",
            },
            &TaskbarBackground_OnApplyTemplate_Original,
            TaskbarBackground_OnApplyTemplate_Hook,
            true,
        },
    };
    return WindhawkUtils::HookSymbols(module, hooks, ARRAYSIZE(hooks));
}

bool HookTaskbarDllSymbols() {
    HMODULE module = GetModuleHandleW(L"taskbar.dll");
    if (!module) {
        module = LoadLibraryExW(L"taskbar.dll", nullptr,
                                LOAD_LIBRARY_SEARCH_SYSTEM32);
    }
    if (!module) return false;

    WindhawkUtils::SYMBOL_HOOK hooks[] = {
        {
            {LR"(const CTaskBand::`vftable'{for `ITaskListWndSite'})"},
            &CTaskBand_ITaskListWndSite_vftable,
        },
        {
            {LR"(const CSecondaryTaskBand::`vftable'{for `ITaskListWndSite'})"},
            &CSecondaryTaskBand_ITaskListWndSite_vftable,
        },
        {
            {LR"(public: virtual class std::shared_ptr<class TaskbarHost> __cdecl CTaskBand::GetTaskbarHost(void)const )"},
            &CTaskBand_GetTaskbarHost_Original,
        },
        {
            {LR"(public: int __cdecl TaskbarHost::FrameHeight(void)const )"},
            &TaskbarHost_FrameHeight_Original,
        },
        {
            {LR"(public: virtual class std::shared_ptr<class TaskbarHost> __cdecl CSecondaryTaskBand::GetTaskbarHost(void)const )"},
            &CSecondaryTaskBand_GetTaskbarHost_Original,
        },
        {
            {LR"(public: void __cdecl std::_Ref_count_base::_Decref(void))"},
            &std__Ref_count_base__Decref_Original,
        },
    };
    return WindhawkUtils::HookSymbols(module, hooks, ARRAYSIZE(hooks));
}

void TryHookTaskbarViewModule(HMODULE module) {
    // Deliberately no lock: when its symbol cache has no entry (e.g. after a
    // Windows update), the engine loads its symbol DLLs with LoadLibraryExW,
    // which re-enters our hook on this very thread.
    if (!module || g_unloading.load(std::memory_order_acquire) ||
        GetTaskbarViewModuleHandle() != module ||
        g_taskbarViewDllLoaded.exchange(true)) {
        return;
    }
    if (HookTaskbarViewDllSymbols(module)) {
        Wh_ApplyHookOperations();
    } else {
        Wh_Log(L"Better Media Player: Failed to hook the taskbar view module");
    }
}

using LoadLibraryExW_t = decltype(&LoadLibraryExW);
LoadLibraryExW_t LoadLibraryExW_Original = nullptr;
HMODULE WINAPI LoadLibraryExW_Hook(LPCWSTR lpLibFileName,
                                   HANDLE hFile,
                                   DWORD dwFlags) {
    CallbackInFlightScope inFlight;
    HMODULE m = LoadLibraryExW_Original(lpLibFileName, hFile, dwFlags);
    // Callers read the error code even after a successful call.
    const DWORD lastError = GetLastError();
    if (m && !g_taskbarViewDllLoaded.load(std::memory_order_acquire)) {
        TryHookTaskbarViewModule(m);
    }
    SetLastError(lastError);
    return m;
}

// ============================================================================
// Settings Loading
// ============================================================================

MonitorTarget ParseMonitorTarget(PCWSTR val, MonitorTarget def) {
    if (!val) return def;
    if (wcscmp(val, L"monitor1") == 0) return MonitorTarget::Monitor1;
    if (wcscmp(val, L"monitor2") == 0) return MonitorTarget::Monitor2;
    if (wcscmp(val, L"both") == 0) return MonitorTarget::Both;
    if (wcscmp(val, L"all") == 0) return MonitorTarget::All;
    if (wcscmp(val, L"hidden") == 0) return MonitorTarget::Hidden;
    return def;
}

void LoadSettings() {
    Settings next;

    auto getStr = [](PCWSTR key) -> std::wstring {
        PCWSTR v = Wh_GetStringSetting(key);
        std::wstring res = v ? v : L"";
        Wh_FreeStringSetting(v);
        return res;
    };

    next.playerMonitor =
        ParseMonitorTarget(getStr(L"playerMonitor").c_str(), MonitorTarget::Monitor1);
    next.lyricsMonitor =
        ParseMonitorTarget(getStr(L"lyricsMonitor").c_str(), MonitorTarget::Monitor1);
    next.autoMoveOnFullscreen = Wh_GetIntSetting(L"autoMoveOnFullscreen") != 0;
    next.hideIfAllFullscreen = Wh_GetIntSetting(L"hideIfAllFullscreen") != 0;

    auto pPos = getStr(L"playerPosition");
    if (pPos == L"taskbar_right") next.playerPosition = PlayerPlacement::TaskbarRight;
    else if (pPos == L"taskbar_left") next.playerPosition = PlayerPlacement::TaskbarLeft;
    else next.playerPosition = PlayerPlacement::TrayLeft;

    auto lPos = getStr(L"lyricsPosition");
    if (lPos == L"tray_left") next.lyricsPosition = LyricsPlacement::TrayLeft;
    else next.lyricsPosition = LyricsPlacement::TaskbarLeft;

    next.hideWhenIdle = Wh_GetIntSetting(L"hideWhenIdle") != 0;
    next.idleHideDelaySeconds =
        std::clamp(Wh_GetIntSetting(L"idleHideDelaySeconds"), 0, 60);

    next.enableSmtc = Wh_GetIntSetting(L"enableSmtc") != 0;
    next.enableVlc = Wh_GetIntSetting(L"enableVlc") != 0;
    next.vlcHttpPort = std::clamp(Wh_GetIntSetting(L"vlcHttpPort"), 0, 65535);
    next.vlcHttpPassword = getStr(L"vlcHttpPassword");
    next.enableMpcHc = Wh_GetIntSetting(L"enableMpcHc") != 0;
    next.mpcHttpPort = std::clamp(Wh_GetIntSetting(L"mpcHttpPort"), 0, 65535);
    next.enableBrowserBridge = Wh_GetIntSetting(L"enableBrowserBridge") != 0;
    next.browserBridgePort =
        std::clamp(Wh_GetIntSetting(L"browserBridgePort"), 1024, 65535);

    next.enableLyrics = Wh_GetIntSetting(L"enableLyrics") != 0;
    next.lyricsOnlineLookup = Wh_GetIntSetting(L"lyricsOnlineLookup") != 0;
    next.youtubeMusicLyrics = Wh_GetIntSetting(L"youtubeMusicLyrics") != 0;
    next.enableNeteaseLyrics = (getStr(L"neteaseLyricsMode") != L"off");
    next.preferRomanizedLyrics = (getStr(L"lyricsScript") != L"original");
    next.convertLyrics = next.preferRomanizedLyrics &&
                         Wh_GetIntSetting(L"convertLyrics") != 0;
    next.musixmatchToken = TrimWide(getStr(L"musixmatchToken"));
    next.lyricsDragSeek = Wh_GetIntSetting(L"lyricsDragSeek") != 0;
    next.lyricsDragThresholdPx =
        std::clamp(Wh_GetIntSetting(L"lyricsDragThresholdPx"), 12, 120);
    next.lyricsWheelSeek = Wh_GetIntSetting(L"lyricsWheelSeek") != 0;
    next.lyricsMaxWidth =
        std::clamp(Wh_GetIntSetting(L"lyricsMaxWidth"), 160, 800);
    next.lyricsFontSize =
        std::clamp(Wh_GetIntSetting(L"lyricsFontSize"), 10, 22);

    next.playerMaxWidth =
        std::clamp(Wh_GetIntSetting(L"playerMaxWidth"), 160, 600);
    next.showAlbumArt = Wh_GetIntSetting(L"showAlbumArt") != 0;
    next.fetchArtworkOnline = (getStr(L"artworkOnlineMode") != L"off");
    next.showArtist = Wh_GetIntSetting(L"showArtist") != 0;
    next.showTaskbarSeek10 = (getStr(L"taskbarSeek10Mode") != L"popup_only");
    Wh_Log(L"Better Media Player: Settings enableLyrics=%d lyricsOnline=%d netease=%d showArt=%d artOnline=%d",
           next.enableLyrics ? 1 : 0, next.lyricsOnlineLookup ? 1 : 0,
           next.enableNeteaseLyrics ? 1 : 0, next.showAlbumArt ? 1 : 0,
           next.fetchArtworkOnline ? 1 : 0);

    auto bg = getStr(L"backgroundStyle");
    if (bg == L"pill") next.backgroundStyle = BgStyle::Pill;
    else if (bg == L"transparent") next.backgroundStyle = BgStyle::Transparent;
    else next.backgroundStyle = BgStyle::Subtle;

    {
        std::lock_guard<std::mutex> lock(g_settingsMutex);
        g_settings = std::move(next);
    }
}

}  // namespace

// ============================================================================
// Windhawk Entrypoints
// ============================================================================

BOOL Wh_ModInit() {
    Wh_Log(L"Better Media Player: Wh_ModInit");

    // The DLL can still be loaded from an earlier run (see Wh_ModUninit).
    // Threads of that run must be gone before the state is reset.
    for (int i = 0; g_modThreads.load(std::memory_order_acquire) > 0; i++) {
        if (i >= 200) {
            Wh_Log(L"Better Media Player: The previous run is still stopping");
            return FALSE;
        }
        Sleep(50);
    }
    g_unloading.store(false);
    g_unloadIncomplete.store(false);
    g_taskbarViewDllLoaded.store(false);
    g_backendStarted.store(false);

    LoadSettings();

    g_stopEvent = CreateEventW(nullptr, TRUE, FALSE, nullptr);
    g_workerWakeEvent = CreateEventW(nullptr, FALSE, FALSE, nullptr);
    if (!g_stopEvent || !g_workerWakeEvent) {
        Wh_Log(L"Better Media Player: Failed to create events");
        return FALSE;
    }

    if (!HookTaskbarDllSymbols()) {
        Wh_Log(L"Better Media Player: Failed to hook taskbar.dll symbols");
        return FALSE;
    }

    if (HMODULE taskbarViewModule = GetTaskbarViewModuleHandle()) {
        if (!HookTaskbarViewDllSymbols(taskbarViewModule)) return FALSE;
        g_taskbarViewDllLoaded.store(true, std::memory_order_release);
    } else if (HMODULE kb = GetModuleHandleW(L"kernelbase.dll")) {
        if (auto pLoad = reinterpret_cast<LoadLibraryExW_t>(
                GetProcAddress(kb, "LoadLibraryExW"))) {
            WindhawkUtils::SetFunctionHook(pLoad, LoadLibraryExW_Hook,
                                           &LoadLibraryExW_Original);
        }
    }

    return TRUE;
}

void Wh_ModAfterInit() {
    Wh_Log(L"Better Media Player: Wh_ModAfterInit");

    if (!g_taskbarViewDllLoaded.load(std::memory_order_acquire)) {
        if (HMODULE taskbarViewModule = GetTaskbarViewModuleHandle()) {
            TryHookTaskbarViewModule(taskbarViewModule);
        }
    }

    // The media backend (coordinator, WinEvent thread, browser bridge) starts
    // from EnsureTaskbarUiCreated, i.e. only in the process that actually owns
    // a taskbar.
    ApplyToAllTaskbars();
}

void Wh_ModBeforeUninit() {
    Wh_Log(L"Better Media Player: Wh_ModBeforeUninit");
    g_unloading.store(true, std::memory_order_release);

    // Stop the threads first (the WinEvent thread removes its own hooks), then
    // take the widgets off every taskbar while the function hooks still exist.
    StopBackend();
    ApplyToAllTaskbars();
}

void Wh_ModUninit() {
    Wh_Log(L"Better Media Player: Wh_ModUninit");

    // Background tasks hold their own module reference, so they are safe even
    // if they outlive this wait; SMTC callbacks do not, so they are waited for.
    const ULONGLONG deadline = GetTickCount64() + 6000;
    while ((g_backgroundTasks.load(std::memory_order_acquire) > 0 ||
            g_callbacksInFlight.load(std::memory_order_acquire) > 0) &&
           GetTickCount64() < deadline) {
        Sleep(15);
    }
    // The hooks are gone. Undo whatever one of them still set up meanwhile.
    ApplyToAllTaskbars();
    const bool tasksPending =
        g_backgroundTasks.load(std::memory_order_acquire) > 0;
    const bool callbacksPending =
        g_callbacksInFlight.load(std::memory_order_acquire) > 0;

    // Nothing enqueues anymore; flush what is already queued on the taskbar
    // threads, then drop the dispatcher references.
    bool drained = DrainTaskbarDispatchers();

    // XAML releases the widgets' event handlers with a delay (a popup only
    // after its closing animation): wait until it holds none of them anymore.
    while (g_liveCallbacks.load(std::memory_order_acquire) > 0 &&
           GetTickCount64() < deadline) {
        Sleep(15);
    }
    const int liveCallbacks = g_liveCallbacks.load(std::memory_order_acquire);
    // The last one may still be returning on a taskbar thread.
    drained = DrainTaskbarDispatchers() && drained;
    ClearAllDispatchTargets();

    if (callbacksPending || liveCallbacks > 0 || !drained) {
        Wh_Log(L"Better Media Player: Unload not quiescent (callbacks=%d "
               L"live=%d drained=%d), keeping the module loaded",
               callbacksPending ? 1 : 0, liveCallbacks, drained ? 1 : 0);
        PinThisModule();
        return;
    }
    if (tasksPending || g_unloadIncomplete.load(std::memory_order_acquire)) {
        // Some thread is still finishing: leave the handles it may use open.
        Wh_Log(L"Better Media Player: Background work still finishing");
        return;
    }

    CloseHttpSessions();
    CloseHandle(g_workerWakeEvent);
    g_workerWakeEvent = nullptr;
    CloseHandle(g_stopEvent);
    g_stopEvent = nullptr;
}

void Wh_ModSettingsChanged() {
    Wh_Log(L"Better Media Player: Wh_ModSettingsChanged");
    auto lyricsOptions = [] {
        Settings s = GetSettingsSnapshot();
        return std::make_tuple(s.enableLyrics, s.lyricsOnlineLookup,
                               s.youtubeMusicLyrics, s.enableNeteaseLyrics,
                               s.preferRomanizedLyrics,
                               s.convertLyrics,
                               s.musixmatchToken);
    };
    const auto lyricsBefore = lyricsOptions();
    LoadSettings();
    // Also for the song that is playing now, not only for the next one.
    if (lyricsOptions() != lyricsBefore) RefetchLyricsForCurrentTrack();
    SyncBrowserBridgeWithSettings();

    {
        std::lock_guard<std::mutex> lock(g_stateMutex);
        g_mediaState.version = ++g_nextVersion;
    }
    WakeCoordinator();
    ApplyToAllTaskbars();
}
