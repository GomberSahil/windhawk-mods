// ==WindhawkMod==
// @id              better-taskbar
// @name            Better Taskbar
// @description     Customize the Windows 11 taskbar background color and Windows Start logo color
// @version         1.0.0
// @include         explorer.exe
// @architecture    x86-64
// @compilerOptions -lole32 -loleaut32 -lruntimeobject
// ==/WindhawkMod==

// ==WindhawkModReadme==
/*
# Better Taskbar

A lightweight, event-driven Windhawk mod to customize the Windows 11 taskbar
background and Windows Start logo colors with zero polling and zero per-frame
overhead.

## Features

- **Custom Windows Start Logo Color**: Customize the Start button Windows logo
  with any hex color (`#RRGGBB` or `#AARRGGBB`) and opacity, defaulting to
  vibrant yellow (`#FFFF00`). Preserves hover and click animations.
- **Custom Taskbar Background Color**: Customize the taskbar fill color and
  opacity across primary and secondary monitors, defaulting to pure black
  (`#000000`).
- **Taskbar Top Border Control**: Hide the default 1px top hairline border,
  customize its color, or keep the Windows default.
- **Multi-Monitor & Theme Aware**: Automatically handles primary and secondary
  taskbars, monitor connect/disconnect, Windows Light/Dark theme switches,
  and live setting updates, with full restoration when disabled.

Only Windows 11 is supported.
*/
// ==/WindhawkModReadme==

// ==WindhawkModSettings==
/*
- logoEnabled: true
  $name: Customize Windows logo color
  $description: Enable custom coloring for the Start button Windows logo.
- logoColor: "#FFFF00"
  $name: Windows logo color
  $description: >-
    Hex color (#RRGGBB or #AARRGGBB) or basic color name (e.g. yellow, white,
    cyan). Default is #FFFF00 (yellow).
- logoOpacity: 100
  $name: Windows logo opacity (%)
  $description: Opacity of the Windows logo from 0 to 100.
- logoShading: exact
  $name: Windows logo shading
  $description: >-
    Choose whether all panes use the exact target color or preserve subtle
    pane depth shading.
  $options:
  - exact: Exact color (recommended)
  - shaded: Subtle pane shading
- taskbarEnabled: true
  $name: Customize taskbar background color
  $description: Enable custom background color for the Windows 11 taskbar.
- taskbarColor: "#000000"
  $name: Taskbar background color
  $description: >-
    Hex color (#RRGGBB or #AARRGGBB) or basic color name (e.g. black).
    Default is #000000 (black).
- taskbarOpacity: 100
  $name: Taskbar background opacity (%)
  $description: >-
    Opacity of the taskbar background from 0 to 100. 100 makes it solid; lower
    values blend with Windows backdrop.
- taskbarBorderMode: hidden
  $name: Taskbar top border
  $description: Controls the thin 1px border line at the top edge of the taskbar.
  $options:
  - hidden: Hidden
  - custom: Custom color
  - original: Windows default
- taskbarBorderColor: "#262626"
  $name: Custom top border color
  $description: Hex color (#RRGGBB or #AARRGGBB) used when top border is set to Custom color.
- styleSecondaryTaskbars: true
  $name: Apply to secondary monitor taskbars
  $description: >-
    Also apply the custom taskbar background and Start logo color to taskbars
    on additional monitors.
*/
// ==/WindhawkModSettings==

#include <windhawk_utils.h>

#include <algorithm>
#include <atomic>
#include <cmath>
#include <cstdint>
#include <cwctype>
#include <functional>
#include <list>
#include <mutex>
#include <optional>
#include <string>
#include <string_view>
#include <vector>

#undef GetCurrentTime

#include <winrt/Windows.Foundation.Collections.h>
#include <winrt/Windows.System.h>
#include <winrt/Windows.UI.Composition.h>
#include <winrt/Windows.UI.Core.h>
#include <winrt/Windows.UI.ViewManagement.h>
#include <winrt/Windows.UI.Xaml.Automation.h>
#include <winrt/Windows.UI.Xaml.Hosting.h>
#include <winrt/Windows.UI.Xaml.Media.h>
#include <winrt/Windows.UI.Xaml.Shapes.h>
#include <winrt/Windows.UI.Xaml.h>
#include <winrt/base.h>

using namespace winrt::Windows::UI::Xaml;

namespace Composition = winrt::Windows::UI::Composition;
namespace ViewManagement = winrt::Windows::UI::ViewManagement;

namespace {

enum class LogoShadingMode {
    Exact,
    Shaded,
};

enum class BorderMode {
    Hidden,
    Custom,
    Original,
};

struct Settings {
    bool logoEnabled = true;
    winrt::Windows::UI::Color logoColor{255, 255, 255, 0};
    double logoOpacity = 1.0;
    LogoShadingMode logoShading = LogoShadingMode::Exact;

    bool taskbarEnabled = true;
    winrt::Windows::UI::Color taskbarColor{255, 0, 0, 0};
    double taskbarOpacity = 1.0;
    BorderMode taskbarBorderMode = BorderMode::Hidden;
    winrt::Windows::UI::Color taskbarBorderColor{255, 38, 38, 38};

    bool styleSecondaryTaskbars = true;
};

Settings g_settings;
std::mutex g_settingsMutex;

std::atomic<bool> g_taskbarViewDllLoaded{false};
std::atomic<bool> g_unloading{false};
std::atomic<bool> g_colorAnimationHooked{false};
std::atomic<int> g_loadLibraryCallsInFlight{0};

// Live copies of all lambdas handed to Windows (event handlers, property
// callbacks, queued dispatcher calls). Their code is in this DLL, so the DLL
// must stay mapped until the last copy is destroyed.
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

struct ScopedFlag {
    explicit ScopedFlag(bool& flag) : flag_(flag) { flag_ = true; }
    ~ScopedFlag() { flag_ = false; }
    ScopedFlag(ScopedFlag const&) = delete;
    ScopedFlag& operator=(ScopedFlag const&) = delete;

   private:
    bool& flag_;
};

// Tracked per taskbar UI thread to guarantee single-threaded XAML/WinRT access
// and avoid COM releases during DLL_PROCESS_DETACH.
struct TrackedRect {
    winrt::weak_ref<Shapes::Rectangle> rect{nullptr};
    winrt::Windows::Foundation::IInspectable originalValue{nullptr};
    winrt::Windows::Foundation::IInspectable appliedValue{nullptr};
    int64_t fillChangedToken = 0;
    bool hasOriginalValue = false;
    bool isApplying = false;
    bool reapplyQueued = false;
    ULONGLONG burstWindowStartTick = 0;
    int burstCount = 0;
};

struct TrackedStrokeRect {
    winrt::weak_ref<Shapes::Rectangle> rect{nullptr};
    winrt::Windows::Foundation::IInspectable originalFill{nullptr};
    winrt::Windows::Foundation::IInspectable appliedFill{nullptr};
    std::optional<Visibility> originalVisibility;
    int64_t visibilityChangedToken = 0;
    int64_t fillChangedToken = 0;
    bool hasOriginalFill = false;
    bool modifiedFill = false;
    bool modifiedVisibility = false;
    bool isApplying = false;
    bool reapplyQueued = false;
};

struct ThreadXamlState {
    ViewManagement::UISettings uiSettings{nullptr};
    winrt::event_token colorValuesChangedToken{};
    winrt::event_token advancedEffectsChangedToken{};

    std::list<FrameworkElement::Loaded_revoker> pendingLoadedRevokers;
    std::vector<TrackedRect> backgroundFills;
    std::vector<TrackedStrokeRect> backgroundStrokes;

    Media::SolidColorBrush cachedBgBrush{nullptr};
    winrt::Windows::UI::Color cachedBgColor{};
    bool hasCachedBgBrush = false;

    Media::SolidColorBrush cachedBorderBrush{nullptr};
    winrt::Windows::UI::Color cachedBorderColor{};
    bool hasCachedBorderBrush = false;

    bool applyQueued = false;

