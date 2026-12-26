// ==WindhawkMod==
// @id              macos-cursor
// @name            MacOS Cursor
// @description     High-resolution vector macOS cursor suite for all 17 system cursors with animated spinning beachball and smooth shake-to-enlarge
// @version         1.0.0
// @author          Sahil
// @include         windhawk.exe
// @compilerOptions -luser32 -lgdi32 -lshell32 -ladvapi32 -lshcore -lole32 -ld2d1 -lwindowscodecs
// ==/WindhawkMod==

// ==WindhawkModReadme==
/*
# MacOS Cursor

Replaces all 17 Windows system cursors with crisp, vector-rendered **macOS
cursors** generated natively at high resolution using Direct2D, paired with
macOS-style **Shake to Locate** cursor enlargement.

## Features

* **Complete macOS cursor set (all 17 system cursor slots)**:
  * **Pointer (`Arrow`)** — crisp black fill, white border, soft macOS drop shadow
  * **Text (`IBeam`)** — sleek macOS serif I-beam with contrast halo
  * **Link Select (`Hand`)** — smooth macOS pointing gloved hand
  * **Busy (`Wait`)** — animated 24-frame spinning rainbow beachball (`.ani`)
  * **Working in Background (`AppStarting`)** — pointer + mini spinning beachball (`.ani`)
  * **Precision (`Crosshair`)**, **Move (`SizeAll`)**, **Resize (`NS`, `WE`, `NWSE`, `NESW`)**,
    **Not Allowed (`No`)**, **Help (`Help`)**, **Up (`UpArrow`)**, **Handwriting (`NWPen`)**,
    **Location (`Pin`)**, and **Person (`Person`)**
* **High resolution & crisp at every scale**:
  * Every cursor is rasterized procedurally from vector geometry up to **384 px**
    into multi-resolution `.cur` and `.ani` assets cached in the mod's storage folder.
  * Matches your Windows DPI / Accessibility pointer size automatically, and can
    also be scaled up via **Base cursor size (%)**.
* **Shake to Locate**:
  * Uses raw mouse/touchpad input (`RIDEV_INPUTSINK`) with zero polling and zero CPU usage while idle.
  * Smoothly grows and shrinks at your monitor's refresh rate, keeping the spinning
    beachball animated cleanly even while enlarged.
  * Automatically restores your original Windows cursor scheme when disabled or exited.

> **Important:** Disable other cursor-enlarging mods (such as *Shake to Find Cursor*
> or *macOS magnifying cursor*) before enabling this mod so they do not compete
> over `SetSystemCursor`.
*/
// ==/WindhawkModReadme==

// ==WindhawkModSettings==
/*
- baseScalePercent: 55
  $name: Base cursor size (%)
  $description: Normal macOS cursor size relative to Windows DPI default (100 = native system size, 125-150 = larger crisp pointer) (default = 50)
- theme: dark
  $name: Cursor style
  $description: Classic dark macOS fill with white border, or inverted light fill with dark border
  $options:
  - dark: Classic macOS (Black fill, White border)
  - light: Light macOS (White fill, Black border)
- dropShadow: true
  $name: macOS drop shadow
  $description: Render soft Gaussian drop shadows beneath cursors (default = on)
- animatedBeachball: true
  $name: Animated spinning beachball
  $description: Animate Busy (Wait) and Working in Background (AppStarting) beachball cursors (default = on)
- shakeEnabled: true
  $name: Enable Shake to Locate
  $description: Temporarily enlarge the cursor when shaking the mouse or swiping rapidly on a touchpad (default = on)
- shakeScalePercent: 400
  $name: Enlarged size (%)
  $description: Initial enlarged size relative to normal macOS cursor size (400 = 4x) (default = 400)
- keepGrowingPercent: 50
  $name: Keep growing while shaking (%)
  $description: Extra logarithmic growth rate while continuing to shake (0 = stop at initial enlargement) (default = 50)
- sizeLimitPx: 0
  $name: Max enlarged size (px)
  $description: Maximum enlarged size ceiling in DIP pixels (0 = monitor height) (default = 0)
- shakeDistancePx: 800
  $name: Shake distance (px)
  $description: Total travel distance within the time window required to trigger shake (default = 800)
- shakeRatioPercent: 350
  $name: Back-and-forth ratio (%)
  $description: Travel distance divided by bounding-box diagonal (x100). Lower triggers easier (default = 350)
- shakeWindowMs: 1000
  $name: Shake detection window (ms)
  $description: Time window of recent movement evaluated for shake detection (default = 1000)
- holdDurationMs: 500
  $name: Hold duration (ms)
  $description: How long the cursor stays enlarged after shaking stops (default = 500)
- growDurationMs: 150
  $name: Grow animation (ms)
  $description: Time to animate from normal to enlarged size (0 = instant) (default = 150)
- shrinkDurationMs: 250
  $name: Shrink animation (ms)
  $description: Time to animate back to normal size (0 = instant) (default = 250)
- disableInFullscreen: true
  $name: Disable shake in fullscreen apps
  $description: Suppress Shake to Locate when a fullscreen game, video, or presentation is active (default = on)
*/
// ==/WindhawkModSettings==

#ifndef WINVER
#define WINVER 0x0A00
#endif
#ifndef _WIN32_WINNT
#define _WIN32_WINNT 0x0A00
#endif

#include <windows.h>
#include <d2d1.h>
#include <objbase.h>
#include <shellapi.h>
#include <shellscalingapi.h>
#include <wincodec.h>

#include <algorithm>
#include <atomic>
#include <cmath>
#include <cstdint>
#include <cwchar>
#include <deque>
#include <memory>
#include <numbers>
#include <vector>

namespace {

////////////////////////////////////////////////////////////////////////////////
// COM & RAII Helpers

template <typename T>
class ComPtr {
   public:
    ComPtr() = default;
    ~ComPtr() { Reset(); }

    ComPtr(const ComPtr&) = delete;
    ComPtr& operator=(const ComPtr&) = delete;

    ComPtr(ComPtr&& other) noexcept : ptr_(other.ptr_) {
        other.ptr_ = nullptr;
    }
    ComPtr& operator=(ComPtr&& other) noexcept {
        if (this != &other) {
            Reset();
            ptr_ = other.ptr_;
            other.ptr_ = nullptr;
        }
        return *this;
    }

    void Reset() {
        if (ptr_) {
            ptr_->Release();
            ptr_ = nullptr;
        }
    }

    T* Get() const { return ptr_; }
    T** Put() {
        Reset();
        return &ptr_;
    }
    T* operator->() const { return ptr_; }
    explicit operator bool() const { return ptr_ != nullptr; }

   private:
    T* ptr_ = nullptr;
};

////////////////////////////////////////////////////////////////////////////////
// Settings

enum class CursorTheme {
    Dark = 0,   // Classic macOS: black fill, white border
    Light = 1,  // Inverted light: white fill, black border
};

struct ModSettings {
    int baseScalePercent = 50;
    CursorTheme theme = CursorTheme::Dark;
    bool dropShadow = true;
    bool animatedBeachball = true;

    bool shakeEnabled = true;
    int shakeScalePercent = 400;
    int keepGrowingPercent = 50;
    int sizeLimitPx = 0;
    int shakeDistancePx = 800;
    int shakeRatioPercent = 350;
    int shakeWindowMs = 1000;
    int holdDurationMs = 500;
    int growDurationMs = 150;
    int shrinkDurationMs = 250;
    bool disableInFullscreen = true;
};

int ClampIntSetting(PCWSTR name, int fallback, int minVal, int maxVal) {
    int v = Wh_GetIntSetting(name);
    if (v <= 0) {
        v = fallback;
    }
    return std::clamp(v, minVal, maxVal);
}

ModSettings LoadModSettings() {
    ModSettings s;
    s.baseScalePercent = ClampIntSetting(L"baseScalePercent", 50, 50, 300);

    PCWSTR themeStr = Wh_GetStringSetting(L"theme");
    if (themeStr) {
        if (wcscmp(themeStr, L"light") == 0) {
            s.theme = CursorTheme::Light;
        } else {
            s.theme = CursorTheme::Dark;
        }
        Wh_FreeStringSetting(themeStr);
    }

    s.dropShadow = Wh_GetIntSetting(L"dropShadow") != 0;
    s.animatedBeachball = Wh_GetIntSetting(L"animatedBeachball") != 0;
    s.shakeEnabled = Wh_GetIntSetting(L"shakeEnabled") != 0;
    s.shakeScalePercent = ClampIntSetting(L"shakeScalePercent", 400, 110, 1000);
    s.keepGrowingPercent =
        std::clamp(Wh_GetIntSetting(L"keepGrowingPercent"), 0, 500);
    const int limit = Wh_GetIntSetting(L"sizeLimitPx");
    s.sizeLimitPx = limit <= 0 ? 0 : std::clamp(limit, 32, 4096);
    s.shakeDistancePx = ClampIntSetting(L"shakeDistancePx", 800, 100, 20000);
    s.shakeRatioPercent = ClampIntSetting(L"shakeRatioPercent", 350, 150, 2000);
    s.shakeWindowMs = ClampIntSetting(L"shakeWindowMs", 1000, 200, 5000);
    s.holdDurationMs = std::clamp(Wh_GetIntSetting(L"holdDurationMs"), 0, 10000);
    s.growDurationMs = std::clamp(Wh_GetIntSetting(L"growDurationMs"), 0, 5000);
    s.shrinkDurationMs =
        std::clamp(Wh_GetIntSetting(L"shrinkDurationMs"), 0, 5000);
    s.disableInFullscreen = Wh_GetIntSetting(L"disableInFullscreen") != 0;
    return s;
}

////////////////////////////////////////////////////////////////////////////////
// Cursor Catalog (All 17 Windows OCR_* System Cursor Slots)

enum class CursorKind {
    Arrow = 0,
    IBeam,
    Wait,
    Crosshair,
    UpArrow,
    SizeNWSE,
    SizeNESW,
    SizeWE,
    SizeNS,
    SizeAll,
    No,
    Hand,
    AppStarting,
    Help,
    NWPen,
    Pin,
    Person,
    Count
};

struct CursorDescriptor {
    CursorKind kind;
    DWORD ocrId;
    PCWSTR slug;
    bool isAnimated;
    float hotX;  // Normalized 0..32 coordinate
    float hotY;  // Normalized 0..32 coordinate
};

constexpr CursorDescriptor kCursors[] = {
    {CursorKind::Arrow, 32512, L"arrow", false, 7.0f, 2.5f},
    {CursorKind::IBeam, 32513, L"ibeam", false, 16.0f, 16.0f},
    {CursorKind::Wait, 32514, L"wait", true, 16.0f, 16.0f},
    {CursorKind::Crosshair, 32515, L"cross", false, 16.0f, 16.0f},
    {CursorKind::UpArrow, 32516, L"uparrow", false, 16.0f, 3.0f},
    {CursorKind::SizeNWSE, 32642, L"sizenwse", false, 16.0f, 16.0f},
    {CursorKind::SizeNESW, 32643, L"sizenesw", false, 16.0f, 16.0f},
    {CursorKind::SizeWE, 32644, L"sizewe", false, 16.0f, 16.0f},
    {CursorKind::SizeNS, 32645, L"sizens", false, 16.0f, 16.0f},
    {CursorKind::SizeAll, 32646, L"sizeall", false, 16.0f, 16.0f},
    {CursorKind::No, 32648, L"no", false, 16.0f, 16.0f},
    {CursorKind::Hand, 32649, L"hand", false, 13.0f, 3.2f},
    {CursorKind::AppStarting, 32650, L"appstarting", true, 4.5f, 2.5f},
    {CursorKind::Help, 32651, L"help", false, 5.0f, 2.5f},
    {CursorKind::NWPen, 32631, L"nwpen", false, 4.5f, 4.5f},
    {CursorKind::Pin, 32671, L"pin", false, 5.0f, 2.5f},
    {CursorKind::Person, 32672, L"person", false, 5.0f, 2.5f},
};

constexpr size_t kCursorCount = std::size(kCursors);
constexpr int kBeachballFrameCount = 24;
constexpr DWORD kBeachballJiffiesPerFrame = 2;  // 2/60s = 33.3ms (0.8s/rev)
constexpr ULONGLONG kBeachballLoopMs =
    kBeachballFrameCount * kBeachballJiffiesPerFrame * 1000ULL / 60ULL;
constexpr int kCacheFormatVersion = 1;

////////////////////////////////////////////////////////////////////////////////
// Procedural Direct2D + WIC Vector Cursor Renderer

class VectorCursorRenderer {
   public:
    bool Init() {
        HRESULT hr = CoCreateInstance(CLSID_WICImagingFactory, nullptr,
                                      CLSCTX_INPROC_SERVER,
                                      IID_PPV_ARGS(wic_.Put()));
        if (FAILED(hr)) {
            Wh_Log(L"CoCreateInstance(WIC) failed: 0x%08lX", hr);
            return false;
        }

        hr = D2D1CreateFactory(D2D1_FACTORY_TYPE_SINGLE_THREADED,
                               d2d_.Put());
        if (FAILED(hr)) {
            Wh_Log(L"D2D1CreateFactory failed: 0x%08lX", hr);
            return false;
        }

        return true;
    }