    DispatcherTimer retryTimer{nullptr};
    winrt::event_token retryTimerToken{};
};

// Never let thread_local WinRT destructors run during process shutdown/detach.
[[clang::no_destroy]] thread_local std::optional<ThreadXamlState> t_xamlState;

ThreadXamlState& GetThreadXamlState() {
    if (!t_xamlState.has_value()) {
        t_xamlState.emplace();
    }
    return *t_xamlState;
}

Settings GetSettingsSnapshot() {
    std::lock_guard<std::mutex> lock(g_settingsMutex);
    return g_settings;
}

struct HslColor {
    double hue;         // [0, 360)
    double saturation;  // [0, 1]
    double lightness;   // [0, 1]
};

HslColor RgbToHsl(winrt::Windows::UI::Color color) {
    double r = color.R / 255.0;
    double g = color.G / 255.0;
    double b = color.B / 255.0;

    double maxVal = std::max({r, g, b});
    double minVal = std::min({r, g, b});
    double delta = maxVal - minVal;

    HslColor hsl{
        .hue = 0.0,
        .saturation = 0.0,
        .lightness = (maxVal + minVal) / 2.0,
    };

    if (delta > 0.0) {
        hsl.saturation = delta / (1.0 - std::abs(2.0 * hsl.lightness - 1.0));

        if (maxVal == r) {
            hsl.hue = (g - b) / delta;
        } else if (maxVal == g) {
            hsl.hue = (b - r) / delta + 2.0;
        } else {
            hsl.hue = (r - g) / delta + 4.0;
        }

        hsl.hue *= 60.0;
        if (hsl.hue < 0.0) {
            hsl.hue += 360.0;
        }
    }

    return hsl;
}

winrt::Windows::UI::Color HslToRgb(HslColor hsl, uint8_t alpha) {
    double c = (1.0 - std::abs(2.0 * hsl.lightness - 1.0)) * hsl.saturation;
    double h = hsl.hue / 60.0;
    double x = c * (1.0 - std::abs(std::fmod(h, 2.0) - 1.0));
    double m = hsl.lightness - c / 2.0;

    double r = 0.0;
    double g = 0.0;
    double b = 0.0;
    if (h < 1.0) {
        r = c;
        g = x;
    } else if (h < 2.0) {
        r = x;
        g = c;
    } else if (h < 3.0) {
        g = c;
        b = x;
    } else if (h < 4.0) {
        g = x;
        b = c;
    } else if (h < 5.0) {
        r = x;
        b = c;
    } else {
        r = c;
        b = x;
    }

    auto toByte = [m](double value) -> uint8_t {
        return static_cast<uint8_t>(
            std::lround(std::clamp(value + m, 0.0, 1.0) * 255.0));
    };

    return {alpha, toByte(r), toByte(g), toByte(b)};
}

std::wstring TrimWhitespace(std::wstring_view sv) {
    size_t start = 0;
    while (start < sv.size() && std::iswspace(sv[start])) {
        start++;
    }
    size_t end = sv.size();
    while (end > start && std::iswspace(sv[end - 1])) {
        end--;
    }
    return std::wstring(sv.substr(start, end - start));
}

int HexDigitValue(WCHAR ch) {
    if (ch >= L'0' && ch <= L'9') return ch - L'0';
    if (ch >= L'a' && ch <= L'f') return ch - L'a' + 10;
    if (ch >= L'A' && ch <= L'F') return ch - L'A' + 10;
    return -1;
}

bool ParseColorString(std::wstring_view raw,
                      winrt::Windows::UI::Color fallback,
                      winrt::Windows::UI::Color* outColor) {
    std::wstring s = TrimWhitespace(raw);
    for (WCHAR& ch : s) {
        ch = static_cast<WCHAR>(std::towlower(ch));
    }

    struct NamedColor {
        PCWSTR name;
        winrt::Windows::UI::Color color;
    };
    static constexpr NamedColor kNamedColors[] = {
        {L"black", {255, 0, 0, 0}},
        {L"white", {255, 255, 255, 255}},
        {L"yellow", {255, 255, 255, 0}},
        {L"gold", {255, 255, 215, 0}},
        {L"red", {255, 255, 0, 0}},
        {L"green", {255, 0, 128, 0}},
        {L"lime", {255, 0, 255, 0}},
        {L"blue", {255, 0, 120, 212}},
        {L"cyan", {255, 0, 255, 255}},
        {L"orange", {255, 255, 165, 0}},
        {L"purple", {255, 128, 0, 128}},
        {L"pink", {255, 255, 105, 180}},
        {L"transparent", {0, 0, 0, 0}},
    };

    for (const auto& entry : kNamedColors) {
        if (s == entry.name) {
            *outColor = entry.color;
            return true;
        }
    }

    if (!s.empty() && s[0] == L'#') {
        s.erase(0, 1);
    } else if (s.rfind(L"0x", 0) == 0) {
        s.erase(0, 2);
    }

    auto parseByte = [](WCHAR hi, WCHAR lo, uint8_t* out) -> bool {
        int h = HexDigitValue(hi);
        int l = HexDigitValue(lo);
        if (h < 0 || l < 0) return false;
        *out = static_cast<uint8_t>((h << 4) | l);
        return true;
    };

    if (s.size() == 3) {
        uint8_t r = 0, g = 0, b = 0;
        if (parseByte(s[0], s[0], &r) && parseByte(s[1], s[1], &g) &&
            parseByte(s[2], s[2], &b)) {
            *outColor = {255, r, g, b};
            return true;
        }
    } else if (s.size() == 6) {
        uint8_t r = 0, g = 0, b = 0;
        if (parseByte(s[0], s[1], &r) && parseByte(s[2], s[3], &g) &&
            parseByte(s[4], s[5], &b)) {
            *outColor = {255, r, g, b};
            return true;
        }
    } else if (s.size() == 8) {
        uint8_t a = 255, r = 0, g = 0, b = 0;
        if (parseByte(s[0], s[1], &a) && parseByte(s[2], s[3], &r) &&
            parseByte(s[4], s[5], &g) && parseByte(s[6], s[7], &b)) {
            *outColor = {a, r, g, b};
            return true;
        }
    }

    *outColor = fallback;
    return false;
}

winrt::Windows::UI::Color ApplyOpacity(winrt::Windows::UI::Color base,
                                       double opacityScale) {
    uint8_t a = static_cast<uint8_t>(std::lround(
        std::clamp(base.A / 255.0 * opacityScale, 0.0, 1.0) * 255.0));
    return {a, base.R, base.G, base.B};
}

winrt::Windows::UI::Color TransformLogoColor(
    winrt::Windows::UI::Color origColor,
    Settings const& settings) {
    uint8_t effectiveAlpha = static_cast<uint8_t>(std::lround(
        std::clamp((origColor.A / 255.0) * (settings.logoColor.A / 255.0) *
                       settings.logoOpacity,
                   0.0, 1.0) *
        255.0));

    if (effectiveAlpha == 0) {
        return {0, settings.logoColor.R, settings.logoColor.G,
                settings.logoColor.B};
    }

    if (settings.logoShading == LogoShadingMode::Exact) {
        return {effectiveAlpha, settings.logoColor.R, settings.logoColor.G,
                settings.logoColor.B};
    }

    // Subtle shading preserves mild depth across panes while staying faithful
    // to target brightness in both Dark and Light Windows themes.
    HslColor targetHsl = RgbToHsl(settings.logoColor);
    if (targetHsl.lightness <= 0.04 || targetHsl.lightness >= 0.96) {
        return {effectiveAlpha, settings.logoColor.R, settings.logoColor.G,
                settings.logoColor.B};
    }

    HslColor origHsl = RgbToHsl(origColor);
    double shadedLightness = std::clamp(
        targetHsl.lightness + (origHsl.lightness - 0.52) * 0.30, 0.06, 0.96);

    HslColor resultHsl{
        .hue = targetHsl.hue,
        .saturation = targetHsl.saturation,
        .lightness = shadedLightness,
    };
    return HslToRgb(resultHsl, effectiveAlpha);
}

// Forward declarations.
void ApplySettingsOnCurrentThread();
void QueueApplyOnCurrentThread();
void ScheduleDelayedApply();
void StopUiSettingsTracking(ThreadXamlState& state);

void EnsureUiSettingsTracked() {
    auto& state = GetThreadXamlState();
    if (state.uiSettings) {
        return;
    }

    auto dispatcherQueue =
        winrt::Windows::System::DispatcherQueue::GetForCurrentThread();
    if (!dispatcherQueue) {
        return;
    }

    try {
        state.uiSettings = ViewManagement::UISettings();

        // Both events are raised on background threads.
        auto onChanged = [dispatcherQueue](auto&&, auto&&) {
            if (g_unloading.load(std::memory_order_acquire)) {
                return;
            }
            dispatcherQueue.TryEnqueue(
                Tracked([] { QueueApplyOnCurrentThread(); }));
        };
        state.colorValuesChangedToken =
            state.uiSettings.ColorValuesChanged(Tracked(onChanged));
        state.advancedEffectsChangedToken =
            state.uiSettings.AdvancedEffectsEnabledChanged(Tracked(onChanged));
    } catch (winrt::hresult_error const& ex) {
        Wh_Log(L"EnsureUiSettingsTracked error 0x%08X", ex.code());
        StopUiSettingsTracking(state);
    }
}

void StopUiSettingsTracking(ThreadXamlState& state) {
    if (!state.uiSettings) {
        return;
    }
    try {
        if (state.colorValuesChangedToken) {
            state.uiSettings.ColorValuesChanged(state.colorValuesChangedToken);
        }
        if (state.advancedEffectsChangedToken) {
            state.uiSettings.AdvancedEffectsEnabledChanged(
                state.advancedEffectsChangedToken);
        }
    } catch (winrt::hresult_error const&) {
    }
    state.colorValuesChangedToken = {};
    state.advancedEffectsChangedToken = {};
    state.uiSettings = nullptr;
}

// ============================================================================
// XAML Visual Tree Helpers
// ============================================================================

FrameworkElement EnumChildElements(
    FrameworkElement const& element,
    std::function<bool(FrameworkElement const&)> const& callback) {
    try {
        int count = Media::VisualTreeHelper::GetChildrenCount(element);
        for (int i = 0; i < count; i++) {
            auto child = Media::VisualTreeHelper::GetChild(element, i)
                             .try_as<FrameworkElement>();
            if (!child) {
                continue;
            }
            if (callback(child)) {
                return child;
            }
        }
    } catch (winrt::hresult_error const&) {
    }
    return nullptr;
}

FrameworkElement FindChildByName(FrameworkElement const& element, PCWSTR name) {
    return EnumChildElements(element, [name](FrameworkElement const& child) {
        return child.Name() == name;
    });
}

FrameworkElement FindChildByClassName(FrameworkElement const& element,
                                      PCWSTR className) {
    return EnumChildElements(element,
                             [className](FrameworkElement const& child) {
                                 return winrt::get_class_name(child) ==
                                        className;
                             });
}

FrameworkElement FindDescendant(
    FrameworkElement const& element,
    std::function<bool(FrameworkElement const&)> const& predicate) {
    FrameworkElement result = nullptr;
    EnumChildElements(element,
                      [&predicate, &result](FrameworkElement const& child) {
                          result = predicate(child)
                                       ? child
                                       : FindDescendant(child, predicate);
                          return !!result;
                      });
    return result;
}

void CollectDescendants(
    FrameworkElement const& element,
    std::function<bool(FrameworkElement const&)> const& predicate,
    std::vector<FrameworkElement>& results) {
    try {
        int count = Media::VisualTreeHelper::GetChildrenCount(element);
        for (int i = 0; i < count; i++) {
            auto child = Media::VisualTreeHelper::GetChild(element, i)
                             .try_as<FrameworkElement>();
            if (!child) {
                continue;
            }
            if (predicate(child)) {
                results.push_back(child);
            } else {
                CollectDescendants(child, predicate, results);
            }
        }
    } catch (winrt::hresult_error const&) {
    }
}

FrameworkElement FindDescendantByName(FrameworkElement const& element,
                                      PCWSTR name) {
    return FindDescendant(element, [name](FrameworkElement const& child) {
        return child.Name() == name;
    });
}

bool IsStartButton(FrameworkElement const& element) {
    if (!element) {
        return false;
    }
    try {
        return winrt::get_class_name(element) ==
                   L"Taskbar.ExperienceToggleButton" &&
               Automation::AutomationProperties::GetAutomationId(element) ==
                   L"StartButton";
    } catch (winrt::hresult_error const&) {
        return false;
    }
}

// ============================================================================
// Start Button Logo Colorization (Composition & KeyFrame Animation Hooks)
// ============================================================================

thread_local bool t_creatingIconAnimations = false;

using IColorKeyFrameAnimation_InsertKeyFrame_t =
    HRESULT(WINAPI*)(void* pThis,
                     float normalizedProgressKey,
                     winrt::Windows::UI::Color value);
IColorKeyFrameAnimation_InsertKeyFrame_t
    IColorKeyFrameAnimation_InsertKeyFrame_Original;

HRESULT WINAPI
IColorKeyFrameAnimation_InsertKeyFrame_Hook(void* pThis,
                                            float normalizedProgressKey,
                                            winrt::Windows::UI::Color value) {
    if (t_creatingIconAnimations && !g_unloading.load(std::memory_order_acquire)) {
        Settings settings = GetSettingsSnapshot();
        if (settings.logoEnabled) {
            value = TransformLogoColor(value, settings);
        }
    }
    return IColorKeyFrameAnimation_InsertKeyFrame_Original(
        pThis, normalizedProgressKey, value);
}

using IColorKeyFrameAnimation_InsertKeyFrameWithEasingFunction_t =
    HRESULT(WINAPI*)(void* pThis,
                     float normalizedProgressKey,
                     winrt::Windows::UI::Color value,
                     void* easingFunction);
IColorKeyFrameAnimation_InsertKeyFrameWithEasingFunction_t
    IColorKeyFrameAnimation_InsertKeyFrameWithEasingFunction_Original;

HRESULT WINAPI IColorKeyFrameAnimation_InsertKeyFrameWithEasingFunction_Hook(
    void* pThis,
    float normalizedProgressKey,
    winrt::Windows::UI::Color value,
    void* easingFunction) {
    if (t_creatingIconAnimations && !g_unloading.load(std::memory_order_acquire)) {
        Settings settings = GetSettingsSnapshot();
        if (settings.logoEnabled) {
            value = TransformLogoColor(value, settings);
        }
    }
    return IColorKeyFrameAnimation_InsertKeyFrameWithEasingFunction_Original(
        pThis, normalizedProgressKey, value, easingFunction);
}

// IInspectable (6) + InterpolationColorSpace get/set (2) = indices 8 and 9.
constexpr int kInsertKeyFrameVtableIndex = 8;
constexpr int kInsertKeyFrameWithEasingFunctionVtableIndex = 9;

void EnsureColorKeyFrameAnimationHooked(UIElement const& element) {
    if (g_unloading.load(std::memory_order_acquire) ||
        g_colorAnimationHooked.exchange(true)) {
        return;
    }

    try {
        auto compositor =
            Hosting::ElementCompositionPreview::GetElementVisual(element)
                .Compositor();
        auto anim = compositor.CreateColorKeyFrameAnimation();
        void** vtable = *(void***)winrt::get_abi(anim);

        WindhawkUtils::SetFunctionHook(
            (IColorKeyFrameAnimation_InsertKeyFrame_t)
                vtable[kInsertKeyFrameVtableIndex],
            IColorKeyFrameAnimation_InsertKeyFrame_Hook,
            &IColorKeyFrameAnimation_InsertKeyFrame_Original);

        WindhawkUtils::SetFunctionHook(
            (IColorKeyFrameAnimation_InsertKeyFrameWithEasingFunction_t)
                vtable[kInsertKeyFrameWithEasingFunctionVtableIndex],
            IColorKeyFrameAnimation_InsertKeyFrameWithEasingFunction_Hook,
            &IColorKeyFrameAnimation_InsertKeyFrameWithEasingFunction_Original);

        Wh_ApplyHookOperations();
    } catch (winrt::hresult_error const& ex) {
        g_colorAnimationHooked.store(false);
        Wh_Log(L"EnsureColorKeyFrameAnimationHooked error 0x%08X", ex.code());
    }
}

constexpr PCWSTR kOriginalColorProperty = L"BetterTaskbarOriginalColor";

winrt::Windows::UI::Color ComputeTargetOrOriginalColor(
    Composition::CompositionObject const& colorOwner,
    winrt::Windows::UI::Color currentColor,
    Settings const& settings,
    bool customize) {
    auto properties = colorOwner.Properties();

    winrt::Windows::UI::Color originalColor{};
    if (properties.TryGetColor(kOriginalColorProperty, originalColor) !=
        Composition::CompositionGetValueStatus::Succeeded) {
        originalColor = currentColor;
        properties.InsertColor(kOriginalColorProperty, originalColor);
    }

    if (!customize) {
        return originalColor;
    }
    return TransformLogoColor(originalColor, settings);
}

void ApplyCompositionBrushColor(Composition::CompositionBrush const& brush,
                                Settings const& settings,
                                bool customize) {
    if (auto colorBrush = brush.try_as<Composition::CompositionColorBrush>()) {
        colorBrush.Color(ComputeTargetOrOriginalColor(
            colorBrush, colorBrush.Color(), settings, customize));
        return;
    }

    if (auto gradientBrush =
            brush.try_as<Composition::CompositionGradientBrush>()) {
        for (const auto& stop : gradientBrush.ColorStops()) {
            stop.Color(ComputeTargetOrOriginalColor(stop, stop.Color(), settings,
                                                    customize));
        }
    }
}

void EnumShapeBrushes(
    Composition::CompositionShape const& shape,
    std::function<void(Composition::CompositionBrush const&)> const& cb) {
    if (auto container =
            shape.try_as<Composition::CompositionContainerShape>()) {
        for (const auto& child : container.Shapes()) {
            EnumShapeBrushes(child, cb);
        }
        return;
    }

    if (auto sprite = shape.try_as<Composition::CompositionSpriteShape>()) {
        if (auto fill = sprite.FillBrush()) {
            cb(fill);
        }
        if (auto stroke = sprite.StrokeBrush()) {
            cb(stroke);
        }
    }
}

void EnumVisualBrushes(
    Composition::Visual const& visual,
    std::function<void(Composition::CompositionBrush const&)> const& cb) {
    if (auto shapeVisual = visual.try_as<Composition::ShapeVisual>()) {
        for (const auto& shape : shapeVisual.Shapes()) {
            EnumShapeBrushes(shape, cb);
        }
    }

    if (auto containerVisual = visual.try_as<Composition::ContainerVisual>()) {
        for (const auto& child : containerVisual.Children()) {
            EnumVisualBrushes(child, cb);
        }
    }
}

FrameworkElement FindStartButtonIcon(FrameworkElement const& startButton) {
    return FindDescendantByName(startButton, L"Icon");
}

void ApplyIconColors(FrameworkElement const& icon, bool customize) {
    try {
        EnsureColorKeyFrameAnimationHooked(icon);

        auto visual =
            Hosting::ElementCompositionPreview::GetElementChildVisual(icon);
        if (!visual) {
            return;
        }

        Settings settings = GetSettingsSnapshot();
        bool shouldCustomize = customize && settings.logoEnabled &&
                               !g_unloading.load(std::memory_order_acquire);

        EnumVisualBrushes(
            visual, [&](Composition::CompositionBrush const& brush) {
                ApplyCompositionBrushColor(brush, settings, shouldCustomize);
            });
    } catch (winrt::hresult_error const& ex) {
        Wh_Log(L"ApplyIconColors error 0x%08X", ex.code());
    }
}

void ApplyStartButtonLogo(FrameworkElement const& startButton, bool customize) {
    if (auto icon = FindStartButtonIcon(startButton)) {
        ApplyIconColors(icon, customize);
    }
}

// ============================================================================
// Taskbar Background & Border Customization
// ============================================================================

Media::SolidColorBrush GetOrCreateBackgroundBrush(
    winrt::Windows::UI::Color color) {
    auto& state = GetThreadXamlState();
    if (!state.hasCachedBgBrush || !state.cachedBgBrush ||
        state.cachedBgColor != color) {
        state.cachedBgBrush = Media::SolidColorBrush(color);
        state.cachedBgColor = color;
        state.hasCachedBgBrush = true;
    }
    return state.cachedBgBrush;
}

Media::SolidColorBrush GetOrCreateBorderBrush(winrt::Windows::UI::Color color) {
    auto& state = GetThreadXamlState();
    if (!state.hasCachedBorderBrush || !state.cachedBorderBrush ||
        state.cachedBorderColor != color) {
        state.cachedBorderBrush = Media::SolidColorBrush(color);
        state.cachedBorderColor = color;
        state.hasCachedBorderBrush = true;
    }
    return state.cachedBorderBrush;
}

void PruneDeadTrackedRects(ThreadXamlState& state) {
    std::erase_if(state.backgroundFills, [](TrackedRect const& item) {
        return !item.rect.get();
    });
    std::erase_if(state.backgroundStrokes, [](TrackedStrokeRect const& item) {
        return !item.rect.get();
    });
}

TrackedRect* FindOrAddTrackedFill(Shapes::Rectangle const& rect) {
    auto& state = GetThreadXamlState();
    PruneDeadTrackedRects(state);

    for (auto& entry : state.backgroundFills) {
        if (auto existing = entry.rect.get()) {
            if (existing == rect) {
                return &entry;
            }
        }
    }

    state.backgroundFills.push_back(TrackedRect{});
    TrackedRect& entry = state.backgroundFills.back();
    entry.rect = rect;

    winrt::weak_ref<Shapes::Rectangle> weakRect = rect;
    entry.fillChangedToken = rect.RegisterPropertyChangedCallback(
        Shapes::Shape::FillProperty(),
        Tracked([weakRect](DependencyObject const&, DependencyProperty const&) {
            if (g_unloading.load(std::memory_order_acquire)) {
                return;
            }
            auto r = weakRect.get();
            if (!r) {
                return;
            }

            auto& threadState = GetThreadXamlState();
            TrackedRect* found = nullptr;
            for (auto& item : threadState.backgroundFills) {
                if (auto live = item.rect.get()) {
                    if (live == r) {
                        found = &item;
                        break;
                    }
                }
            }
            if (!found || found->isApplying) {
                return;
            }

            Settings settings = GetSettingsSnapshot();
            if (!settings.taskbarEnabled) {
                return;
            }

            auto local = r.ReadLocalValue(Shapes::Shape::FillProperty());
            if (found->appliedValue && local == found->appliedValue) {
                return;
            }

            // Windows (theme switch, accent toggle, OnApplyTemplate) updated
            // the native fill. Save it for clean restore and schedule re-apply.
            found->originalValue = local;
            found->hasOriginalValue = true;

            if (found->reapplyQueued) {
                return;
            }

            // Guard against external rapid ping-ponging without dropping forever.
            ULONGLONG now = GetTickCount64();
            if (now - found->burstWindowStartTick > 250) {
                found->burstWindowStartTick = now;
                found->burstCount = 1;
            } else {
                found->burstCount++;
                if (found->burstCount > 20) {
                    // Something else keeps changing it: try again when it calms
                    // down, so the native fill does not stay visible.
                    ScheduleDelayedApply();
                    return;
                }
            }

            auto dq =
                winrt::Windows::System::DispatcherQueue::GetForCurrentThread();
            if (!dq) {
                return;
            }

            found->reapplyQueued = dq.TryEnqueue(Tracked([weakRect]() {
                if (g_unloading.load(std::memory_order_acquire)) {
                    return;
                }
                auto liveRect = weakRect.get();
                if (!liveRect) {
                    return;
                }

                auto& ts = GetThreadXamlState();
                TrackedRect* tracked = nullptr;
                for (auto& item : ts.backgroundFills) {
                    if (auto cur = item.rect.get()) {
                        if (cur == liveRect) {
                            tracked = &item;
                            break;
                        }
                    }
                }
                if (!tracked) {
                    return;
                }
                tracked->reapplyQueued = false;

                Settings curSettings = GetSettingsSnapshot();
                if (!curSettings.taskbarEnabled) {
                    return;
                }

                try {
                    auto targetColor = ApplyOpacity(curSettings.taskbarColor,
                                                    curSettings.taskbarOpacity);
                    auto brush = GetOrCreateBackgroundBrush(targetColor);

                    ScopedFlag applying(tracked->isApplying);
                    liveRect.Fill(brush);
                    tracked->appliedValue = brush;
                } catch (winrt::hresult_error const& ex) {
                    Wh_Log(L"Fill reapply error 0x%08X", ex.code());
                }
            }));
        }));

    return &entry;
}

TrackedStrokeRect* FindOrAddTrackedStroke(Shapes::Rectangle const& rect) {
    auto& state = GetThreadXamlState();
    for (auto& entry : state.backgroundStrokes) {
        if (auto existing = entry.rect.get()) {
            if (existing == rect) {
                return &entry;
            }
        }
    }
    state.backgroundStrokes.push_back(TrackedStrokeRect{});
    TrackedStrokeRect& entry = state.backgroundStrokes.back();
    entry.rect = rect;

    winrt::weak_ref<Shapes::Rectangle> weakRect = rect;
    auto onChanged = [weakRect](DependencyObject const&,
                                DependencyProperty const&) {
        if (g_unloading.load(std::memory_order_acquire)) {
            return;
        }
        auto r = weakRect.get();
        if (!r) {
            return;
        }
        auto& ts = GetThreadXamlState();
        TrackedStrokeRect* found = nullptr;
        for (auto& item : ts.backgroundStrokes) {
            if (auto live = item.rect.get()) {
                if (live == r) {
                    found = &item;
                    break;
                }
            }
        }
        if (!found || found->isApplying || found->reapplyQueued) {
            return;
        }
        Settings s = GetSettingsSnapshot();
        if (!s.taskbarEnabled || s.taskbarBorderMode == BorderMode::Original) {
            return;
        }
        auto dq =
            winrt::Windows::System::DispatcherQueue::GetForCurrentThread();
        if (!dq) {
            return;
        }
        found->reapplyQueued = dq.TryEnqueue(Tracked([weakRect]() {
            if (g_unloading.load(std::memory_order_acquire)) {
                return;
            }
            auto liveRect = weakRect.get();
            if (!liveRect) {
                return;
            }
            auto& st = GetThreadXamlState();
            for (auto& item : st.backgroundStrokes) {
                if (auto cur = item.rect.get()) {
                    if (cur == liveRect) {
                        item.reapplyQueued = false;
                        break;
                    }
                }
            }
            QueueApplyOnCurrentThread();
        }));
    };

    entry.visibilityChangedToken = rect.RegisterPropertyChangedCallback(
        UIElement::VisibilityProperty(), Tracked(onChanged));
    entry.fillChangedToken = rect.RegisterPropertyChangedCallback(
        Shapes::Shape::FillProperty(), Tracked(onChanged));

    return &entry;
}

void RestoreTrackedFill(TrackedRect& entry) {
    if (auto rect = entry.rect.get()) {
        try {
            if (entry.fillChangedToken) {
                rect.UnregisterPropertyChangedCallback(
                    Shapes::Shape::FillProperty(), entry.fillChangedToken);
                entry.fillChangedToken = 0;
            }

            if (entry.hasOriginalValue && entry.appliedValue) {
                auto current =
                    rect.ReadLocalValue(Shapes::Shape::FillProperty());
                if (current == entry.appliedValue) {
                    entry.isApplying = true;
                    if (entry.originalValue ==
                        DependencyProperty::UnsetValue()) {
                        rect.ClearValue(Shapes::Shape::FillProperty());
                    } else {
                        rect.SetValue(Shapes::Shape::FillProperty(),
                                      entry.originalValue);
                    }
                    entry.isApplying = false;
                }
            }
        } catch (winrt::hresult_error const&) {
            entry.isApplying = false;
        }
    } else {
        entry.fillChangedToken = 0;
    }

    entry.appliedValue = nullptr;
    entry.originalValue = nullptr;
    entry.hasOriginalValue = false;
    entry.reapplyQueued = false;
}

void RestoreTrackedStroke(TrackedStrokeRect& entry) {
    if (auto rect = entry.rect.get()) {
        try {
            if (entry.visibilityChangedToken) {
                rect.UnregisterPropertyChangedCallback(
                    UIElement::VisibilityProperty(),
                    entry.visibilityChangedToken);
                entry.visibilityChangedToken = 0;
            }
            if (entry.fillChangedToken) {
                rect.UnregisterPropertyChangedCallback(
                    Shapes::Shape::FillProperty(), entry.fillChangedToken);
                entry.fillChangedToken = 0;
            }

            entry.isApplying = true;
            if (entry.modifiedVisibility &&
                entry.originalVisibility.has_value()) {
                rect.Visibility(*entry.originalVisibility);
            }
            if (entry.modifiedFill && entry.hasOriginalFill &&
                entry.appliedFill) {
                auto current =
                    rect.ReadLocalValue(Shapes::Shape::FillProperty());
                if (current == entry.appliedFill) {
                    if (entry.originalFill ==
                        DependencyProperty::UnsetValue()) {
                        rect.ClearValue(Shapes::Shape::FillProperty());
                    } else {
                        rect.SetValue(Shapes::Shape::FillProperty(),
                                      entry.originalFill);
                    }
                }
            }
            entry.isApplying = false;
        } catch (winrt::hresult_error const&) {
            entry.isApplying = false;
        }
    } else {
        entry.visibilityChangedToken = 0;
        entry.fillChangedToken = 0;
    }

    entry.originalVisibility.reset();
    entry.modifiedVisibility = false;
    entry.originalFill = nullptr;
    entry.appliedFill = nullptr;
    entry.hasOriginalFill = false;
    entry.modifiedFill = false;
    entry.reapplyQueued = false;
}

void ApplyBackgroundRectStyle(Shapes::Rectangle const& fillRect,
                              Settings const& settings,
                              bool customize) {
    if (!customize || !settings.taskbarEnabled) {
        auto& state = GetThreadXamlState();
        for (auto it = state.backgroundFills.begin();
             it != state.backgroundFills.end(); ++it) {
            if (auto live = it->rect.get()) {
                if (live == fillRect) {
                    RestoreTrackedFill(*it);
                    state.backgroundFills.erase(it);
                    break;
                }
            }
        }
        return;
    }

    TrackedRect* entry = FindOrAddTrackedFill(fillRect);
    if (!entry) {
        return;
    }

    try {
        auto current = fillRect.ReadLocalValue(Shapes::Shape::FillProperty());
        if (!entry->hasOriginalValue ||
            (!entry->appliedValue || current != entry->appliedValue)) {
            entry->originalValue = current;
            entry->hasOriginalValue = true;
        }

        auto targetColor =
            ApplyOpacity(settings.taskbarColor, settings.taskbarOpacity);
        auto brush = GetOrCreateBackgroundBrush(targetColor);

        if (current == brush) {
            entry->appliedValue = brush;
            return;
        }

        ScopedFlag applying(entry->isApplying);
        fillRect.Fill(brush);
        entry->appliedValue = brush;
    } catch (winrt::hresult_error const& ex) {
        Wh_Log(L"ApplyBackgroundRectStyle error 0x%08X", ex.code());
    }
}

void ApplyBorderRectStyle(Shapes::Rectangle const& strokeRect,
                          Settings const& settings,
                          bool customize) {
    auto restoreStrokeEntry = [&strokeRect]() {
        auto& state = GetThreadXamlState();
        for (auto it = state.backgroundStrokes.begin();
             it != state.backgroundStrokes.end(); ++it) {
            if (auto live = it->rect.get()) {
                if (live == strokeRect) {
                    RestoreTrackedStroke(*it);
                    state.backgroundStrokes.erase(it);
                    break;
                }
            }
        }
    };

    if (!customize || !settings.taskbarEnabled ||
        settings.taskbarBorderMode == BorderMode::Original) {
        restoreStrokeEntry();
        return;
    }

    TrackedStrokeRect* entry = FindOrAddTrackedStroke(strokeRect);
    if (!entry) {
        return;
    }

    ScopedFlag applying(entry->isApplying);

    if (settings.taskbarBorderMode == BorderMode::Hidden) {
        if (entry->modifiedFill && entry->hasOriginalFill &&
            entry->appliedFill) {
            auto cur = strokeRect.ReadLocalValue(Shapes::Shape::FillProperty());
            if (cur == entry->appliedFill) {
                if (entry->originalFill == DependencyProperty::UnsetValue()) {
                    strokeRect.ClearValue(Shapes::Shape::FillProperty());
                } else {
                    strokeRect.SetValue(Shapes::Shape::FillProperty(),
                                        entry->originalFill);
                }
            }
            entry->modifiedFill = false;
            entry->appliedFill = nullptr;
        }

        if (!entry->modifiedVisibility) {
            entry->originalVisibility = strokeRect.Visibility();
            entry->modifiedVisibility = true;
        }
        if (strokeRect.Visibility() != Visibility::Collapsed) {
            strokeRect.Visibility(Visibility::Collapsed);
        }
        return;
    }

    // BorderMode::Custom
    if (entry->modifiedVisibility && entry->originalVisibility.has_value()) {
        strokeRect.Visibility(*entry->originalVisibility);
        entry->modifiedVisibility = false;
    }

    auto current = strokeRect.ReadLocalValue(Shapes::Shape::FillProperty());
    if (!entry->hasOriginalFill ||
        (!entry->appliedFill || current != entry->appliedFill)) {
        entry->originalFill = current;
        entry->hasOriginalFill = true;
    }

    auto borderBrush = GetOrCreateBorderBrush(settings.taskbarBorderColor);
    if (current != borderBrush) {
        strokeRect.Fill(borderBrush);
    }
    entry->appliedFill = borderBrush;
    entry->modifiedFill = true;
}

void ApplyTaskbarBackgroundElement(FrameworkElement const& taskbarBg,
                                   Settings const& settings,
                                   bool customize) {
    if (auto fillRect = FindDescendantByName(taskbarBg, L"BackgroundFill")
                            .try_as<Shapes::Rectangle>()) {
        ApplyBackgroundRectStyle(fillRect, settings, customize);
    }
    if (auto strokeRect = FindDescendantByName(taskbarBg, L"BackgroundStroke")
                              .try_as<Shapes::Rectangle>()) {
        ApplyBorderRectStyle(strokeRect, settings, customize);
    }
}

bool ApplyStyleToXamlRoot(XamlRoot const& xamlRoot, bool isSecondary) {
    if (!xamlRoot) {
        return false;
    }

    try {
        FrameworkElement root = xamlRoot.Content().try_as<FrameworkElement>();
        if (!root) {
            return false;
        }

        if (winrt::get_class_name(root) != L"Taskbar.TaskbarFrame") {
            root = FindChildByClassName(root, L"Taskbar.TaskbarFrame");
            if (!root) {
                return false;
            }
        }

        Settings settings = GetSettingsSnapshot();
        bool customize = !g_unloading.load(std::memory_order_acquire) &&
                         (!isSecondary || settings.styleSecondaryTaskbars);

        // 1. Style all Taskbar.TaskbarBackground elements under TaskbarFrame
        // (covers BackgroundControl and HoverFlyoutBackgroundControl).
        std::vector<FrameworkElement> backgrounds;
        CollectDescendants(
            root,
            [](FrameworkElement const& el) {
                return winrt::get_class_name(el) ==
                       L"Taskbar.TaskbarBackground";
            },
            backgrounds);

        for (auto const& bg : backgrounds) {
            ApplyTaskbarBackgroundElement(bg, settings, customize);
        }

        // 2. Style Start button logo if repeater is present.
        if (auto rootGrid = FindChildByName(root, L"RootGrid")) {
            if (auto repeater =
                    FindChildByName(rootGrid, L"TaskbarFrameRepeater")) {
                if (auto startButton = FindDescendant(repeater, IsStartButton)) {
                    ApplyStartButtonLogo(startButton, customize);
                }
            }
        }

        return true;
    } catch (winrt::hresult_error const& ex) {
        Wh_Log(L"ApplyStyleToXamlRoot error 0x%08X", ex.code());
        return false;
    }
}

// ============================================================================
// taskbar.dll XamlRoot Resolution (Primary & Secondary Monitors)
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
            if (b[0] == 0x48 && b[1] == 0x83 && b[2] == 0xEC && b[4] == 0x48 &&
                b[5] == 0x83 && b[6] == 0xC1 && b[7] <= 0x7F) {
                resolved = b[7];
            } else {
                // Scan initial prologue for `add rcx, imm8` or `add rcx, imm32`.
                for (int i = 0; i + 4 <= 32; i++) {
                    if (b[i] == 0x48 && b[i + 1] == 0x83 &&
                        b[i + 2] == 0xC1 && b[i + 3] <= 0x7F) {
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
                if (taskbarElement) {
                    result = taskbarElement.XamlRoot();
                }
            } catch (winrt::hresult_error const&) {
            }
        }
    }