    void Shutdown() {
        d2d_.Reset();
        wic_.Reset();
    }

    // Renders `kind` at `size x size` straight BGRA pixels (row-major top-down).
    bool RenderStraightBGRA(CursorKind kind,
                            int size,
                            int animFrame,
                            const ModSettings& settings,
                            std::vector<BYTE>& outPixels) {
        if (!wic_ || !d2d_ || size < 16) {
            return false;
        }

        ComPtr<IWICBitmap> wicBitmap;
        HRESULT hr = wic_->CreateBitmap(
            static_cast<UINT>(size), static_cast<UINT>(size),
            GUID_WICPixelFormat32bppPBGRA, WICBitmapCacheOnLoad,
            wicBitmap.Put());
        if (FAILED(hr)) {
            return false;
        }

        D2D1_RENDER_TARGET_PROPERTIES rtProps = D2D1::RenderTargetProperties(
            D2D1_RENDER_TARGET_TYPE_SOFTWARE,
            D2D1::PixelFormat(DXGI_FORMAT_B8G8R8A8_UNORM,
                              D2D1_ALPHA_MODE_PREMULTIPLIED),
            96.0f, 96.0f);

        ComPtr<ID2D1RenderTarget> rt;
        hr = d2d_->CreateWicBitmapRenderTarget(wicBitmap.Get(), rtProps,
                                               rt.Put());
        if (FAILED(hr)) {
            return false;
        }

        rt->BeginDraw();
        rt->SetAntialiasMode(D2D1_ANTIALIAS_MODE_PER_PRIMITIVE);
        rt->Clear(D2D1::ColorF(0, 0.0f));

        const float s = static_cast<float>(size) / 32.0f;
        rt->SetTransform(D2D1::Matrix3x2F::Scale(s, s));

        DrawCursor(rt.Get(), kind, animFrame, settings);

        hr = rt->EndDraw();
        if (FAILED(hr)) {
            return false;
        }

        // Lock premultiplied pixels from WIC bitmap.
        ComPtr<IWICBitmapLock> lock;
        WICRect rect{0, 0, size, size};
        hr = wicBitmap->Lock(&rect, WICBitmapLockRead, lock.Put());
        if (FAILED(hr)) {
            return false;
        }

        UINT stride = 0;
        UINT bufSize = 0;
        BYTE* srcData = nullptr;
        if (FAILED(lock->GetStride(&stride)) ||
            FAILED(lock->GetDataPointer(&bufSize, &srcData)) || !srcData) {
            return false;
        }

        outPixels.assign(static_cast<size_t>(size) * size * 4, 0);

        if (settings.dropShadow) {
            CompositeShadowAndUnpremultiply(srcData, stride, size, outPixels);
        } else {
            UnpremultiplyRows(srcData, stride, size, outPixels);
        }

        return true;
    }

    // Encodes a straight BGRA top-down buffer as a PNG byte payload.
    bool EncodePngPayload(int size,
                          const std::vector<BYTE>& straightBgraTopDown,
                          std::vector<BYTE>& outPng) {
        if (!wic_ || straightBgraTopDown.size() < static_cast<size_t>(size) * size * 4) {
            return false;
        }

        ComPtr<IWICBitmap> bmp;
        HRESULT hr = wic_->CreateBitmapFromMemory(
            static_cast<UINT>(size), static_cast<UINT>(size),
            GUID_WICPixelFormat32bppBGRA, static_cast<UINT>(size * 4),
            static_cast<UINT>(straightBgraTopDown.size()),
            const_cast<BYTE*>(straightBgraTopDown.data()), bmp.Put());
        if (FAILED(hr)) {
            return false;
        }

        ComPtr<IStream> stream;
        if (FAILED(CreateStreamOnHGlobal(nullptr, TRUE, stream.Put()))) {
            return false;
        }

        ComPtr<IWICBitmapEncoder> encoder;
        if (FAILED(wic_->CreateEncoder(GUID_ContainerFormatPng, nullptr,
                                       encoder.Put()))) {
            return false;
        }
        if (FAILED(encoder->Initialize(stream.Get(), WICBitmapEncoderNoCache))) {
            return false;
        }

        ComPtr<IWICBitmapFrameEncode> frame;
        if (FAILED(encoder->CreateNewFrame(frame.Put(), nullptr))) {
            return false;
        }
        if (FAILED(frame->Initialize(nullptr)) ||
            FAILED(frame->SetSize(static_cast<UINT>(size),
                                  static_cast<UINT>(size)))) {
            return false;
        }

        WICPixelFormatGUID fmt = GUID_WICPixelFormat32bppBGRA;
        if (FAILED(frame->SetPixelFormat(&fmt)) ||
            FAILED(frame->WriteSource(bmp.Get(), nullptr)) ||
            FAILED(frame->Commit()) || FAILED(encoder->Commit())) {
            return false;
        }

        STATSTG st{};
        if (FAILED(stream->Stat(&st, STATFLAG_NONAME)) ||
            st.cbSize.HighPart != 0 || st.cbSize.LowPart == 0) {
            return false;
        }

        outPng.resize(st.cbSize.LowPart);
        LARGE_INTEGER zero{};
        stream->Seek(zero, STREAM_SEEK_SET, nullptr);
        ULONG bytesRead = 0;
        if (FAILED(stream->Read(outPng.data(), st.cbSize.LowPart, &bytesRead)) ||
            bytesRead != st.cbSize.LowPart) {
            return false;
        }
        return true;
    }

   private:
    ComPtr<IWICImagingFactory> wic_;
    ComPtr<ID2D1Factory> d2d_;

    D2D1::ColorF PrimaryFill(const ModSettings& s) const {
        return s.theme == CursorTheme::Light
                   ? D2D1::ColorF(0xFFFFFF, 1.0f)
                   : D2D1::ColorF(0x000000, 1.0f);
    }

    D2D1::ColorF PrimaryBorder(const ModSettings& s) const {
        return s.theme == CursorTheme::Light
                   ? D2D1::ColorF(0x000000, 1.0f)
                   : D2D1::ColorF(0xFFFFFF, 1.0f);
    }

    ComPtr<ID2D1SolidColorBrush> MakeBrush(ID2D1RenderTarget* rt,
                                           D2D1::ColorF color) {
        ComPtr<ID2D1SolidColorBrush> brush;
        rt->CreateSolidColorBrush(color, brush.Put());
        return brush;
    }

    ComPtr<ID2D1StrokeStyle> MakeRoundStrokeStyle(
        D2D1_LINE_JOIN join = D2D1_LINE_JOIN_ROUND) {
        ComPtr<ID2D1StrokeStyle> style;
        D2D1_STROKE_STYLE_PROPERTIES props = D2D1::StrokeStyleProperties(
            D2D1_CAP_STYLE_ROUND, D2D1_CAP_STYLE_ROUND, D2D1_CAP_STYLE_ROUND,
            join);
        d2d_->CreateStrokeStyle(props, nullptr, 0, style.Put());
        return style;
    }

    void DrawPolygonWithBorder(ID2D1RenderTarget* rt,
                               const D2D1_POINT_2F* pts,
                               size_t count,
                               D2D1::ColorF fillColor,
                               D2D1::ColorF borderColor,
                               float borderStrokeWidth,
                               D2D1_LINE_JOIN join = D2D1_LINE_JOIN_ROUND) {
        ComPtr<ID2D1PathGeometry> geo;
        if (FAILED(d2d_->CreatePathGeometry(geo.Put()))) {
            return;
        }
        ComPtr<ID2D1GeometrySink> sink;
        if (FAILED(geo->Open(sink.Put()))) {
            return;
        }
        sink->BeginFigure(pts[0], D2D1_FIGURE_BEGIN_FILLED);
        sink->AddLines(pts + 1, static_cast<UINT32>(count - 1));
        sink->EndFigure(D2D1_FIGURE_END_CLOSED);
        sink->Close();

        auto borderBrush = MakeBrush(rt, borderColor);
        auto fillBrush = MakeBrush(rt, fillColor);
        auto strokeStyle = MakeRoundStrokeStyle(join);

        if (borderBrush && borderStrokeWidth > 0.0f) {
            rt->DrawGeometry(geo.Get(), borderBrush.Get(), borderStrokeWidth,
                             strokeStyle.Get());
        }
        if (fillBrush) {
            rt->FillGeometry(geo.Get(), fillBrush.Get());
        }
    }

    void DrawArrowAt(ID2D1RenderTarget* rt,
                     float tipX,
                     float tipY,
                     float scale,
                     const ModSettings& s) {
        // Canonical macOS pointer polygon relative to tip (0, 0)
        constexpr D2D1_POINT_2F kRawArrow[] = {
            {0.0f, 0.0f},
            {0.0f, 20.2f},
            {4.7f, 15.8f},
            {7.8f, 23.0f},
            {10.5f, 21.8f},
            {7.4f, 14.6f},
            {14.2f, 14.6f},
        };
        D2D1_POINT_2F pts[std::size(kRawArrow)];
        for (size_t i = 0; i < std::size(kRawArrow); i++) {
            pts[i] = D2D1::Point2F(tipX + kRawArrow[i].x * scale,
                                   tipY + kRawArrow[i].y * scale);
        }
        DrawPolygonWithBorder(rt, pts, std::size(pts), PrimaryFill(s),
                              PrimaryBorder(s), 2.15f * scale,
                              D2D1_LINE_JOIN_ROUND);
    }

    void DrawBeachballAt(ID2D1RenderTarget* rt,
                         float cx,
                         float cy,
                         float radius,
                         int animFrame) {
        static constexpr UINT32 kColors[6] = {
            0xFF3B30,  // Red
            0xFF9500,  // Orange
            0xFFCC00,  // Yellow
            0x34C759,  // Green
            0x007AFF,  // Blue
            0xAF52DE,  // Purple
        };

        const float baseAngle =
            static_cast<float>(animFrame) *
            (2.0f * std::numbers::pi_v<float> / kBeachballFrameCount);

        // White outer halo rim for contrast
        auto rimBrush = MakeBrush(rt, D2D1::ColorF(0xFFFFFF, 0.92f));
        if (rimBrush) {
            rt->FillEllipse(
                D2D1::Ellipse(D2D1::Point2F(cx, cy), radius + 0.7f,
                              radius + 0.7f),
                rimBrush.Get());
        }

        // Six curved swirl wedges inside the circle
        const float sector = 2.0f * std::numbers::pi_v<float> / 6.0f;
        for (int i = 0; i < 6; i++) {
            const float a0 = baseAngle + i * sector;
            const float a1 = a0 + sector;
            const float ctrlA0 = a0 + 0.42f;
            const float ctrlA1 = a1 + 0.42f;

            const D2D1_POINT_2F center = D2D1::Point2F(cx, cy);
            const D2D1_POINT_2F p0 =
                D2D1::Point2F(cx + radius * std::cos(a0),
                              cy + radius * std::sin(a0));
            const D2D1_POINT_2F p1 =
                D2D1::Point2F(cx + radius * std::cos(a1),
                              cy + radius * std::sin(a1));

            const D2D1_POINT_2F c0 =
                D2D1::Point2F(cx + radius * 0.55f * std::cos(ctrlA0),
                              cy + radius * 0.55f * std::sin(ctrlA0));
            const D2D1_POINT_2F c1 =
                D2D1::Point2F(cx + radius * 0.55f * std::cos(ctrlA1),
                              cy + radius * 0.55f * std::sin(ctrlA1));

            ComPtr<ID2D1PathGeometry> wedge;
            if (FAILED(d2d_->CreatePathGeometry(wedge.Put()))) {
                continue;
            }
            ComPtr<ID2D1GeometrySink> sink;
            if (FAILED(wedge->Open(sink.Put()))) {
                continue;
            }
            sink->BeginFigure(center, D2D1_FIGURE_BEGIN_FILLED);
            sink->AddQuadraticBezier(D2D1::QuadraticBezierSegment(c0, p0));
            sink->AddArc(D2D1::ArcSegment(
                p1, D2D1::SizeF(radius, radius), 0.0f,
                D2D1_SWEEP_DIRECTION_CLOCKWISE, D2D1_ARC_SIZE_SMALL));
            sink->AddQuadraticBezier(D2D1::QuadraticBezierSegment(c1, center));
            sink->EndFigure(D2D1_FIGURE_END_CLOSED);
            sink->Close();

            auto brush = MakeBrush(rt, D2D1::ColorF(kColors[i], 1.0f));
            if (brush) {
                rt->FillGeometry(wedge.Get(), brush.Get());
            }
        }

        // Glossy top-left highlight & crisp subtle dark inner outline
        auto glossBrush = MakeBrush(rt, D2D1::ColorF(0xFFFFFF, 0.28f));
        if (glossBrush) {
            rt->FillEllipse(
                D2D1::Ellipse(D2D1::Point2F(cx - radius * 0.16f,
                                            cy - radius * 0.28f),
                              radius * 0.58f, radius * 0.36f),
                glossBrush.Get());
        }
        auto darkRim = MakeBrush(rt, D2D1::ColorF(0x1C1C1E, 0.45f));
        if (darkRim) {
            rt->DrawEllipse(
                D2D1::Ellipse(D2D1::Point2F(cx, cy), radius, radius),
                darkRim.Get(), std::max(0.55f, radius * 0.07f));
        }
    }