    if (refCountPtr && std__Ref_count_base__Decref_Original) {
        std__Ref_count_base__Decref_Original(refCountPtr);
    }

    return result;
}

void* FindInterfacePtrInBand(void* taskBand, void* expectedVftable) {
    if (!taskBand || !expectedVftable) {
        return nullptr;
    }

    void** cur = reinterpret_cast<void**>(taskBand);
    for (int i = 0; i < 20; i++, cur++) {
        if (*cur == expectedVftable) {
            return cur;
        }
    }
    return nullptr;
}

XamlRoot GetTaskbarXamlRoot(HWND hTaskbarWnd) {
    HWND hTaskSwWnd = reinterpret_cast<HWND>(GetProp(hTaskbarWnd, L"TaskbandHWND"));
    if (!hTaskSwWnd) {
        return nullptr;
    }

    void* taskBand = reinterpret_cast<void*>(GetWindowLongPtr(hTaskSwWnd, 0));
    void* sitePtr =
        FindInterfacePtrInBand(taskBand, CTaskBand_ITaskListWndSite_vftable);
    if (!sitePtr || !CTaskBand_GetTaskbarHost_Original) {
        return nullptr;
    }

    void* taskbarHostSharedPtr[2]{};
    CTaskBand_GetTaskbarHost_Original(sitePtr, taskbarHostSharedPtr);
    return XamlRootFromTaskbarHostSharedPtr(taskbarHostSharedPtr);
}

XamlRoot GetSecondaryTaskbarXamlRoot(HWND hSecondaryTaskbarWnd) {
    HWND hTaskSwWnd = FindWindowEx(hSecondaryTaskbarWnd, nullptr, L"WorkerW",
                                   nullptr);
    if (!hTaskSwWnd) {
        return nullptr;
    }

    void* taskBand = reinterpret_cast<void*>(GetWindowLongPtr(hTaskSwWnd, 0));
    void* sitePtr = FindInterfacePtrInBand(
        taskBand, CSecondaryTaskBand_ITaskListWndSite_vftable);
    if (!sitePtr || !CSecondaryTaskBand_GetTaskbarHost_Original) {
        return nullptr;
    }

    void* taskbarHostSharedPtr[2]{};
    CSecondaryTaskBand_GetTaskbarHost_Original(sitePtr, taskbarHostSharedPtr);
    return XamlRootFromTaskbarHostSharedPtr(taskbarHostSharedPtr);
}

bool IsSecondaryTaskbarElement(FrameworkElement const& element) {
    if (!element) {
        return false;
    }
    XamlRoot targetRoot{nullptr};
    try {
        targetRoot = element.XamlRoot();
    } catch (winrt::hresult_error const&) {
        return false;
    }
    if (!targetRoot) {
        return false;
    }

    struct SearchState {
        XamlRoot target;
        bool isSecondary = false;
    } search{targetRoot, false};

    EnumThreadWindows(
        GetCurrentThreadId(),
        [](HWND hWnd, LPARAM lParam) -> BOOL {
            auto* st = reinterpret_cast<SearchState*>(lParam);
            WCHAR cls[32]{};
            if (!GetClassName(hWnd, cls, ARRAYSIZE(cls))) {
                return TRUE;
            }
            if (_wcsicmp(cls, L"Shell_SecondaryTrayWnd") == 0) {
                if (GetSecondaryTaskbarXamlRoot(hWnd) == st->target) {
                    st->isSecondary = true;
                    return FALSE;
                }
            } else if (_wcsicmp(cls, L"Shell_TrayWnd") == 0) {
                if (GetTaskbarXamlRoot(hWnd) == st->target) {
                    st->isSecondary = false;
                    return FALSE;
                }
            }
            return TRUE;
        },
        reinterpret_cast<LPARAM>(&search));

    return search.isSecondary;
}