    void DrawIBeam(ID2D1RenderTarget* rt, const ModSettings& s) {
        auto style = MakeRoundStrokeStyle();
        auto buildBeam = [&](float strokeW, D2D1::ColorF color) {
            auto brush = MakeBrush(rt, color);
            if (!brush) {
                return;
            }
            // Central vertical shaft
            rt->DrawLine(D2D1::Point2F(16.0f, 6.2f), D2D1::Point2F(16.0f, 25.8f),
                         brush.Get(), strokeW, style.Get());
            // Top & bottom curved serifs (macOS I-beam wings)
            ComPtr<ID2D1PathGeometry> topSerif;
            if (SUCCEEDED(d2d_->CreatePathGeometry(topSerif.Put()))) {
                ComPtr<ID2D1GeometrySink> sink;
                if (SUCCEEDED(topSerif->Open(sink.Put()))) {
                    sink->BeginFigure(D2D1::Point2F(11.6f, 4.8f),
                                      D2D1_FIGURE_BEGIN_HOLLOW);
                    sink->AddQuadraticBezier(D2D1::QuadraticBezierSegment(
                        D2D1::Point2F(14.3f, 4.9f), D2D1::Point2F(16.0f, 6.6f)));
                    sink->AddQuadraticBezier(D2D1::QuadraticBezierSegment(
                        D2D1::Point2F(17.7f, 4.9f), D2D1::Point2F(20.4f, 4.8f)));
                    sink->EndFigure(D2D1_FIGURE_END_OPEN);
                    sink->Close();
                    rt->DrawGeometry(topSerif.Get(), brush.Get(), strokeW,
                                     style.Get());
                }
            }
            ComPtr<ID2D1PathGeometry> botSerif;
            if (SUCCEEDED(d2d_->CreatePathGeometry(botSerif.Put()))) {
                ComPtr<ID2D1GeometrySink> sink;
                if (SUCCEEDED(botSerif->Open(sink.Put()))) {
                    sink->BeginFigure(D2D1::Point2F(11.6f, 27.2f),
                                      D2D1_FIGURE_BEGIN_HOLLOW);
                    sink->AddQuadraticBezier(D2D1::QuadraticBezierSegment(
                        D2D1::Point2F(14.3f, 27.1f), D2D1::Point2F(16.0f, 25.4f)));
                    sink->AddQuadraticBezier(D2D1::QuadraticBezierSegment(
                        D2D1::Point2F(17.7f, 27.1f), D2D1::Point2F(20.4f, 27.2f)));
                    sink->EndFigure(D2D1_FIGURE_END_OPEN);
                    sink->Close();
                    rt->DrawGeometry(botSerif.Get(), brush.Get(), strokeW,
                                     style.Get());
                }
            }
            // Tiny subtle center horizontal tick
            rt->DrawLine(D2D1::Point2F(14.2f, 16.0f), D2D1::Point2F(17.8f, 16.0f),
                         brush.Get(), strokeW * 0.85f, style.Get());
        };
        buildBeam(3.0f, PrimaryBorder(s));
        buildBeam(1.35f, PrimaryFill(s));
    }

    void DrawCrosshair(ID2D1RenderTarget* rt, const ModSettings& s) {
        auto style = MakeRoundStrokeStyle();
        auto draw = [&](float strokeW, D2D1::ColorF color) {
            auto brush = MakeBrush(rt, color);
            if (!brush) {
                return;
            }
            rt->DrawLine(D2D1::Point2F(16.0f, 5.5f), D2D1::Point2F(16.0f, 26.5f),
                         brush.Get(), strokeW, style.Get());
            rt->DrawLine(D2D1::Point2F(5.5f, 16.0f), D2D1::Point2F(26.5f, 16.0f),
                         brush.Get(), strokeW, style.Get());
        };
        draw(3.6f, PrimaryBorder(s));
        draw(1.5f, PrimaryFill(s));
    }

    void DrawDoubleResizeArrow(ID2D1RenderTarget* rt,
                               float angleDeg,
                               const ModSettings& s) {
        D2D1::Matrix3x2F prev;
        rt->GetTransform(&prev);
        rt->SetTransform(
            D2D1::Matrix3x2F::Rotation(angleDeg, D2D1::Point2F(16.0f, 16.0f)) *
            prev);

        // Vertical double-headed macOS resize arrow centered at (16, 16)
        constexpr D2D1_POINT_2F kPts[] = {
            {16.0f, 4.2f},
            {21.2f, 10.2f},
            {17.5f, 10.2f},
            {17.5f, 21.8f},
            {21.2f, 21.8f},
            {16.0f, 27.8f},
            {10.8f, 21.8f},
            {14.5f, 21.8f},
            {14.5f, 10.2f},
            {10.8f, 10.2f},
        };
        DrawPolygonWithBorder(rt, kPts, std::size(kPts), PrimaryFill(s),
                              PrimaryBorder(s), 2.1f);
        rt->SetTransform(prev);
    }

    void DrawSizeAll(ID2D1RenderTarget* rt, const ModSettings& s) {
        constexpr D2D1_POINT_2F kPts[] = {
            {16.0f, 4.0f},   {20.0f, 8.8f},  {17.3f, 8.8f},  {17.3f, 14.7f},
            {23.2f, 14.7f}, {23.2f, 12.0f}, {28.0f, 16.0f}, {23.2f, 20.0f},
            {23.2f, 17.3f}, {17.3f, 17.3f}, {17.3f, 23.2f}, {20.0f, 23.2f},
            {16.0f, 28.0f}, {12.0f, 23.2f}, {14.7f, 23.2f}, {14.7f, 17.3f},
            {8.8f, 17.3f},  {8.8f, 20.0f},  {4.0f, 16.0f},  {8.8f, 12.0f},
            {8.8f, 14.7f},  {14.7f, 14.7f}, {14.7f, 8.8f},  {12.0f, 8.8f},
        };
        DrawPolygonWithBorder(rt, kPts, std::size(kPts), PrimaryFill(s),
                              PrimaryBorder(s), 2.0f);
    }

    void DrawUpArrow(ID2D1RenderTarget* rt, const ModSettings& s) {
        constexpr D2D1_POINT_2F kPts[] = {
            {16.0f, 3.0f},
            {23.0f, 12.2f},
            {18.1f, 12.2f},
            {18.1f, 28.0f},
            {13.9f, 28.0f},
            {13.9f, 12.2f},
            {9.0f, 12.2f},
        };
        DrawPolygonWithBorder(rt, kPts, std::size(kPts), PrimaryFill(s),
                              PrimaryBorder(s), 2.15f);
    }

    void DrawNo(ID2D1RenderTarget* rt) {
        auto whiteBrush = MakeBrush(rt, D2D1::ColorF(0xFFFFFF, 1.0f));
        auto redBrush = MakeBrush(rt, D2D1::ColorF(0xE53935, 1.0f));
        auto style = MakeRoundStrokeStyle();
        if (!whiteBrush || !redBrush) {
            return;
        }
        const D2D1_ELLIPSE ring =
            D2D1::Ellipse(D2D1::Point2F(16.0f, 16.0f), 9.8f, 9.8f);
        // Outer white border
        rt->DrawEllipse(ring, whiteBrush.Get(), 4.8f);
        rt->DrawLine(D2D1::Point2F(9.1f, 9.1f), D2D1::Point2F(22.9f, 22.9f),
                     whiteBrush.Get(), 4.5f, style.Get());
        // Red ring + slash
        rt->DrawEllipse(ring, redBrush.Get(), 2.8f);
        rt->DrawLine(D2D1::Point2F(9.1f, 9.1f), D2D1::Point2F(22.9f, 22.9f),
                     redBrush.Get(), 2.5f, style.Get());
    }

    void DrawPointingHand(ID2D1RenderTarget* rt, const ModSettings& s) {
        // Classic macOS gloved pointing hand (index finger tip at ~(13.0, 3.2))
        ComPtr<ID2D1PathGeometry> hand;
        if (FAILED(d2d_->CreatePathGeometry(hand.Put()))) {
            return;
        }
        ComPtr<ID2D1GeometrySink> sink;
        if (FAILED(hand->Open(sink.Put()))) {
            return;
        }

        // Index finger -> middle/ring/pinky knuckles -> right palm -> wrist ->
        // thumb -> back up index finger
        sink->BeginFigure(D2D1::Point2F(11.3f, 14.5f),
                          D2D1_FIGURE_BEGIN_FILLED);
        // Left side of index finger going up to tip
        sink->AddLine(D2D1::Point2F(11.3f, 5.1f));
        sink->AddArc(D2D1::ArcSegment(
            D2D1::Point2F(14.7f, 5.1f), D2D1::SizeF(1.7f, 1.9f), 0.0f,
            D2D1_SWEEP_DIRECTION_CLOCKWISE, D2D1_ARC_SIZE_SMALL));
        // Down right side of index finger
        sink->AddLine(D2D1::Point2F(14.7f, 12.2f));
        // Middle finger arch
        sink->AddArc(D2D1::ArcSegment(
            D2D1::Point2F(18.0f, 12.6f), D2D1::SizeF(1.65f, 1.5f), 0.0f,
            D2D1_SWEEP_DIRECTION_CLOCKWISE, D2D1_ARC_SIZE_SMALL));
        // Ring finger arch
        sink->AddArc(D2D1::ArcSegment(
            D2D1::Point2F(21.2f, 13.4f), D2D1::SizeF(1.6f, 1.5f), 0.0f,
            D2D1_SWEEP_DIRECTION_CLOCKWISE, D2D1_ARC_SIZE_SMALL));
        // Pinky arch
        sink->AddArc(D2D1::ArcSegment(
            D2D1::Point2F(24.1f, 14.7f), D2D1::SizeF(1.5f, 1.5f), 0.0f,
            D2D1_SWEEP_DIRECTION_CLOCKWISE, D2D1_ARC_SIZE_SMALL));
        // Right side down to palm & wrist
        sink->AddLine(D2D1::Point2F(24.1f, 19.8f));
        sink->AddQuadraticBezier(D2D1::QuadraticBezierSegment(
            D2D1::Point2F(24.0f, 24.4f), D2D1::Point2F(21.7f, 27.6f)));
        sink->AddLine(D2D1::Point2F(13.0f, 27.6f));
        // Left palm / thumb base
        sink->AddQuadraticBezier(D2D1::QuadraticBezierSegment(
            D2D1::Point2F(9.6f, 24.0f), D2D1::Point2F(6.9f, 19.6f)));
        // Thumb tip curving in toward index base
        sink->AddArc(D2D1::ArcSegment(
            D2D1::Point2F(9.8f, 16.5f), D2D1::SizeF(1.9f, 1.9f), 0.0f,
            D2D1_SWEEP_DIRECTION_CLOCKWISE, D2D1_ARC_SIZE_SMALL));
        sink->AddLine(D2D1::Point2F(11.3f, 17.8f));
        sink->EndFigure(D2D1_FIGURE_END_CLOSED);
        sink->Close();

        // In macOS, the glove fill is white and outline is black (or dark)
        D2D1::ColorF gloveFill = s.theme == CursorTheme::Light
                                     ? D2D1::ColorF(0x1C1C1E, 1.0f)
                                     : D2D1::ColorF(0xFFFFFF, 1.0f);
        D2D1::ColorF gloveBorder = s.theme == CursorTheme::Light
                                       ? D2D1::ColorF(0xFFFFFF, 1.0f)
                                       : D2D1::ColorF(0x000000, 1.0f);

        auto fillBrush = MakeBrush(rt, gloveFill);
        auto borderBrush = MakeBrush(rt, gloveBorder);
        auto creaseBrush = MakeBrush(
            rt, s.theme == CursorTheme::Light ? D2D1::ColorF(0xFFFFFF, 0.7f)
                                              : D2D1::ColorF(0x000000, 0.75f));
        auto style = MakeRoundStrokeStyle();

        if (fillBrush) {
            rt->FillGeometry(hand.Get(), fillBrush.Get());
        }
        if (borderBrush) {
            rt->DrawGeometry(hand.Get(), borderBrush.Get(), 1.6f, style.Get());
        }
        // Subtle knuckle creases between tucked fingers + palm lines
        if (creaseBrush) {
            rt->DrawLine(D2D1::Point2F(14.7f, 12.2f), D2D1::Point2F(14.7f, 16.2f),
                         creaseBrush.Get(), 1.05f, style.Get());
            rt->DrawLine(D2D1::Point2F(18.0f, 12.6f), D2D1::Point2F(18.0f, 16.6f),
                         creaseBrush.Get(), 1.05f, style.Get());
            rt->DrawLine(D2D1::Point2F(21.2f, 13.4f), D2D1::Point2F(21.2f, 17.0f),
                         creaseBrush.Get(), 1.05f, style.Get());
        }
    }