// ============================================================================
// Taskbar Thread Dispatch & Full Teardown
// ============================================================================

using RunFromWindowThreadProc_t = void(WINAPI*)(void* parameter);

bool RunFromWindowThread(HWND hWnd,
                         RunFromWindowThreadProc_t proc,
                         void* procParam) {
    if (!hWnd || !IsWindow(hWnd)) {
        return false;
    }

    static const UINT runMsg =
        RegisterWindowMessage(L"Windhawk_RunFromWindowThread_" WH_MOD_ID);

    struct Param {
        RunFromWindowThreadProc_t proc;
        void* procParam;
        HWND targetHwnd;
    };

    DWORD dwThreadId = GetWindowThreadProcessId(hWnd, nullptr);
    if (dwThreadId == 0) {
        return false;
    }

    if (dwThreadId == GetCurrentThreadId()) {
        proc(procParam);
        return true;
    }

    HHOOK hook = SetWindowsHookEx(
        WH_CALLWNDPROC,
        [](int nCode, WPARAM wParam, LPARAM lParam) -> LRESULT {
            if (nCode == HC_ACTION) {
                const auto* cwp = reinterpret_cast<const CWPSTRUCT*>(lParam);
                if (cwp->message == runMsg) {
                    auto* p = reinterpret_cast<Param*>(cwp->lParam);
                    if (p && cwp->hwnd == p->targetHwnd) {
                        p->proc(p->procParam);
                    }
                }
            }
            return CallNextHookEx(nullptr, nCode, wParam, lParam);
        },
        nullptr, dwThreadId);
    if (!hook) {
        return false;
    }

    Param p{proc, procParam, hWnd};
    SendMessage(hWnd, runMsg, 0, reinterpret_cast<LPARAM>(&p));
    UnhookWindowsHookEx(hook);
    return true;
}

void StopRetryTimer(ThreadXamlState& state) {
    if (!state.retryTimer) {
        return;
    }
    try {
        state.retryTimer.Stop();
        state.retryTimer.Tick(state.retryTimerToken);
    } catch (winrt::hresult_error const&) {
    }
    state.retryTimer = nullptr;
    state.retryTimerToken = {};
}

// Applies everything once more after a short pause (one-shot, restartable).
void ScheduleDelayedApply() {
    auto& state = GetThreadXamlState();
    if (!state.retryTimer) {
        DispatcherTimer timer;
        timer.Interval(std::chrono::milliseconds(400));
        state.retryTimerToken = timer.Tick(Tracked([](auto&&, auto&&) {
            auto& st = GetThreadXamlState();
            if (st.retryTimer) {
                st.retryTimer.Stop();
            }
            QueueApplyOnCurrentThread();
        }));
        state.retryTimer = timer;
    }
    state.retryTimer.Start();
}

void CleanupThreadState() {
    if (!t_xamlState.has_value()) {
        return;
    }

    auto& state = *t_xamlState;
    state.pendingLoadedRevokers.clear();
    StopUiSettingsTracking(state);
    StopRetryTimer(state);

    for (auto& fill : state.backgroundFills) {
        RestoreTrackedFill(fill);
    }
    state.backgroundFills.clear();

    for (auto& stroke : state.backgroundStrokes) {
        RestoreTrackedStroke(stroke);
    }
    state.backgroundStrokes.clear();

    state.cachedBgBrush = nullptr;
    state.hasCachedBgBrush = false;
    state.cachedBorderBrush = nullptr;
    state.hasCachedBorderBrush = false;
    state.applyQueued = false;
}

void ApplySettingsOnCurrentThread() {
    // Called from window messages and dispatcher calls, where an exception
    // would take Explorer down.
    try {
        auto& state = GetThreadXamlState();
        if (g_unloading.load(std::memory_order_acquire)) {
            state.pendingLoadedRevokers.clear();
            StopUiSettingsTracking(state);
        } else {
            EnsureUiSettingsTracked();
        }

        EnumThreadWindows(
            GetCurrentThreadId(),
            [](HWND hWnd, LPARAM) -> BOOL {
                WCHAR cls[32]{};
                if (!GetClassName(hWnd, cls, ARRAYSIZE(cls))) {
                    return TRUE;
                }

                if (_wcsicmp(cls, L"Shell_TrayWnd") == 0) {
                    if (XamlRoot xamlRoot = GetTaskbarXamlRoot(hWnd)) {
                        ApplyStyleToXamlRoot(xamlRoot, /*isSecondary=*/false);
                    }
                } else if (_wcsicmp(cls, L"Shell_SecondaryTrayWnd") == 0) {
                    if (XamlRoot xamlRoot = GetSecondaryTaskbarXamlRoot(hWnd)) {
                        ApplyStyleToXamlRoot(xamlRoot, /*isSecondary=*/true);
                    }
                }
                return TRUE;
            },
            0);
    } catch (...) {
        Wh_Log(L"ApplySettingsOnCurrentThread error 0x%08X",
               winrt::to_hresult());
    }

    if (g_unloading.load(std::memory_order_acquire)) {
        CleanupThreadState();
    }
}