    void DrawHelp(ID2D1RenderTarget* rt, const ModSettings& s) {
        DrawArrowAt(rt, 5.0f, 2.5f, 0.85f, s);

        // Crisp circular "?" badge at bottom-right (22.2, 22.0)
        const float cx = 22.2f;
        const float cy = 22.0f;
        const float r = 6.2f;
        auto borderBrush = MakeBrush(rt, PrimaryBorder(s));
        auto fillBrush = MakeBrush(rt, D2D1::ColorF(0x007AFF, 1.0f));
        auto whiteBrush = MakeBrush(rt, D2D1::ColorF(0xFFFFFF, 1.0f));
        auto style = MakeRoundStrokeStyle();

        if (borderBrush) {
            rt->FillEllipse(D2D1::Ellipse(D2D1::Point2F(cx, cy), r + 1.0f,
                                          r + 1.0f),
                            borderBrush.Get());
        }
        if (fillBrush) {
            rt->FillEllipse(D2D1::Ellipse(D2D1::Point2F(cx, cy), r, r),
                            fillBrush.Get());
        }
        if (whiteBrush) {
            ComPtr<ID2D1PathGeometry> q;
            if (SUCCEEDED(d2d_->CreatePathGeometry(q.Put()))) {
                ComPtr<ID2D1GeometrySink> sink;
                if (SUCCEEDED(q->Open(sink.Put()))) {
                    sink->BeginFigure(D2D1::Point2F(cx - 1.9f, cy - 1.6f),
                                      D2D1_FIGURE_BEGIN_HOLLOW);
                    sink->AddArc(D2D1::ArcSegment(
                        D2D1::Point2F(cx + 1.9f, cy - 1.3f),
                        D2D1::SizeF(2.0f, 1.9f), 0.0f,
                        D2D1_SWEEP_DIRECTION_CLOCKWISE, D2D1_ARC_SIZE_LARGE));
                    sink->AddQuadraticBezier(D2D1::QuadraticBezierSegment(
                        D2D1::Point2F(cx + 1.9f, cy + 0.1f),
                        D2D1::Point2F(cx, cy + 0.7f)));
                    sink->AddLine(D2D1::Point2F(cx, cy + 1.7f));
                    sink->EndFigure(D2D1_FIGURE_END_OPEN);
                    sink->Close();
                    rt->DrawGeometry(q.Get(), whiteBrush.Get(), 1.4f,
                                     style.Get());
                }
            }
            rt->FillEllipse(
                D2D1::Ellipse(D2D1::Point2F(cx, cy + 3.4f), 0.85f, 0.85f),
                whiteBrush.Get());
        }
    }

    void DrawNWPen(ID2D1RenderTarget* rt, const ModSettings& s) {
        // Sleek Apple-Pencil / pen body pointing to tip (4.5, 4.5)
        constexpr D2D1_POINT_2F kBody[] = {
            {4.5f, 4.5f},
            {11.0f, 6.9f},
            {26.8f, 22.7f},
            {22.7f, 26.8f},
            {6.9f, 11.0f},
        };
        DrawPolygonWithBorder(rt, kBody, std::size(kBody), PrimaryFill(s),
                              PrimaryBorder(s), 2.0f);

        auto accentBrush = MakeBrush(
            rt, s.theme == CursorTheme::Light ? D2D1::ColorF(0x3A3A3C, 1.0f)
                                              : D2D1::ColorF(0xD1D1D6, 1.0f));
        auto style = MakeRoundStrokeStyle();
        if (accentBrush) {
            rt->DrawLine(D2D1::Point2F(8.0f, 10.6f), D2D1::Point2F(10.6f, 8.0f),
                         accentBrush.Get(), 1.3f, style.Get());
        }
    }

    void DrawPin(ID2D1RenderTarget* rt, const ModSettings& s) {
        DrawArrowAt(rt, 5.0f, 2.5f, 0.85f, s);

        // Red macOS map-pin badge at bottom-right
        ComPtr<ID2D1PathGeometry> pin;
        if (SUCCEEDED(d2d_->CreatePathGeometry(pin.Put()))) {
            ComPtr<ID2D1GeometrySink> sink;
            if (SUCCEEDED(pin->Open(sink.Put()))) {
                const float cx = 22.0f;
                const float cy = 19.0f;
                const float r = 4.6f;
                sink->BeginFigure(D2D1::Point2F(cx - r * 0.82f, cy + r * 0.55f),
                                  D2D1_FIGURE_BEGIN_FILLED);
                sink->AddArc(D2D1::ArcSegment(
                    D2D1::Point2F(cx + r * 0.82f, cy + r * 0.55f),
                    D2D1::SizeF(r, r), 0.0f, D2D1_SWEEP_DIRECTION_CLOCKWISE,
                    D2D1_ARC_SIZE_LARGE));
                sink->AddLine(D2D1::Point2F(cx, 28.0f));
                sink->EndFigure(D2D1_FIGURE_END_CLOSED);
                sink->Close();

                auto border = MakeBrush(rt, D2D1::ColorF(0xFFFFFF, 1.0f));
                auto red = MakeBrush(rt, D2D1::ColorF(0xFF3B30, 1.0f));
                auto style = MakeRoundStrokeStyle();
                if (border) {
                    rt->DrawGeometry(pin.Get(), border.Get(), 2.0f,
                                     style.Get());
                }
                if (red) {
                    rt->FillGeometry(pin.Get(), red.Get());
                }
                if (border) {
                    rt->FillEllipse(D2D1::Ellipse(D2D1::Point2F(cx, cy), 1.6f,
                                                  1.6f),
                                    border.Get());
                }
            }
        }
    }

    void DrawPerson(ID2D1RenderTarget* rt, const ModSettings& s) {
        DrawArrowAt(rt, 5.0f, 2.5f, 0.85f, s);

        // Person badge at bottom-right
        const float cx = 22.2f;
        const float cy = 22.0f;
        const float r = 6.2f;
        auto borderBrush = MakeBrush(rt, PrimaryBorder(s));
        auto fillBrush = MakeBrush(rt, D2D1::ColorF(0x34C759, 1.0f));
        auto whiteBrush = MakeBrush(rt, D2D1::ColorF(0xFFFFFF, 1.0f));

        if (borderBrush) {
            rt->FillEllipse(D2D1::Ellipse(D2D1::Point2F(cx, cy), r + 1.0f,
                                          r + 1.0f),
                            borderBrush.Get());
        }
        if (fillBrush) {
            rt->FillEllipse(D2D1::Ellipse(D2D1::Point2F(cx, cy), r, r),
                            fillBrush.Get());
        }
        if (whiteBrush) {
            rt->FillEllipse(
                D2D1::Ellipse(D2D1::Point2F(cx, cy - 1.8f), 1.75f, 1.75f),
                whiteBrush.Get());
            ComPtr<ID2D1PathGeometry> shoulders;
            if (SUCCEEDED(d2d_->CreatePathGeometry(shoulders.Put()))) {
                ComPtr<ID2D1GeometrySink> sink;
                if (SUCCEEDED(shoulders->Open(sink.Put()))) {
                    sink->BeginFigure(D2D1::Point2F(cx - 3.3f, cy + 3.7f),
                                      D2D1_FIGURE_BEGIN_FILLED);
                    sink->AddArc(D2D1::ArcSegment(
                        D2D1::Point2F(cx + 3.3f, cy + 3.7f),
                        D2D1::SizeF(3.3f, 2.9f), 0.0f,
                        D2D1_SWEEP_DIRECTION_CLOCKWISE, D2D1_ARC_SIZE_SMALL));
                    sink->EndFigure(D2D1_FIGURE_END_CLOSED);
                    sink->Close();
                    rt->FillGeometry(shoulders.Get(), whiteBrush.Get());
                }
            }
        }
    }

    void DrawCursor(ID2D1RenderTarget* rt,
                    CursorKind kind,
                    int animFrame,
                    const ModSettings& s) {
        switch (kind) {
            case CursorKind::Arrow:
                DrawArrowAt(rt, 7.0f, 2.5f, 1.0f, s);
                break;
            case CursorKind::IBeam:
                DrawIBeam(rt, s);
                break;
            case CursorKind::Wait:
                DrawBeachballAt(rt, 16.0f, 16.0f, 10.6f, animFrame);
                break;
            case CursorKind::Crosshair:
                DrawCrosshair(rt, s);
                break;
            case CursorKind::UpArrow:
                DrawUpArrow(rt, s);
                break;
            case CursorKind::SizeNWSE:
                DrawDoubleResizeArrow(rt, -45.0f, s);
                break;
            case CursorKind::SizeNESW:
                DrawDoubleResizeArrow(rt, 45.0f, s);
                break;
            case CursorKind::SizeWE:
                DrawDoubleResizeArrow(rt, 90.0f, s);
                break;
            case CursorKind::SizeNS:
                DrawDoubleResizeArrow(rt, 0.0f, s);
                break;
            case CursorKind::SizeAll:
                DrawSizeAll(rt, s);
                break;
            case CursorKind::No:
                DrawNo(rt);
                break;
            case CursorKind::Hand:
                DrawPointingHand(rt, s);
                break;
            case CursorKind::AppStarting:
                DrawArrowAt(rt, 4.5f, 2.5f, 0.80f, s);
                DrawBeachballAt(rt, 21.8f, 21.8f, 6.2f, animFrame);
                break;
            case CursorKind::Help:
                DrawHelp(rt, s);
                break;
            case CursorKind::NWPen:
                DrawNWPen(rt, s);
                break;
            case CursorKind::Pin:
                DrawPin(rt, s);
                break;
            case CursorKind::Person:
                DrawPerson(rt, s);
                break;
            case CursorKind::Count:
                break;
        }
    }

    static void BoxBlurHorizontal(const float* src,
                                  float* dst,
                                  int w,
                                  int h,
                                  int radius) {
        const float inv = 1.0f / static_cast<float>(2 * radius + 1);
        for (int y = 0; y < h; y++) {
            const float* row = src + y * w;
            float* outRow = dst + y * w;
            float sum = 0.0f;
            for (int k = -radius; k <= radius; k++) {
                const int cx = std::clamp(k, 0, w - 1);
                sum += row[cx];
            }
            for (int x = 0; x < w; x++) {
                outRow[x] = sum * inv;
                const int addX = std::min(x + radius + 1, w - 1);
                const int remX = std::max(x - radius, 0);
                sum += row[addX] - row[remX];
            }
        }
    }

    static void BoxBlurVertical(const float* src,
                                float* dst,
                                int w,
                                int h,
                                int radius) {
        const float inv = 1.0f / static_cast<float>(2 * radius + 1);
        for (int x = 0; x < w; x++) {
            float sum = 0.0f;
            for (int k = -radius; k <= radius; k++) {
                const int cy = std::clamp(k, 0, h - 1);
                sum += src[cy * w + x];
            }
            for (int y = 0; y < h; y++) {
                dst[y * w + x] = sum * inv;
                const int addY = std::min(y + radius + 1, h - 1);
                const int remY = std::max(y - radius, 0);
                sum += src[addY * w + x] - src[remY * w + x];
            }
        }
    }

    static void UnpremultiplyRows(const BYTE* srcData,
                                  UINT stride,
                                  int size,
                                  std::vector<BYTE>& outPixels) {
        for (int y = 0; y < size; y++) {
            const BYTE* row = srcData + static_cast<size_t>(y) * stride;
            BYTE* dst = outPixels.data() + static_cast<size_t>(y) * size * 4;
            for (int x = 0; x < size; x++) {
                const BYTE a = row[x * 4 + 3];
                if (a == 0) {
                    dst[x * 4 + 0] = 0;
                    dst[x * 4 + 1] = 0;
                    dst[x * 4 + 2] = 0;
                    dst[x * 4 + 3] = 0;
                } else if (a == 255) {
                    dst[x * 4 + 0] = row[x * 4 + 0];
                    dst[x * 4 + 1] = row[x * 4 + 1];
                    dst[x * 4 + 2] = row[x * 4 + 2];
                    dst[x * 4 + 3] = 255;
                } else {
                    const float inv = 255.0f / static_cast<float>(a);
                    dst[x * 4 + 0] = static_cast<BYTE>(
                        std::min(255, static_cast<int>(std::lround(row[x * 4 + 0] * inv))));
                    dst[x * 4 + 1] = static_cast<BYTE>(
                        std::min(255, static_cast<int>(std::lround(row[x * 4 + 1] * inv))));
                    dst[x * 4 + 2] = static_cast<BYTE>(
                        std::min(255, static_cast<int>(std::lround(row[x * 4 + 2] * inv))));
                    dst[x * 4 + 3] = a;
                }
            }
        }
    }