void QueueApplyOnCurrentThread() {
    auto& state = GetThreadXamlState();
    if (state.applyQueued || g_unloading.load(std::memory_order_acquire)) {
        return;
    }

    try {
        auto dq = winrt::Windows::System::DispatcherQueue::GetForCurrentThread();
        if (!dq) {
            ApplySettingsOnCurrentThread();
            return;
        }

        // Stays false if the queue is shutting down and refuses the call.
        state.applyQueued = dq.TryEnqueue(Tracked([]() {
            GetThreadXamlState().applyQueued = false;
            if (!g_unloading.load(std::memory_order_acquire)) {
                ApplySettingsOnCurrentThread();
            }
        }));
    } catch (winrt::hresult_error const& ex) {
        Wh_Log(L"QueueApplyOnCurrentThread error 0x%08X", ex.code());
    }
}

void RunOnTaskbarThreads(RunFromWindowThreadProc_t proc) {
    struct ThreadWindow {
        DWORD threadId;
        HWND hWnd;
    };
    std::vector<ThreadWindow> targets;

    EnumWindows(
        [](HWND hWnd, LPARAM lParam) -> BOOL {
            DWORD pid = 0;
            DWORD tid = GetWindowThreadProcessId(hWnd, &pid);
            if (!tid || pid != GetCurrentProcessId()) {
                return TRUE;
            }

            WCHAR cls[32]{};
            if (!GetClassName(hWnd, cls, ARRAYSIZE(cls))) {
                return TRUE;
            }

            if (_wcsicmp(cls, L"Shell_TrayWnd") == 0 ||
                _wcsicmp(cls, L"Shell_SecondaryTrayWnd") == 0) {
                auto* list = reinterpret_cast<std::vector<ThreadWindow>*>(lParam);
                bool seen = false;
                for (auto const& item : *list) {
                    if (item.threadId == tid) {
                        seen = true;
                        break;
                    }
                }
                if (!seen) {
                    list->push_back({tid, hWnd});
                }
            }
            return TRUE;
        },
        reinterpret_cast<LPARAM>(&targets));

    for (auto const& target : targets) {
        RunFromWindowThread(target.hWnd, proc, nullptr);
    }
}

void ApplySettingsToAllTaskbars() {
    RunOnTaskbarThreads([](void*) { ApplySettingsOnCurrentThread(); });
}

// ============================================================================
// Taskbar.View.dll Hooks
// ============================================================================

FrameworkElement GetStartButtonElement(void* pThis) {
    if (!pThis) {
        return nullptr;
    }
    IUnknown* unk = reinterpret_cast<IUnknown**>(pThis)[1];
    if (!unk) {
        return nullptr;
    }
    FrameworkElement element{nullptr};
    unk->QueryInterface(winrt::guid_of<FrameworkElement>(),
                        winrt::put_abi(element));
    if (!element || !IsStartButton(element)) {
        return nullptr;
    }
    return element;
}

void ApplyOnceLoaded(FrameworkElement const& element,
                     std::function<void(FrameworkElement const&)> onLoaded) {
    auto& state = GetThreadXamlState();
    state.pendingLoadedRevokers.emplace_back();
    auto revokerIt = std::prev(state.pendingLoadedRevokers.end());

    *revokerIt = element.Loaded(
        winrt::auto_revoke,
        Tracked([revokerIt, onLoaded = std::move(onLoaded)](
                    winrt::Windows::Foundation::IInspectable const& sender,
                    RoutedEventArgs const&) {
            // Erasing the revoker may destroy this lambda: use copies after it.
            auto callback = onLoaded;
            auto el = sender.try_as<FrameworkElement>();
            if (t_xamlState.has_value()) {
                t_xamlState->pendingLoadedRevokers.erase(revokerIt);
            }
            if (el && !g_unloading.load(std::memory_order_acquire)) {
                callback(el);
            }
        }));
}

using ExperienceToggleButton_UpdateVisualStates_t = void(WINAPI*)(void* pThis);
ExperienceToggleButton_UpdateVisualStates_t
    ExperienceToggleButton_UpdateVisualStates_Original = nullptr;

void WINAPI ExperienceToggleButton_UpdateVisualStates_Hook(void* pThis) {
    ExperienceToggleButton_UpdateVisualStates_Original(pThis);

    if (g_unloading.load(std::memory_order_acquire)) {
        return;
    }

    Settings settings = GetSettingsSnapshot();
    if (!settings.logoEnabled) {
        return;
    }

    if (auto startButton = GetStartButtonElement(pThis)) {
        bool customize = settings.styleSecondaryTaskbars ||
                         !IsSecondaryTaskbarElement(startButton);
        ApplyStartButtonLogo(startButton, customize);
    }
}

using ExperienceToggleButton_InitializeAnimatedVisualPlayer_t =
    void(WINAPI*)(void* pThis);
ExperienceToggleButton_InitializeAnimatedVisualPlayer_t
    ExperienceToggleButton_InitializeAnimatedVisualPlayer_Original = nullptr;

void WINAPI
ExperienceToggleButton_InitializeAnimatedVisualPlayer_Hook(void* pThis) {
    FrameworkElement startButton = GetStartButtonElement(pThis);
    if (startButton) {
        EnsureColorKeyFrameAnimationHooked(startButton);
    }

    ExperienceToggleButton_InitializeAnimatedVisualPlayer_Original(pThis);

    if (!startButton || g_unloading.load(std::memory_order_acquire)) {
        return;
    }

    try {
        EnsureUiSettingsTracked();

        if (auto icon = FindStartButtonIcon(startButton)) {
            auto applyIconForButton = [](FrameworkElement const& iconEl) {
                Settings settings = GetSettingsSnapshot();
                if (!settings.logoEnabled) {
                    return;
                }
                bool customize = settings.styleSecondaryTaskbars ||
                                 !IsSecondaryTaskbarElement(iconEl);
                ApplyIconColors(iconEl, customize);
            };

            if (!Hosting::ElementCompositionPreview::GetElementChildVisual(
                    icon)) {
                ApplyOnceLoaded(icon, applyIconForButton);
            } else {
                applyIconForButton(icon);
            }
        }

        // Also ensure this taskbar's XamlRoot background gets styled when a new
        // primary or secondary taskbar appears (e.g., monitor plug-in / DPI
        // change).
        if (!startButton.IsLoaded()) {
            ApplyOnceLoaded(startButton, [](FrameworkElement const&) {
                QueueApplyOnCurrentThread();
            });
        } else {
            QueueApplyOnCurrentThread();
        }
    } catch (winrt::hresult_error const& ex) {
        // Nothing may be thrown into Taskbar.View.dll.
        Wh_Log(L"InitializeAnimatedVisualPlayer error 0x%08X", ex.code());
    }
}

using StartIconAnimatedVisual_CreateAnimations_t = void(WINAPI*)(void* pThis);

void CallCreateIconAnimations(
    void* pThis,
    StartIconAnimatedVisual_CreateAnimations_t original) {
    struct FlagGuard {
        bool saved = t_creatingIconAnimations;
        ~FlagGuard() { t_creatingIconAnimations = saved; }
    } guard;

    if (!g_unloading.load(std::memory_order_acquire)) {
        Settings settings = GetSettingsSnapshot();
        t_creatingIconAnimations = settings.logoEnabled;
    } else {
        t_creatingIconAnimations = false;
    }

    original(pThis);
}

StartIconAnimatedVisual_CreateAnimations_t
    StartDarkAnimatedVisual_CreateAnimations_Original = nullptr;
void WINAPI StartDarkAnimatedVisual_CreateAnimations_Hook(void* pThis) {
    CallCreateIconAnimations(
        pThis, StartDarkAnimatedVisual_CreateAnimations_Original);
}

StartIconAnimatedVisual_CreateAnimations_t
    StartLightAnimatedVisual_CreateAnimations_Original = nullptr;
void WINAPI StartLightAnimatedVisual_CreateAnimations_Hook(void* pThis) {
    CallCreateIconAnimations(
        pThis, StartLightAnimatedVisual_CreateAnimations_Original);
}

using TaskbarBackground_OnApplyTemplate_t = void(WINAPI*)(void* pThis);
TaskbarBackground_OnApplyTemplate_t TaskbarBackground_OnApplyTemplate_Original =
    nullptr;
void WINAPI TaskbarBackground_OnApplyTemplate_Hook(void* pThis) {
    TaskbarBackground_OnApplyTemplate_Original(pThis);

    if (!g_unloading.load(std::memory_order_acquire)) {
        QueueApplyOnCurrentThread();
    }
}