    static void CompositeShadowAndUnpremultiply(const BYTE* srcData,
                                                UINT stride,
                                                int size,
                                                std::vector<BYTE>& outPixels) {
        const size_t pxCount = static_cast<size_t>(size) * size;
        std::vector<float> alphaBuf(pxCount, 0.0f);
        std::vector<float> tmpBuf(pxCount, 0.0f);

        const int shiftY = std::max(1, static_cast<int>(std::lround(size * 0.025f)));
        const int shiftX = static_cast<int>(std::lround(size * 0.008f));

        for (int y = 0; y < size; y++) {
            const int srcY = y - shiftY;
            if (srcY < 0 || srcY >= size) {
                continue;
            }
            const BYTE* row = srcData + static_cast<size_t>(srcY) * stride;
            for (int x = 0; x < size; x++) {
                const int srcX = x - shiftX;
                if (srcX >= 0 && srcX < size) {
                    alphaBuf[static_cast<size_t>(y) * size + x] =
                        row[srcX * 4 + 3] / 255.0f;
                }
            }
        }

        // Two box passes closely approximate a soft macOS cursor shadow
        const int radius = std::max(1, static_cast<int>(std::lround(size * 0.028f)));
        for (int pass = 0; pass < 2; pass++) {
            BoxBlurHorizontal(alphaBuf.data(), tmpBuf.data(), size, size, radius);
            BoxBlurVertical(tmpBuf.data(), alphaBuf.data(), size, size, radius);
        }

        constexpr float kShadowOpacity = 0.36f;
        for (int y = 0; y < size; y++) {
            const BYTE* fgRow = srcData + static_cast<size_t>(y) * stride;
            BYTE* dst = outPixels.data() + static_cast<size_t>(y) * size * 4;
            for (int x = 0; x < size; x++) {
                const float fgB = fgRow[x * 4 + 0] / 255.0f;
                const float fgG = fgRow[x * 4 + 1] / 255.0f;
                const float fgR = fgRow[x * 4 + 2] / 255.0f;
                const float fgA = fgRow[x * 4 + 3] / 255.0f;

                const float shA =
                    std::clamp(alphaBuf[static_cast<size_t>(y) * size + x] *
                                   kShadowOpacity,
                               0.0f, 1.0f);

                // Black shadow underneath premultiplied foreground:
                // outPremulRGB = fgPremulRGB (shadow RGB is 0)
                // outA = fgA + shA * (1 - fgA)
                const float outA = std::clamp(fgA + shA * (1.0f - fgA), 0.0f, 1.0f);
                if (outA <= 1e-4f) {
                    dst[x * 4 + 0] = 0;
                    dst[x * 4 + 1] = 0;
                    dst[x * 4 + 2] = 0;
                    dst[x * 4 + 3] = 0;
                } else {
                    const float invA = 255.0f / outA;
                    dst[x * 4 + 0] = static_cast<BYTE>(
                        std::clamp(std::lround(fgB * invA), 0L, 255L));
                    dst[x * 4 + 1] = static_cast<BYTE>(
                        std::clamp(std::lround(fgG * invA), 0L, 255L));
                    dst[x * 4 + 2] = static_cast<BYTE>(
                        std::clamp(std::lround(fgR * invA), 0L, 255L));
                    dst[x * 4 + 3] = static_cast<BYTE>(
                        std::clamp(std::lround(outA * 255.0f), 0L, 255L));
                }
            }
        }
    }
};

////////////////////////////////////////////////////////////////////////////////
// CUR / ANI File Builders

void AppendU16(std::vector<BYTE>& out, WORD v) {
    out.push_back(static_cast<BYTE>(v & 0xFF));
    out.push_back(static_cast<BYTE>((v >> 8) & 0xFF));
}

void AppendU32(std::vector<BYTE>& out, DWORD v) {
    out.push_back(static_cast<BYTE>(v & 0xFF));
    out.push_back(static_cast<BYTE>((v >> 8) & 0xFF));
    out.push_back(static_cast<BYTE>((v >> 16) & 0xFF));
    out.push_back(static_cast<BYTE>((v >> 24) & 0xFF));
}

struct CurImageEntry {
    int size;
    WORD hotX;
    WORD hotY;
    std::vector<BYTE> payload;
};

std::vector<BYTE> BuildDibPayload(int size,
                                  const std::vector<BYTE>& straightBgraTopDown) {
    std::vector<BYTE> out;
    const int maskStride = ((size + 31) / 32) * 4;
    out.reserve(40 + static_cast<size_t>(size) * size * 4 +
                static_cast<size_t>(maskStride) * size);

    // BITMAPINFOHEADER
    AppendU32(out, 40);
    AppendU32(out, static_cast<DWORD>(size));
    AppendU32(out, static_cast<DWORD>(size * 2));  // XOR + AND masks
    AppendU16(out, 1);
    AppendU16(out, 32);
    AppendU32(out, BI_RGB);
    AppendU32(out, 0);
    AppendU32(out, 0);
    AppendU32(out, 0);
    AppendU32(out, 0);
    AppendU32(out, 0);

    // Bottom-up BGRA pixels
    for (int y = size - 1; y >= 0; y--) {
        const BYTE* row =
            straightBgraTopDown.data() + static_cast<size_t>(y) * size * 4;
        out.insert(out.end(), row, row + static_cast<size_t>(size) * 4);
    }

    // Bottom-up 1bpp AND mask: 0 where alpha > 0, 1 where alpha == 0
    for (int y = size - 1; y >= 0; y--) {
        const BYTE* row =
            straightBgraTopDown.data() + static_cast<size_t>(y) * size * 4;
        for (int byteIdx = 0; byteIdx < maskStride; byteIdx++) {
            BYTE maskByte = 0;
            for (int bit = 0; bit < 8; bit++) {
                const int x = byteIdx * 8 + bit;
                if (x < size && row[x * 4 + 3] == 0) {
                    maskByte |= static_cast<BYTE>(0x80 >> bit);
                }
            }
            out.push_back(maskByte);
        }
    }

    return out;
}

std::vector<BYTE> BuildCurFile(const std::vector<CurImageEntry>& entries) {
    std::vector<BYTE> file;
    AppendU16(file, 0);  // Reserved
    AppendU16(file, 2);  // Cursor type
    AppendU16(file, static_cast<WORD>(entries.size()));

    DWORD offset = 6 + 16 * static_cast<DWORD>(entries.size());
    for (const auto& e : entries) {
        file.push_back(e.size >= 256 ? 0 : static_cast<BYTE>(e.size));
        file.push_back(e.size >= 256 ? 0 : static_cast<BYTE>(e.size));
        file.push_back(0);
        file.push_back(0);
        AppendU16(file, e.hotX);
        AppendU16(file, e.hotY);
        AppendU32(file, static_cast<DWORD>(e.payload.size()));
        AppendU32(file, offset);
        offset += static_cast<DWORD>(e.payload.size());
    }

    for (const auto& e : entries) {
        file.insert(file.end(), e.payload.begin(), e.payload.end());
    }
    return file;
}

std::vector<BYTE> BuildAniFile(const std::vector<std::vector<BYTE>>& curFrames,
                               DWORD jiffiesPerFrame) {
    // Compute LIST 'fram' content size first
    DWORD framPayloadSize = 4;  // 'fram'
    for (const auto& cur : curFrames) {
        DWORD padded = static_cast<DWORD>((cur.size() + 1) & ~size_t(1));
        framPayloadSize += 8 + padded;
    }

    // Total RIFF content size: 'ACON' (4) + 'anih' chunk (8+36) + 'LIST' chunk (8+framPayloadSize)
    const DWORD riffSize = 4 + (8 + 36) + (8 + framPayloadSize);

    std::vector<BYTE> ani;
    ani.reserve(8 + riffSize);

    auto appendTag = [&](const char tag[4]) {
        ani.push_back(static_cast<BYTE>(tag[0]));
        ani.push_back(static_cast<BYTE>(tag[1]));
        ani.push_back(static_cast<BYTE>(tag[2]));
        ani.push_back(static_cast<BYTE>(tag[3]));
    };

    appendTag("RIFF");
    AppendU32(ani, riffSize);
    appendTag("ACON");

    // 'anih' chunk (ANIHEADER = 36 bytes)
    appendTag("anih");
    AppendU32(ani, 36);
    AppendU32(ani, 36);
    AppendU32(ani, static_cast<DWORD>(curFrames.size()));  // cFrames
    AppendU32(ani, static_cast<DWORD>(curFrames.size()));  // cSteps
    AppendU32(ani, 0);                                     // cx
    AppendU32(ani, 0);                                     // cy
    AppendU32(ani, 0);                                     // cBitCount
    AppendU32(ani, 0);                                     // cPlanes
    AppendU32(ani, jiffiesPerFrame);                       // JifRate
    AppendU32(ani, 1);                                     // AF_ICON

    appendTag("LIST");
    AppendU32(ani, framPayloadSize);
    appendTag("fram");

    for (const auto& cur : curFrames) {
        appendTag("icon");
        AppendU32(ani, static_cast<DWORD>(cur.size()));
        ani.insert(ani.end(), cur.begin(), cur.end());
        if (cur.size() & 1) {
            ani.push_back(0);
        }
    }

    return ani;
}

bool WriteAllBytes(PCWSTR path, const std::vector<BYTE>& data) {
    HANDLE f = CreateFileW(path, GENERIC_WRITE, 0, nullptr, CREATE_ALWAYS,
                           FILE_ATTRIBUTE_NORMAL, nullptr);
    if (f == INVALID_HANDLE_VALUE) {
        return false;
    }
    DWORD written = 0;
    const bool ok =
        WriteFile(f, data.data(), static_cast<DWORD>(data.size()), &written,
                  nullptr) &&
        written == data.size();
    CloseHandle(f);
    if (!ok) {
        DeleteFileW(path);
    }
    return ok;
}

////////////////////////////////////////////////////////////////////////////////
// Asset Cache Manager

std::atomic<bool> g_unloading{false};

void DeleteDirectoryRecursive(PCWSTR dirPath) {
    WCHAR pattern[MAX_PATH];
    if (swprintf_s(pattern, L"%s\\*", dirPath) <= 0) {
        return;
    }
    WIN32_FIND_DATAW fd;
    HANDLE hFind = FindFirstFileW(pattern, &fd);
    if (hFind == INVALID_HANDLE_VALUE) {
        RemoveDirectoryW(dirPath);
        return;
    }
    do {
        if (wcscmp(fd.cFileName, L".") == 0 ||
            wcscmp(fd.cFileName, L"..") == 0) {
            continue;
        }
        WCHAR child[MAX_PATH];
        if (swprintf_s(child, L"%s\\%s", dirPath, fd.cFileName) > 0) {
            if (fd.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY) {
                DeleteDirectoryRecursive(child);
            } else {
                DeleteFileW(child);
            }
        }
    } while (FindNextFileW(hFind, &fd));
    FindClose(hFind);
    RemoveDirectoryW(dirPath);
}

class CursorAssetCache {
   public:
    bool PrepareCache(VectorCursorRenderer& renderer,
                      const ModSettings& settings,
                      int normalSize) {
        WCHAR storage[MAX_PATH];
        size_t len = Wh_GetModStoragePath(storage, MAX_PATH);
        if (len == 0 || len + 80 >= MAX_PATH) {
            return false;
        }
        if (storage[len - 1] == L'\\') {
            storage[--len] = L'\0';
        }
        CreateDirectoryW(storage, nullptr);

        DWORD sessionId = 0;
        ProcessIdToSessionId(GetCurrentProcessId(), &sessionId);

        WCHAR sig[64];
        swprintf_s(sig, L"v%d_%s_s%d_n%d_p%lu", kCacheFormatVersion,
                   settings.theme == CursorTheme::Light ? L"light" : L"dark",
                   settings.dropShadow ? 1 : 0, normalSize, sessionId);

        WCHAR targetDir[MAX_PATH];
        if (swprintf_s(targetDir, L"%s\\%s", storage, sig) <= 0) {
            return false;
        }

        // Remove stale caches for other settings within the current session only
        WCHAR sessionSuffix[32];
        swprintf_s(sessionSuffix, L"_p%lu", sessionId);
        CleanupOldCaches(storage, sig, sessionSuffix);

        wcscpy_s(cacheDir_, targetDir);
        CreateDirectoryW(cacheDir_, nullptr);

        WCHAR readyFlag[MAX_PATH];
        swprintf_s(readyFlag, L"%s\\.ready", cacheDir_);
        if (GetFileAttributesW(readyFlag) != INVALID_FILE_ATTRIBUTES) {
            return true;
        }

        // Build sorted unique mip sizes up to 256 (max expressible .cur ICONDIRENTRY size)
        std::vector<int> mips = {normalSize, 32, 48, 64, 96, 128, 192, 256};
        std::sort(mips.begin(), mips.end());
        mips.erase(std::unique(mips.begin(), mips.end()), mips.end());

        std::vector<BYTE> px;
        for (size_t i = 0; i < kCursorCount; i++) {
            if (g_unloading.load(std::memory_order_relaxed)) {
                return false;
            }
            const CursorDescriptor& desc = kCursors[i];
            if (!desc.isAnimated) {
                std::vector<CurImageEntry> entries;
                for (int sz : mips) {
                    if (g_unloading.load(std::memory_order_relaxed)) {
                        return false;
                    }
                    if (!renderer.RenderStraightBGRA(desc.kind, sz, 0, settings,
                                                     px)) {
                        return false;
                    }
                    std::vector<BYTE> payload;
                    if (sz <= 64) {
                        payload = BuildDibPayload(sz, px);
                    } else {
                        if (!renderer.EncodePngPayload(sz, px, payload)) {
                            return false;
                        }
                    }
                    const WORD hx = static_cast<WORD>(std::clamp<long>(
                        std::lround(desc.hotX * sz / 32.0f), 0, sz - 1));
                    const WORD hy = static_cast<WORD>(std::clamp<long>(
                        std::lround(desc.hotY * sz / 32.0f), 0, sz - 1));
                    entries.push_back({sz, hx, hy, std::move(payload)});
                }
                WCHAR curPath[MAX_PATH];
                GetStaticCurPath(i, curPath);
                if (!WriteAllBytes(curPath, BuildCurFile(entries))) {
                    return false;
                }
            } else {
                // Generate multi-res .cur for every animation frame (for shake & static fallback)
                // plus an uncompressed normalSize .ani for idle beachball spinning.
                std::vector<std::vector<BYTE>> aniFrames;
                aniFrames.reserve(kBeachballFrameCount);

                for (int f = 0; f < kBeachballFrameCount; f++) {
                    if (g_unloading.load(std::memory_order_relaxed)) {
                        return false;
                    }
                    std::vector<CurImageEntry> frameEntries;
                    for (int sz : mips) {
                        if (!renderer.RenderStraightBGRA(desc.kind, sz, f,
                                                         settings, px)) {
                            return false;
                        }
                        const WORD hx = static_cast<WORD>(std::clamp<long>(
                            std::lround(desc.hotX * sz / 32.0f), 0, sz - 1));
                        const WORD hy = static_cast<WORD>(std::clamp<long>(
                            std::lround(desc.hotY * sz / 32.0f), 0, sz - 1));

                        if (sz == normalSize) {
                            std::vector<CurImageEntry> single = {
                                {sz, hx, hy, BuildDibPayload(sz, px)}};
                            aniFrames.push_back(BuildCurFile(single));
                        }

                        std::vector<BYTE> payload;
                        if (sz <= 64) {
                            payload = BuildDibPayload(sz, px);
                        } else {
                            if (!renderer.EncodePngPayload(sz, px, payload)) {
                                return false;
                            }
                        }
                        frameEntries.push_back(
                            {sz, hx, hy, std::move(payload)});
                    }
                    WCHAR framePath[MAX_PATH];
                    GetAnimatedFrameCurPath(i, f, framePath);
                    if (!WriteAllBytes(framePath, BuildCurFile(frameEntries))) {
                        return false;
                    }
                }

                WCHAR aniPath[MAX_PATH];
                GetAniPath(i, aniPath);
                if (!WriteAllBytes(
                        aniPath,
                        BuildAniFile(aniFrames, kBeachballJiffiesPerFrame))) {
                    return false;
                }
            }
        }

        std::vector<BYTE> marker = {'O', 'K'};
        WriteAllBytes(readyFlag, marker);
        return true;
    }

    void GetStaticCurPath(size_t index, WCHAR (&out)[MAX_PATH]) const {
        swprintf_s(out, L"%s\\%s.cur", cacheDir_, kCursors[index].slug);
    }

    void GetAniPath(size_t index, WCHAR (&out)[MAX_PATH]) const {
        swprintf_s(out, L"%s\\%s.ani", cacheDir_, kCursors[index].slug);
    }

    void GetAnimatedFrameCurPath(size_t index,
                                 int frame,
                                 WCHAR (&out)[MAX_PATH]) const {
        swprintf_s(out, L"%s\\%s_f%02d.cur", cacheDir_, kCursors[index].slug,
                   frame);
    }

   private:
    WCHAR cacheDir_[MAX_PATH]{};

    static void CleanupOldCaches(PCWSTR storageDir,
                                 PCWSTR keepName,
                                 PCWSTR sessionSuffix) {
        WCHAR pattern[MAX_PATH];
        if (swprintf_s(pattern, L"%s\\v*", storageDir) <= 0) {
            return;
        }
        const size_t suffixLen = wcslen(sessionSuffix);
        WIN32_FIND_DATAW fd;
        HANDLE hFind = FindFirstFileW(pattern, &fd);
        if (hFind == INVALID_HANDLE_VALUE) {
            return;
        }
        do {
            if (fd.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY) {
                const size_t nameLen = wcslen(fd.cFileName);
                const bool sameSession =
                    nameLen >= suffixLen &&
                    _wcsicmp(fd.cFileName + (nameLen - suffixLen),
                             sessionSuffix) == 0;
                if (sameSession && _wcsicmp(fd.cFileName, keepName) != 0) {
                    WCHAR oldDir[MAX_PATH];
                    if (swprintf_s(oldDir, L"%s\\%s", storageDir,
                                   fd.cFileName) > 0) {
                        DeleteDirectoryRecursive(oldDir);
                    }
                }
            }
        } while (FindNextFileW(hFind, &fd));
        FindClose(hFind);
    }
};

////////////////////////////////////////////////////////////////////////////////
// System Cursor Metrics & Restoration

double ReadPointerScale() {
    DWORD base = 0;
    DWORD bytes = sizeof(base);
    if (RegGetValueW(HKEY_CURRENT_USER, L"Control Panel\\Cursors",
                     L"CursorBaseSize", RRF_RT_REG_DWORD, nullptr, &base,
                     &bytes) != ERROR_SUCCESS ||
        base <= 32) {
        return 1.0;
    }
    return std::min(base / 32.0, 16.0);
}

int MeasureWindowsNominalCursorSize() {
    int size = 0;
    ICONINFO info{};
    if (HCURSOR arrow = LoadCursorW(nullptr, IDC_ARROW);
        arrow && GetIconInfo(arrow, &info)) {
        BITMAP bm{};
        HBITMAP bmp = info.hbmColor ? info.hbmColor : info.hbmMask;
        if (bmp && GetObjectW(bmp, sizeof(bm), &bm)) {
            size = bm.bmWidth;
        }
        if (info.hbmColor) {
            DeleteObject(info.hbmColor);
        }
        if (info.hbmMask) {
            DeleteObject(info.hbmMask);
        }
    }
    if (size <= 0) {
        size = GetSystemMetrics(SM_CXCURSOR);
    }
    return size > 0 ? size : 32;
}

void RestoreOriginalWindowsCursors() {
    SystemParametersInfoW(SPI_SETCURSORS, 0, nullptr, 0);
    Wh_SetIntValue(L"cursorsModified", 0);
}

struct MonitorMetrics {
    LONGLONG frameInterval100ns;
    int pxHeight;
    double dpiScale;
};

MonitorMetrics QueryCursorMonitorMetrics() {
    int hz = 60;
    int pxHeight = 1080;
    double dpiScale = 1.0;

    POINT pt{};
    if (GetCursorPos(&pt)) {
        HMONITOR mon = MonitorFromPoint(pt, MONITOR_DEFAULTTONEAREST);
        MONITORINFOEXW mi{};
        mi.cbSize = sizeof(mi);
        if (GetMonitorInfoW(mon, reinterpret_cast<LPMONITORINFO>(&mi))) {
            const int h = mi.rcMonitor.bottom - mi.rcMonitor.top;
            if (h > 0) {
                pxHeight = h;
            }
            DEVMODEW dm{};
            dm.dmSize = sizeof(dm);
            if (EnumDisplaySettingsW(mi.szDevice, ENUM_CURRENT_SETTINGS, &dm) &&
                dm.dmDisplayFrequency > 1) {
                hz = static_cast<int>(dm.dmDisplayFrequency);
            }
        }
        UINT dpiX = 96;
        UINT dpiY = 96;
        if (SUCCEEDED(GetDpiForMonitor(mon, MDT_EFFECTIVE_DPI, &dpiX, &dpiY)) &&
            dpiX > 0) {
            dpiScale = dpiX / 96.0;
        }
    }

    hz = std::clamp(hz, 30, 360);
    return {10'000'000LL / hz, pxHeight, dpiScale};
}

////////////////////////////////////////////////////////////////////////////////
// Shake Detector

struct MotionSample {
    ULONGLONG timeMs;
    LONG x;
    LONG y;
    double segmentLen;
};

class ShakeDetector {
   public:
    void Clear() {
        samples_.clear();
        totalDist_ = 0.0;
        ResetReversal();
    }

    void ResetReversal() {
        hasStrokeAnchor_ = false;
        hasRefDir_ = false;
        lastReversalMs_ = 0;
    }

    bool AddSample(ULONGLONG now, POINT pt, int windowMs) {
        if (!samples_.empty() && now - samples_.back().timeMs > 300) {
            Clear();
        }

        double seg = 0.0;
        if (!samples_.empty()) {
            const double dx = static_cast<double>(pt.x - samples_.back().x);
            const double dy = static_cast<double>(pt.y - samples_.back().y);
            seg = std::hypot(dx, dy);
        }
        samples_.push_back({now, pt.x, pt.y, seg});
        totalDist_ += seg;

        bool strokeCompleted = false;
        if (!hasStrokeAnchor_) {
            strokeAnchor_ = pt;
            hasStrokeAnchor_ = true;
        } else {
            const double sdx = static_cast<double>(pt.x - strokeAnchor_.x);
            const double sdy = static_cast<double>(pt.y - strokeAnchor_.y);
            const double slen = std::hypot(sdx, sdy);
            if (slen >= 12.0) {
                strokeCompleted = true;
                const double ux = sdx / slen;
                const double uy = sdy / slen;
                if (!hasRefDir_) {
                    refDirX_ = ux;
                    refDirY_ = uy;
                    hasRefDir_ = true;
                } else if (ux * refDirX_ + uy * refDirY_ < 0.05) {
                    lastReversalMs_ = now;
                    refDirX_ = ux;
                    refDirY_ = uy;
                }
                strokeAnchor_ = pt;
            }
        }

        const ULONGLONG cutoff =
            now > static_cast<ULONGLONG>(windowMs)
                ? now - static_cast<ULONGLONG>(windowMs)
                : 0;
        while (samples_.size() > 1 && samples_.front().timeMs < cutoff) {
            samples_.pop_front();
            totalDist_ -= samples_.front().segmentLen;
            samples_.front().segmentLen = 0.0;
        }
        if (totalDist_ < 0.0) {
            totalDist_ = 0.0;
        }
        return strokeCompleted;
    }

    bool IsShaking(int minDistancePx, int minRatioPercent) const {
        if (samples_.size() < 4 || totalDist_ < minDistancePx) {
            return false;
        }
        LONG minX = samples_.front().x;
        LONG maxX = minX;
        LONG minY = samples_.front().y;
        LONG maxY = minY;
        for (const auto& s : samples_) {
            minX = std::min(minX, s.x);
            maxX = std::max(maxX, s.x);
            minY = std::min(minY, s.y);
            maxY = std::max(maxY, s.y);
        }
        const double diag = std::hypot(static_cast<double>(maxX - minX),
                                       static_cast<double>(maxY - minY));
        if (diag < 1.0) {
            return false;
        }
        return (totalDist_ / diag) * 100.0 >= minRatioPercent;
    }

    bool IsActivelyShaking(ULONGLONG now,
                           bool strokeCompleted,
                           int minDistancePx,
                           int minRatioPercent) const {
        constexpr ULONGLONG kMaxReversalGapMs = 250;
        return strokeCompleted && lastReversalMs_ != 0 &&
               now >= lastReversalMs_ &&
               now - lastReversalMs_ <= kMaxReversalGapMs &&
               IsShaking(minDistancePx, minRatioPercent);
    }

    bool Empty() const { return samples_.empty(); }
    POINT LastPoint() const {
        return {samples_.back().x, samples_.back().y};
    }