bool HookTaskbarViewDllSymbols(HMODULE module) {
    WindhawkUtils::SYMBOL_HOOK symbolHooks[] = {
        {
            {LR"(protected: virtual void __cdecl winrt::Taskbar::implementation::ExperienceToggleButton::UpdateVisualStates(void))"},
            &ExperienceToggleButton_UpdateVisualStates_Original,
            ExperienceToggleButton_UpdateVisualStates_Hook,
        },
        {
            {LR"(private: void __cdecl winrt::Taskbar::implementation::ExperienceToggleButton::InitializeAnimatedVisualPlayer(void))"},
            &ExperienceToggleButton_InitializeAnimatedVisualPlayer_Original,
            ExperienceToggleButton_InitializeAnimatedVisualPlayer_Hook,
        },
        {
            {LR"(public: void __cdecl winrt::AnimatedVisuals::implementation::StartDark_AnimatedVisual::CreateAnimations(void))"},
            &StartDarkAnimatedVisual_CreateAnimations_Original,
            StartDarkAnimatedVisual_CreateAnimations_Hook,
            true,
        },
        {
            {LR"(public: void __cdecl winrt::AnimatedVisuals::implementation::StartLight_AnimatedVisual::CreateAnimations(void))"},
            &StartLightAnimatedVisual_CreateAnimations_Original,
            StartLightAnimatedVisual_CreateAnimations_Hook,
            true,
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

    return WindhawkUtils::HookSymbols(module, symbolHooks,
                                      ARRAYSIZE(symbolHooks));
}

bool HookTaskbarDllSymbols() {
    HMODULE module = GetModuleHandle(L"taskbar.dll");
    if (!module) {
        module = LoadLibraryEx(L"taskbar.dll", nullptr,
                               LOAD_LIBRARY_SEARCH_SYSTEM32);
    }
    if (!module) {
        Wh_Log(L"Failed to locate taskbar.dll");
        return false;
    }

    WindhawkUtils::SYMBOL_HOOK taskbarDllHooks[] = {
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

    return WindhawkUtils::HookSymbols(module, taskbarDllHooks,
                                      ARRAYSIZE(taskbarDllHooks));
}

HMODULE GetTaskbarViewModuleHandle() {
    HMODULE module = GetModuleHandle(L"Taskbar.View.dll");
    if (!module) {
        module = GetModuleHandle(L"ExplorerExtensions.dll");
    }
    return module;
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
        Wh_Log(L"Failed to hook the taskbar view module");
    }
}

using LoadLibraryExW_t = decltype(&LoadLibraryExW);
LoadLibraryExW_t LoadLibraryExW_Original = nullptr;

HMODULE WINAPI LoadLibraryExW_Hook(LPCWSTR lpLibFileName,
                                   HANDLE hFile,
                                   DWORD dwFlags) {
    g_loadLibraryCallsInFlight.fetch_add(1, std::memory_order_acq_rel);
    HMODULE module = LoadLibraryExW_Original(lpLibFileName, hFile, dwFlags);
    // Callers read the error code even after a successful call.
    const DWORD lastError = GetLastError();
    if (module && !g_taskbarViewDllLoaded.load(std::memory_order_acquire)) {
        TryHookTaskbarViewModule(module);
    }
    SetLastError(lastError);
    g_loadLibraryCallsInFlight.fetch_sub(1, std::memory_order_acq_rel);
    return module;
}

// ============================================================================
// Settings Loading
// ============================================================================

void LoadSettings() {
    Settings next{};

    next.logoEnabled = Wh_GetIntSetting(L"logoEnabled") != 0;

    PCWSTR logoColorStr = Wh_GetStringSetting(L"logoColor");
    ParseColorString(logoColorStr ? logoColorStr : L"", {255, 255, 255, 0},
                     &next.logoColor);
    Wh_FreeStringSetting(logoColorStr);

    int logoOpacityPct = std::clamp(Wh_GetIntSetting(L"logoOpacity"), 0, 100);
    next.logoOpacity = logoOpacityPct / 100.0;

    PCWSTR logoShadingStr = Wh_GetStringSetting(L"logoShading");
    next.logoShading =
        (logoShadingStr && wcscmp(logoShadingStr, L"shaded") == 0)
            ? LogoShadingMode::Shaded
            : LogoShadingMode::Exact;
    Wh_FreeStringSetting(logoShadingStr);

    next.taskbarEnabled = Wh_GetIntSetting(L"taskbarEnabled") != 0;

    PCWSTR taskbarColorStr = Wh_GetStringSetting(L"taskbarColor");
    ParseColorString(taskbarColorStr ? taskbarColorStr : L"", {255, 0, 0, 0},
                     &next.taskbarColor);
    Wh_FreeStringSetting(taskbarColorStr);

    int taskbarOpacityPct =
        std::clamp(Wh_GetIntSetting(L"taskbarOpacity"), 0, 100);
    next.taskbarOpacity = taskbarOpacityPct / 100.0;

    PCWSTR borderModeStr = Wh_GetStringSetting(L"taskbarBorderMode");
    if (borderModeStr && wcscmp(borderModeStr, L"custom") == 0) {
        next.taskbarBorderMode = BorderMode::Custom;
    } else if (borderModeStr && wcscmp(borderModeStr, L"original") == 0) {
        next.taskbarBorderMode = BorderMode::Original;
    } else {
        next.taskbarBorderMode = BorderMode::Hidden;
    }
    Wh_FreeStringSetting(borderModeStr);

    PCWSTR borderColorStr = Wh_GetStringSetting(L"taskbarBorderColor");
    ParseColorString(borderColorStr ? borderColorStr : L"", {255, 38, 38, 38},
                     &next.taskbarBorderColor);
    Wh_FreeStringSetting(borderColorStr);

    next.styleSecondaryTaskbars =
        Wh_GetIntSetting(L"styleSecondaryTaskbars") != 0;

    {
        std::lock_guard<std::mutex> lock(g_settingsMutex);
        g_settings = next;
    }
}

}  // namespace

// ============================================================================
// Windhawk Mod Entrypoints
// ============================================================================

BOOL Wh_ModInit() {
    Wh_Log(L"Better Taskbar: Wh_ModInit");

    // The DLL can still be loaded from an earlier run (see Wh_ModUninit).
    g_unloading.store(false);
    g_taskbarViewDllLoaded.store(false);
    g_colorAnimationHooked.store(false);

    LoadSettings();

    if (!HookTaskbarDllSymbols()) {
        return FALSE;
    }

    if (HMODULE taskbarViewModule = GetTaskbarViewModuleHandle()) {
        if (!HookTaskbarViewDllSymbols(taskbarViewModule)) {
            return FALSE;
        }
        g_taskbarViewDllLoaded.store(true, std::memory_order_release);
    } else {
        HMODULE kernelBase = GetModuleHandle(L"kernelbase.dll");
        auto pLoadLibraryExW =
            kernelBase
                ? reinterpret_cast<LoadLibraryExW_t>(
                      GetProcAddress(kernelBase, "LoadLibraryExW"))
                : nullptr;
        if (pLoadLibraryExW) {
            WindhawkUtils::SetFunctionHook(pLoadLibraryExW,
                                           LoadLibraryExW_Hook,
                                           &LoadLibraryExW_Original);
        }
    }

    return TRUE;
}

void Wh_ModAfterInit() {
    Wh_Log(L"Better Taskbar: Wh_ModAfterInit");

    if (!g_taskbarViewDllLoaded.load(std::memory_order_acquire)) {
        if (HMODULE taskbarViewModule = GetTaskbarViewModuleHandle()) {
            TryHookTaskbarViewModule(taskbarViewModule);
        }
    }

    ApplySettingsToAllTaskbars();
}

void Wh_ModBeforeUninit() {
    Wh_Log(L"Better Taskbar: Wh_ModBeforeUninit");

    g_unloading.store(true, std::memory_order_release);
    ApplySettingsToAllTaskbars();
}

void Wh_ModUninit() {
    Wh_Log(L"Better Taskbar: Wh_ModUninit");

    // The hooks are gone. Undo whatever one of them still set up meanwhile.
    ApplySettingsToAllTaskbars();

    // Wait until Windows holds none of our callbacks anymore. The ones already
    // queued on the taskbar thread return at once while unloading.
    auto pending = [] {
        return g_liveCallbacks.load(std::memory_order_acquire) > 0 ||
               g_loadLibraryCallsInFlight.load(std::memory_order_acquire) > 0;
    };
    const ULONGLONG deadline = GetTickCount64() + 5000;
    while (pending() && GetTickCount64() < deadline) {
        Sleep(10);
    }

    if (pending()) {
        // Unmapping the DLL now would crash Explorer: leave it loaded.
        Wh_Log(L"Better Taskbar: %d callbacks still held, keeping the DLL",
               g_liveCallbacks.load());
        HMODULE self = nullptr;
        GetModuleHandleEx(GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS |
                              GET_MODULE_HANDLE_EX_FLAG_PIN,
                          reinterpret_cast<LPCWSTR>(&g_unloading), &self);
        return;
    }

    // The last callback may still be returning: let its thread get past it.
    RunOnTaskbarThreads([](void*) {});
    Sleep(50);
}

void Wh_ModSettingsChanged() {
    Wh_Log(L"Better Taskbar: Wh_ModSettingsChanged");

    LoadSettings();
    ApplySettingsToAllTaskbars();
}