   private:
    std::deque<MotionSample> samples_;
    double totalDist_ = 0.0;
    POINT strokeAnchor_{};
    bool hasStrokeAnchor_ = false;
    double refDirX_ = 0.0;
    double refDirY_ = 0.0;
    bool hasRefDir_ = false;
    ULONGLONG lastReversalMs_ = 0;
};

////////////////////////////////////////////////////////////////////////////////
// Runtime Controller State (Worker Thread Only)

enum class AnimPhase {
    Idle = 0,
    Growing,
    Enlarged,
    Shrinking,
};

struct CursorSlotState {
    HCURSOR systemHandle = nullptr;
    int appliedSize = 0;
    int appliedFrame = -1;
    bool appliedAniFile = false;
    bool failed = false;
};

constexpr UINT WM_APP_SETTINGS_CHANGED = WM_APP + 1;

class MacOsCursorController {
   public:
    bool Init() {
        if (!renderer_.Init()) {
            return false;
        }

        // Recover true baseline cursor size cleanly if previous run died modified
        if (Wh_GetIntValue(L"cursorsModified", 0) != 0) {
            RestoreOriginalWindowsCursors();
        }
        systemBaselineSize_ = MeasureWindowsNominalCursorSize();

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

        for (size_t i = 0; i < kCursorCount; i++) {
            slots_[i].systemHandle =
                LoadCursorW(nullptr, MAKEINTRESOURCEW(kCursors[i].ocrId));
        }

        if (!ApplyBaseMacOsScheme()) {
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
        RestoreOriginalWindowsCursors();
        renderer_.Shutdown();
    }

    HANDLE TimerHandle() const { return timer_; }

    void OnSettingsChanged(const ModSettings& newSettings) {
        const bool needAssetRebuild =
            newSettings.baseScalePercent != settings_.baseScalePercent ||
            newSettings.theme != settings_.theme ||
            newSettings.dropShadow != settings_.dropShadow ||
            newSettings.animatedBeachball != settings_.animatedBeachball;

        ReturnToBaseIdle();
        settings_ = newSettings;
        detector_.Clear();

        if (needAssetRebuild) {
            ApplyBaseMacOsScheme();
        }
    }

    void OnEnvironmentChanged() {
        if (phase_ != AnimPhase::Idle) {
            ReturnToBaseIdle();
        }
        RestoreOriginalWindowsCursors();
        systemBaselineSize_ = MeasureWindowsNominalCursorSize();
        ApplyBaseMacOsScheme();
    }

    void OnRawInput() {
        if (pendingBaseRestore_) {
            ReturnToBaseIdle();
        }
        if (!settings_.shakeEnabled) {
            return;
        }

        POINT pt{};
        if (!GetCursorPos(&pt)) {
            return;
        }
        if (!detector_.Empty()) {
            const POINT prev = detector_.LastPoint();
            if (prev.x == pt.x && prev.y == pt.y) {
                return;
            }
        }

        const ULONGLONG now = GetTickCount64();
        lastMoveMs_ = now;
        const bool strokeCompleted =
            detector_.AddSample(now, pt, settings_.shakeWindowMs);

        const bool triggered =
            phase_ == AnimPhase::Idle
                ? detector_.IsShaking(settings_.shakeDistancePx,
                                      settings_.shakeRatioPercent)
                : detector_.IsActivelyShaking(now, strokeCompleted,
                                              settings_.shakeDistancePx,
                                              settings_.shakeRatioPercent);
        if (triggered) {
            OnShakeDetected(now);
        }

        if (phase_ == AnimPhase::Enlarged) {
            UpdateVisibleCursor(static_cast<int>(std::lround(currentSize_)));
            if (!animating_ && settings_.animatedBeachball &&
                IsVisibleCursorAnimated()) {
                animating_ = true;
                ScheduleNextFrame();
            }
        }
    }

    void OnTimer() {
        if (phase_ == AnimPhase::Idle) {
            if (pendingBaseRestore_) {
                ReturnToBaseIdle();
            }
            return;
        }
        const ULONGLONG now = GetTickCount64();
        tickStartMs_ = now;

        switch (phase_) {
            case AnimPhase::Growing:
            case AnimPhase::Shrinking:
                StepTween(now);
                break;

            case AnimPhase::Enlarged:
                if (now - lastShakeMs_ >=
                    static_cast<ULONGLONG>(settings_.holdDurationMs)) {
                    StartShrink(now);
                } else if (animating_) {
                    // Keep beachball spinning smoothly while enlarged
                    const int cur = static_cast<int>(std::lround(currentSize_));
                    UpdateVisibleCursor(cur);
                    UpdateOtherCursors(cur, now);
                    if (settings_.animatedBeachball &&
                        IsVisibleCursorAnimated()) {
                        ScheduleNextFrame();
                    } else {
                        animating_ = false;
                        ScheduleHoldCheck(now);
                    }
                } else {
                    ScheduleHoldCheck(now);
                }
                break;

            case AnimPhase::Idle:
                break;
        }
    }

    void SetSettings(const ModSettings& s) { settings_ = s; }

   private:
    ModSettings settings_;
    VectorCursorRenderer renderer_;
    CursorAssetCache cache_;
    ShakeDetector detector_;
    CursorSlotState slots_[kCursorCount]{};

    HANDLE timer_ = nullptr;
    int systemBaselineSize_ = 32;
    int normalSize_ = 32;

    AnimPhase phase_ = AnimPhase::Idle;
    bool animating_ = false;
    bool pendingBaseRestore_ = false;
    ULONGLONG lastMoveMs_ = 0;
    ULONGLONG lastShakeMs_ = 0;
    ULONGLONG shakeAccumMs_ = 0;
    ULONGLONG tickStartMs_ = 0;
    LONGLONG frameInterval100ns_ = 166'667;

    int enlargedSize_ = 128;
    int sizeCeiling_ = 384;
    double currentSize_ = 32.0;

    double tweenFrom_ = 32.0;
    double tweenTo_ = 32.0;
    ULONGLONG tweenStartMs_ = 0;
    ULONGLONG tweenDurationMs_ = 0;
    size_t nextOtherIdx_ = 0;

    int ComputeNormalSize() const {
        return std::clamp(
            static_cast<int>(std::lround(
                systemBaselineSize_ * settings_.baseScalePercent / 100.0)),
            16, 256);
    }

    bool ApplyBaseMacOsScheme() {
        normalSize_ = ComputeNormalSize();
        if (!cache_.PrepareCache(renderer_, settings_, normalSize_)) {
            Wh_Log(L"Failed preparing macOS cursor cache");
            return false;
        }

        Wh_SetIntValue(L"cursorsModified", 1);

        for (size_t i = 0; i < kCursorCount; i++) {
            ApplyBaseCursorSlot(i);
        }
        ForceCursorRedraw();
        return true;
    }

    bool ApplyBaseCursorSlot(size_t index) {
        const CursorDescriptor& desc = kCursors[index];
        WCHAR path[MAX_PATH];
        if (desc.isAnimated && settings_.animatedBeachball) {
            cache_.GetAniPath(index, path);
        } else if (desc.isAnimated) {
            cache_.GetAnimatedFrameCurPath(index, 0, path);
        } else {
            cache_.GetStaticCurPath(index, path);
        }

        HCURSOR hc = static_cast<HCURSOR>(LoadImageW(
            nullptr, path, IMAGE_CURSOR, normalSize_, normalSize_,
            LR_LOADFROMFILE));
        if (!hc) {
            slots_[index].failed = true;
            return false;
        }

        if (SetSystemCursor(hc, desc.ocrId)) {
            slots_[index].appliedSize = normalSize_;
            slots_[index].appliedFrame = desc.isAnimated ? 0 : -1;
            slots_[index].appliedAniFile =
                desc.isAnimated && settings_.animatedBeachball;
            slots_[index].failed = false;
            return true;
        }

        DestroyCursor(hc);
        slots_[index].failed = true;
        return false;
    }

    int CurrentBeachballFrame(ULONGLONG now) const {
        if (!settings_.animatedBeachball) {
            return 0;
        }
        const ULONGLONG pos = now % kBeachballLoopMs;
        return static_cast<int>((pos * kBeachballFrameCount) / kBeachballLoopMs) %
               kBeachballFrameCount;
    }

    bool ApplySizedCursorSlot(size_t index, int size, ULONGLONG now) {
        const CursorDescriptor& desc = kCursors[index];
        CursorSlotState& slot = slots_[index];

        const int frame = desc.isAnimated ? CurrentBeachballFrame(now) : -1;
        if (!slot.appliedAniFile && slot.appliedSize == size &&
            slot.appliedFrame == frame) {
            return false;
        }

        WCHAR path[MAX_PATH];
        if (desc.isAnimated) {
            cache_.GetAnimatedFrameCurPath(index, frame, path);
        } else {
            cache_.GetStaticCurPath(index, path);
        }

        HCURSOR hc = static_cast<HCURSOR>(
            LoadImageW(nullptr, path, IMAGE_CURSOR, size, size, LR_LOADFROMFILE));
        if (!hc) {
            slot.failed = true;
            return false;
        }

        if (SetSystemCursor(hc, desc.ocrId)) {
            slot.appliedSize = size;
            slot.appliedFrame = frame;
            slot.appliedAniFile = false;
            slot.failed = false;
            return true;
        }

        DestroyCursor(hc);
        slot.failed = true;
        return false;
    }

    void ForceCursorRedraw() const {
        if (GetTickCount64() - lastMoveMs_ < 25) {
            return;
        }
        POINT pt{};
        if (GetCursorPos(&pt)) {
            SetCursorPos(pt.x, pt.y);
        }
    }

    bool IsVisibleCursorAnimated() const {
        CURSORINFO info = {};
        info.cbSize = sizeof(info);
        if (!GetCursorInfo(&info) || !info.hCursor) {
            return false;
        }
        for (size_t i = 0; i < kCursorCount; i++) {
            if (slots_[i].systemHandle == info.hCursor) {
                return kCursors[i].isAnimated;
            }
        }
        return false;
    }

    void UpdateVisibleCursor(int size) {
        CURSORINFO info = {};
        info.cbSize = sizeof(info);
        if (!GetCursorInfo(&info) || !info.hCursor) {
            return;
        }
        const ULONGLONG now = GetTickCount64();
        for (size_t i = 0; i < kCursorCount; i++) {
            if (slots_[i].systemHandle == info.hCursor) {
                if (ApplySizedCursorSlot(i, size, now)) {
                    ForceCursorRedraw();
                }
                return;
            }
        }
    }

    void UpdateOtherCursors(int size,
                            ULONGLONG tickStart,
                            int maxUpdates = 4) {
        CURSORINFO info = {};
        info.cbSize = sizeof(info);
        const HCURSOR visible = GetCursorInfo(&info) ? info.hCursor : nullptr;
        const ULONGLONG now = GetTickCount64();

        int updated = 0;
        for (size_t n = 0; n < kCursorCount && updated < maxUpdates &&
                           (maxUpdates > 4 || GetTickCount64() - tickStart < 8);
             n++) {
            const size_t i = nextOtherIdx_;
            nextOtherIdx_ = (nextOtherIdx_ + 1) % kCursorCount;
            if (slots_[i].systemHandle == visible || slots_[i].failed) {
                continue;
            }
            if (!slots_[i].appliedAniFile && slots_[i].appliedSize == size &&
                !kCursors[i].isAnimated) {
                continue;
            }
            ApplySizedCursorSlot(i, size, now);
            updated++;
        }
    }

    bool CanEnlargeNow() const {
        CURSORINFO info = {};
        info.cbSize = sizeof(info);
#ifndef CURSOR_SUPPRESSED
#define CURSOR_SUPPRESSED 0x00000002
#endif
        if (!GetCursorInfo(&info) || !(info.flags & CURSOR_SHOWING) ||
            (info.flags & CURSOR_SUPPRESSED)) {
            return false;
        }
        if (settings_.disableInFullscreen) {
            QUERY_USER_NOTIFICATION_STATE state{};
            if (SUCCEEDED(SHQueryUserNotificationState(&state)) &&
                (state == QUNS_BUSY || state == QUNS_RUNNING_D3D_FULL_SCREEN ||
                 state == QUNS_PRESENTATION_MODE)) {
                return false;
            }
        }
        return true;
    }

    double ComputeTargetSize() const {
        const double extra = settings_.keepGrowingPercent / 100.0 *
                             std::log2(1.0 + shakeAccumMs_ / 1000.0);
        return std::min(enlargedSize_ * (1.0 + extra),
                        static_cast<double>(sizeCeiling_));
    }

    void StartTween(double to, int fullDurationMs, ULONGLONG now) {
        const double span = std::max(1, enlargedSize_ - normalSize_);
        const double fraction =
            std::min(1.0, std::abs(to - currentSize_) / span);
        tweenFrom_ = currentSize_;
        tweenTo_ = to;
        tweenStartMs_ = now;
        tweenDurationMs_ =
            static_cast<ULONGLONG>(std::lround(fullDurationMs * fraction));
    }

    void OnShakeDetected(ULONGLONG now) {
        constexpr ULONGLONG kShakeGapMs = 200;
        switch (phase_) {
            case AnimPhase::Idle: {
                if (!CanEnlargeNow()) {
                    detector_.Clear();
                    return;
                }
                const MonitorMetrics mon = QueryCursorMonitorMetrics();
                frameInterval100ns_ = mon.frameInterval100ns;
                const double pointerScale = ReadPointerScale();
                const int rawLimitPx =
                    settings_.sizeLimitPx > 0
                        ? static_cast<int>(
                              std::lround(settings_.sizeLimitPx * mon.dpiScale))
                        : mon.pxHeight;
                sizeCeiling_ = std::clamp(
                    static_cast<int>(std::lround(rawLimitPx / pointerScale)),
                    normalSize_, 384);
                enlargedSize_ = std::min(
                    normalSize_ * settings_.shakeScalePercent / 100,
                    sizeCeiling_);
                if (enlargedSize_ <= normalSize_) {
                    detector_.Clear();
                    return;
                }

                shakeAccumMs_ = 0;
                lastShakeMs_ = now;
                currentSize_ = normalSize_;
                phase_ = AnimPhase::Growing;
                animating_ = true;
                StartTween(ComputeTargetSize(), settings_.growDurationMs, now);
                tickStartMs_ = now;
                StepTween(now);
                break;
            }

            case AnimPhase::Shrinking:
                lastShakeMs_ = now;
                phase_ = AnimPhase::Growing;
                animating_ = true;
                StartTween(ComputeTargetSize(), settings_.growDurationMs, now);
                tickStartMs_ = now;
                StepTween(now);
                break;

            case AnimPhase::Growing:
            case AnimPhase::Enlarged:
                if (now - lastShakeMs_ <= kShakeGapMs) {
                    shakeAccumMs_ += now - lastShakeMs_;
                }
                lastShakeMs_ = now;
                if (phase_ == AnimPhase::Growing) {
                    tweenTo_ = ComputeTargetSize();
                } else {
                    const double nextTarget = ComputeTargetSize();
                    if (nextTarget > currentSize_ + 1.0) {
                        phase_ = AnimPhase::Growing;
                        animating_ = true;
                        StartTween(nextTarget, settings_.growDurationMs, now);
                        tickStartMs_ = now;
                        StepTween(now);
                    }
                }
                break;
        }
    }

    void StartShrink(ULONGLONG now) {
        detector_.ResetReversal();
        phase_ = AnimPhase::Shrinking;
        animating_ = true;
        StartTween(static_cast<double>(normalSize_), settings_.shrinkDurationMs,
                   now);
        tickStartMs_ = now;
        StepTween(now);
    }

    void StepTween(ULONGLONG now) {
        double t = 1.0;
        if (tweenDurationMs_ > 0) {
            const ULONGLONG elapsed = now - tweenStartMs_;
            t = std::clamp(
                static_cast<double>(elapsed) / tweenDurationMs_, 0.0, 1.0);
        }
        const double u = 1.0 - t;
        const double eased = 1.0 - u * u * u;
        currentSize_ = tweenFrom_ + (tweenTo_ - tweenFrom_) * eased;

        const int pxSize = std::clamp(
            static_cast<int>(std::lround(currentSize_)), normalSize_, 384);
        UpdateVisibleCursor(pxSize);
        UpdateOtherCursors(pxSize, tickStartMs_);

        if (t < 1.0) {
            if (phase_ == AnimPhase::Growing &&
                settings_.holdDurationMs > 0 &&
                now - lastShakeMs_ >=
                    static_cast<ULONGLONG>(settings_.holdDurationMs)) {
                StartShrink(now);
                return;
            }
            ScheduleNextFrame();
            return;
        }

        if (phase_ == AnimPhase::Growing) {
            const double nextTarget = ComputeTargetSize();
            if (nextTarget > currentSize_ + 1.0 &&
                now - lastShakeMs_ < 200) {
                StartTween(nextTarget, settings_.growDurationMs, now);
                ScheduleNextFrame();
                return;
            }
            if (settings_.holdDurationMs <= 0) {
                StartShrink(now);
                return;
            }
            // Ensure all remaining cursor slots reach peak size before entering Enlarged
            UpdateOtherCursors(pxSize, tickStartMs_,
                               static_cast<int>(kCursorCount));
            phase_ = AnimPhase::Enlarged;
            if (settings_.animatedBeachball && IsVisibleCursorAnimated()) {
                animating_ = true;
                ScheduleNextFrame();
            } else {
                animating_ = false;
                ScheduleHoldCheck(now);
            }
            return;
        }

        if (phase_ == AnimPhase::Shrinking) {
            ReturnToBaseIdle();
        }
    }

    void ReturnToBaseIdle() {
        if (timer_) {
            CancelWaitableTimer(timer_);
        }
        bool allRestored = true;
        for (size_t i = 0; i < kCursorCount; i++) {
            const bool needRestore =
                slots_[i].appliedSize != normalSize_ ||
                (kCursors[i].isAnimated && settings_.animatedBeachball &&
                 !slots_[i].appliedAniFile);
            if (needRestore && !ApplyBaseCursorSlot(i)) {
                allRestored = false;
            }
        }
        pendingBaseRestore_ = !allRestored;
        ForceCursorRedraw();
        phase_ = AnimPhase::Idle;
        animating_ = false;
        shakeAccumMs_ = 0;
        currentSize_ = normalSize_;
        detector_.Clear();
        if (pendingBaseRestore_) {
            ScheduleTimer(500 * 10'000LL);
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

    void ScheduleNextFrame() {
        const LONGLONG elapsed100ns =
            static_cast<LONGLONG>(GetTickCount64() - tickStartMs_) * 10'000;
        ScheduleTimer(frameInterval100ns_ - elapsed100ns);
    }

    void ScheduleHoldCheck(ULONGLONG now) {
        const ULONGLONG elapsed = now - lastShakeMs_;
        const ULONGLONG hold =
            static_cast<ULONGLONG>(settings_.holdDurationMs);
        const ULONGLONG rem = elapsed < hold ? hold - elapsed : 0;
        ScheduleTimer(static_cast<LONGLONG>(rem) * 10'000);
    }
};

////////////////////////////////////////////////////////////////////////////////
// Worker Thread & Window Host

constexpr WCHAR kWindowClassName[] = L"WindhawkMacOsCursorHost_" WH_MOD_ID;

// Display and settings changes come in bursts, and as broadcasts whose sender
// (often Explorer) waits for every window to answer. Rebuilding the cursors
// can take a while, so it happens once, shortly after the last message.
constexpr UINT_PTR kEnvironmentTimerId = 1;
constexpr UINT kEnvironmentDelayMs = 250;

HANDLE g_workerThread = nullptr;
HANDLE g_workerReadyEvent = nullptr;
HWND g_workerHwnd = nullptr;
bool g_workerInitOk = false;
LPTOP_LEVEL_EXCEPTION_FILTER g_prevExceptionFilter = nullptr;
MacOsCursorController* g_controller = nullptr;
SRWLOCK g_pendingSettingsLock = SRWLOCK_INIT;
std::unique_ptr<ModSettings> g_pendingSettings;

LONG WINAPI CrashSafeExceptionFilter(EXCEPTION_POINTERS* info) {
    if (Wh_GetIntValue(L"cursorsModified", 0) != 0) {
        RestoreOriginalWindowsCursors();
    }
    return g_prevExceptionFilter ? g_prevExceptionFilter(info)
                                 : EXCEPTION_CONTINUE_SEARCH;
}

LRESULT CALLBACK WorkerWindowProc(HWND hwnd,
                                  UINT msg,
                                  WPARAM wParam,
                                  LPARAM lParam) {
    static bool s_inEnvChange = false;
    switch (msg) {
        case WM_INPUT:
            if (g_controller) {
                g_controller->OnRawInput();
            }
            break;

        case WM_DISPLAYCHANGE:
        case WM_DPICHANGED:
            if (g_controller && !s_inEnvChange) {
                SetTimer(hwnd, kEnvironmentTimerId, kEnvironmentDelayMs,
                         nullptr);
            }
            break;

        case WM_SETTINGCHANGE:
            if (g_controller && !s_inEnvChange &&
                (wParam == SPI_SETCURSORS ||
                 (lParam &&
                  (wcscmp(reinterpret_cast<PCWSTR>(lParam), L"WindowMetrics") ==
                       0 ||
                   wcscmp(reinterpret_cast<PCWSTR>(lParam),
                          L"Control Panel\\Cursors") == 0)))) {
                SetTimer(hwnd, kEnvironmentTimerId, kEnvironmentDelayMs,
                         nullptr);
            }
            break;

        case WM_TIMER:
            if (wParam == kEnvironmentTimerId) {
                KillTimer(hwnd, kEnvironmentTimerId);
                if (g_controller) {
                    s_inEnvChange = true;
                    g_controller->OnEnvironmentChanged();
                    s_inEnvChange = false;
                }
                return 0;
            }
            break;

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

        case WM_DESTROY: {
            RAWINPUTDEVICE rid{
                .usUsagePage = 0x01,
                .usUsage = 0x02,
                .dwFlags = RIDEV_REMOVE,
                .hwndTarget = nullptr,
            };
            RegisterRawInputDevices(&rid, 1, sizeof(rid));
            PostQuitMessage(0);
            return 0;
        }
    }
    return DefWindowProcW(hwnd, msg, wParam, lParam);
}

DWORD WINAPI WorkerThreadProc(LPVOID param) {
    std::unique_ptr<ModSettings> initialSettings(
        reinterpret_cast<ModSettings*>(param));

    SetThreadDpiAwarenessContext(DPI_AWARENESS_CONTEXT_PER_MONITOR_AWARE_V2);
    const HRESULT comHr = CoInitializeEx(nullptr, COINIT_APARTMENTTHREADED);

    HINSTANCE inst = GetModuleHandleW(nullptr);
    WNDCLASSEXW wc = {};
    wc.cbSize = sizeof(wc);
    wc.lpfnWndProc = WorkerWindowProc;
    wc.hInstance = inst;
    wc.lpszClassName = kWindowClassName;
    if (!RegisterClassExW(&wc)) {
        Wh_Log(L"RegisterClassExW failed: %lu", GetLastError());
        if (SUCCEEDED(comHr)) {
            CoUninitialize();
        }
        SetEvent(g_workerReadyEvent);
        return 1;
    }

    // Hidden top-level tool window receives WM_INPUT, WM_DISPLAYCHANGE, and WM_SETTINGCHANGE
    HWND hwnd = CreateWindowExW(WS_EX_TOOLWINDOW | WS_EX_NOACTIVATE,
                                kWindowClassName, L"", WS_POPUP, 0, 0, 0, 0,
                                nullptr, nullptr, inst, nullptr);
    if (!hwnd) {
        Wh_Log(L"CreateWindowExW failed: %lu", GetLastError());
        UnregisterClassW(kWindowClassName, inst);
        if (SUCCEEDED(comHr)) {
            CoUninitialize();
        }
        SetEvent(g_workerReadyEvent);
        return 1;
    }

    MacOsCursorController controller;
    controller.SetSettings(*initialSettings);
    initialSettings.reset();

    if (!controller.Init()) {
        controller.Shutdown();
        DestroyWindow(hwnd);
        UnregisterClassW(kWindowClassName, inst);
        if (SUCCEEDED(comHr)) {
            CoUninitialize();
        }
        SetEvent(g_workerReadyEvent);
        return 1;
    }

    RAWINPUTDEVICE rid{
        .usUsagePage = 0x01,  // HID_USAGE_PAGE_GENERIC
        .usUsage = 0x02,      // HID_USAGE_GENERIC_MOUSE
        .dwFlags = RIDEV_INPUTSINK,
        .hwndTarget = hwnd,
    };
    if (!RegisterRawInputDevices(&rid, 1, sizeof(rid))) {
        Wh_Log(L"RegisterRawInputDevices failed: %lu", GetLastError());
    }

    g_controller = &controller;
    g_workerHwnd = hwnd;
    g_workerInitOk = true;
    SetEvent(g_workerReadyEvent);

    const HANDLE timer = controller.TimerHandle();
    bool running = true;
    while (running) {
        const DWORD waitRes = MsgWaitForMultipleObjects(
            1, &timer, FALSE, INFINITE, QS_ALLINPUT);
        if (waitRes == WAIT_OBJECT_0) {
            controller.OnTimer();
        } else if (waitRes == WAIT_OBJECT_0 + 1) {
            MSG msg{};
            while (PeekMessageW(&msg, nullptr, 0, 0, PM_REMOVE)) {
                if (msg.message == WM_QUIT) {
                    running = false;
                    break;
                }
                TranslateMessage(&msg);
                DispatchMessageW(&msg);
            }
        } else {
            break;
        }
    }

    g_workerHwnd = nullptr;
    g_controller = nullptr;
    controller.Shutdown();
    UnregisterClassW(kWindowClassName, inst);
    if (SUCCEEDED(comHr)) {
        CoUninitialize();
    }
    return 0;
}

}  // namespace

////////////////////////////////////////////////////////////////////////////////
// Windhawk Tool Mod Callbacks

BOOL WhTool_ModInit() {
    g_prevExceptionFilter =
        SetUnhandledExceptionFilter(CrashSafeExceptionFilter);

    g_workerReadyEvent = CreateEventW(nullptr, TRUE, FALSE, nullptr);
    if (!g_workerReadyEvent) {
        return FALSE;
    }

    auto* initialSettings = new ModSettings(LoadModSettings());
    g_workerInitOk = false;
    g_workerThread =
        CreateThread(nullptr, 0, WorkerThreadProc, initialSettings, 0, nullptr);
    if (!g_workerThread) {
        delete initialSettings;
        CloseHandle(g_workerReadyEvent);
        g_workerReadyEvent = nullptr;
        return FALSE;
    }

    WaitForSingleObject(g_workerReadyEvent, INFINITE);
    CloseHandle(g_workerReadyEvent);
    g_workerReadyEvent = nullptr;

    if (!g_workerInitOk) {
        WaitForSingleObject(g_workerThread, INFINITE);
        CloseHandle(g_workerThread);
        g_workerThread = nullptr;
        return FALSE;
    }

    Wh_Log(L"macOS Cursor initialized");
    return TRUE;
}

void WhTool_ModSettingsChanged() {
    if (!g_workerHwnd) {
        return;
    }
    auto next = std::make_unique<ModSettings>(LoadModSettings());
    AcquireSRWLockExclusive(&g_pendingSettingsLock);
    g_pendingSettings = std::move(next);
    ReleaseSRWLockExclusive(&g_pendingSettingsLock);
    PostMessageW(g_workerHwnd, WM_APP_SETTINGS_CHANGED, 0, 0);
}

void WhTool_ModUninit() {
    g_unloading.store(true, std::memory_order_release);
    if (g_workerHwnd) {
        PostMessageW(g_workerHwnd, WM_CLOSE, 0, 0);
    }
    if (g_workerThread) {
        WaitForSingleObject(g_workerThread, 10000);
        CloseHandle(g_workerThread);
        g_workerThread = nullptr;
    }
    AcquireSRWLockExclusive(&g_pendingSettingsLock);
    g_pendingSettings.reset();
    ReleaseSRWLockExclusive(&g_pendingSettingsLock);
    SetUnhandledExceptionFilter(g_prevExceptionFilter);
    if (Wh_GetIntValue(L"cursorsModified", 0) != 0) {
        RestoreOriginalWindowsCursors();
    }
    Wh_Log(L"macOS Cursor uninitialized");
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
