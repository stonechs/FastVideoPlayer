#define COBJMACROS
#define WIN32_LEAN_AND_MEAN
#define UNICODE
#define _UNICODE
#include <windows.h>
#include <windowsx.h>
#include <shlwapi.h>
#include <commdlg.h>
#include <mfapi.h>
#include <mfmediaengine.h>
#include <d2d1.h>
#include <d3d11.h>
#include <dxgi.h>
#include <dxgi1_2.h>
#include <dwmapi.h>
#include <stdio.h>
#include <stdlib.h>
#include <wchar.h>

#pragma comment(lib, "mfplat.lib")
#pragma comment(lib, "mf.lib")
#pragma comment(lib, "mfuuid.lib")
#pragma comment(lib, "shlwapi.lib")
#pragma comment(lib, "comdlg32.lib")
#pragma comment(lib, "d3d11.lib")
#pragma comment(lib, "dxgi.lib")
#pragma comment(lib, "dcomp.lib")
#pragma comment(lib, "d2d1.lib")
#pragma comment(lib, "dwrite.lib")
#pragma comment(lib, "ole32.lib")
#pragma comment(lib, "user32.lib")
#pragma comment(lib, "gdi32.lib")
#pragma comment(lib, "dwmapi.lib")

typedef struct DCompUnknown { const void **lpVtbl; } DCompUnknown;
static const GUID IID_IDCompositionDeviceLocal = { 0xc37ea93a, 0xe7aa, 0x450d, { 0xb1, 0x6f, 0x97, 0x46, 0xcb, 0x04, 0x07, 0xf3 } };
static const GUID IID_IDXGIDeviceLocal = { 0x54ec77fa, 0x1377, 0x44e6, { 0x8c, 0x32, 0x88, 0xfd, 0x5f, 0x44, 0xc8, 0x4c } };
static const GUID IID_IDXGISurfaceLocal = { 0xcafcb56c, 0x6ac3, 0x4889, { 0xbf, 0x47, 0x9e, 0x23, 0xbb, 0xd2, 0x60, 0xec } };
static const GUID IID_IDXGISurface1Local = { 0x4ae63092, 0x6327, 0x4c1b, { 0x80, 0xae, 0xbf, 0xe1, 0x2e, 0xa3, 0x2b, 0x86 } };
static const GUID IID_IDWriteFactoryLocal = { 0xb859ee5a, 0xd838, 0x4b5b, { 0xa2, 0xe8, 0x1a, 0xdc, 0x7d, 0x93, 0xdb, 0x48 } };
extern HRESULT WINAPI DCompositionCreateDevice(IDXGIDevice *dxgiDevice, REFIID iid, void **device);
extern HRESULT WINAPI DWriteCreateFactory(UINT32 factoryType, REFIID iid, IUnknown **factory);

static HRESULT DWriteCreateTextFormat(IUnknown *factory, const WCHAR *family, void **format) {
    typedef HRESULT (STDMETHODCALLTYPE *Fn)(IUnknown *, const WCHAR *, IUnknown *, UINT32, UINT32, UINT32, FLOAT, const WCHAR *, void **);
    return ((Fn)((DCompUnknown *)factory)->lpVtbl[15])(factory, family, NULL, 400, 0, 5, 19.0f, L"", format);
}
static HRESULT DWriteSetWordWrapping(void *format, UINT32 wrapping) {
    typedef HRESULT (STDMETHODCALLTYPE *Fn)(void *, UINT32);
    return ((Fn)((DCompUnknown *)format)->lpVtbl[5])(format, wrapping);
}
static HRESULT D2DCreateSurfaceTarget(DCompUnknown *factory, IDXGISurface *surface,
        const D2D1_RENDER_TARGET_PROPERTIES *props, ID2D1RenderTarget **target) {
    typedef HRESULT (STDMETHODCALLTYPE *Fn)(ID2D1Factory *, IDXGISurface *, const D2D1_RENDER_TARGET_PROPERTIES *, ID2D1RenderTarget **);
    return ((Fn)factory->lpVtbl[15])((ID2D1Factory *)factory, surface, props, target);
}
static HRESULT D2DCreateBrush(DCompUnknown *target, const D2D1_COLOR_F *color,
        ID2D1SolidColorBrush **brush) {
    typedef HRESULT (STDMETHODCALLTYPE *Fn)(ID2D1RenderTarget *, const D2D1_COLOR_F *, const void *, ID2D1SolidColorBrush **);
    return ((Fn)target->lpVtbl[8])((ID2D1RenderTarget *)target, color, NULL, brush);
}
static void D2DSetTransform(DCompUnknown *target, const D2D1_MATRIX_3X2_F *transform) {
    typedef void (STDMETHODCALLTYPE *Fn)(ID2D1RenderTarget *, const D2D1_MATRIX_3X2_F *);
    ((Fn)target->lpVtbl[30])((ID2D1RenderTarget *)target, transform);
}
static void D2DBeginDraw(DCompUnknown *target) {
    typedef void (STDMETHODCALLTYPE *Fn)(ID2D1RenderTarget *);
    ((Fn)target->lpVtbl[48])((ID2D1RenderTarget *)target);
}
static void D2DClear(DCompUnknown *target, const D2D1_COLOR_F *color) {
    typedef void (STDMETHODCALLTYPE *Fn)(ID2D1RenderTarget *, const D2D1_COLOR_F *);
    ((Fn)target->lpVtbl[47])((ID2D1RenderTarget *)target, color);
}
static void D2DDrawText(DCompUnknown *target, const WCHAR *text, UINT32 length,
        void *format, const D2D1_RECT_F *rect, ID2D1Brush *brush) {
    typedef void (STDMETHODCALLTYPE *Fn)(ID2D1RenderTarget *, const WCHAR *, UINT32, void *, const D2D1_RECT_F *, ID2D1Brush *, UINT32, UINT32);
    ((Fn)target->lpVtbl[27])((ID2D1RenderTarget *)target, text, length, format, rect, brush, 0, 0);
}
static HRESULT D2DEndDraw(DCompUnknown *target) {
    typedef HRESULT (STDMETHODCALLTYPE *Fn)(ID2D1RenderTarget *, UINT64 *, UINT64 *);
    return ((Fn)target->lpVtbl[49])((ID2D1RenderTarget *)target, NULL, NULL);
}

static HRESULT DCompCreateTarget(DCompUnknown *device, HWND hwnd, BOOL topmost, DCompUnknown **target) {
    typedef HRESULT (STDMETHODCALLTYPE *Fn)(DCompUnknown *, HWND, BOOL, DCompUnknown **);
    return ((Fn)device->lpVtbl[6])(device, hwnd, topmost, target);
}
static HRESULT DCompCreateVisual(DCompUnknown *device, DCompUnknown **visual) {
    typedef HRESULT (STDMETHODCALLTYPE *Fn)(DCompUnknown *, DCompUnknown **);
    return ((Fn)device->lpVtbl[7])(device, visual);
}
static HRESULT DCompSetRoot(DCompUnknown *target, DCompUnknown *visual) {
    typedef HRESULT (STDMETHODCALLTYPE *Fn)(DCompUnknown *, DCompUnknown *);
    return ((Fn)target->lpVtbl[3])(target, visual);
}
static HRESULT DCompAddVisual(DCompUnknown *visual, DCompUnknown *child) {
    typedef HRESULT (STDMETHODCALLTYPE *Fn)(DCompUnknown *, DCompUnknown *, BOOL, DCompUnknown *);
    return ((Fn)visual->lpVtbl[16])(visual, child, TRUE, NULL);
}
static HRESULT DCompAddVisualAbove(DCompUnknown *visual, DCompUnknown *child, DCompUnknown *reference) {
    typedef HRESULT (STDMETHODCALLTYPE *Fn)(DCompUnknown *, DCompUnknown *, BOOL, DCompUnknown *);
    return ((Fn)visual->lpVtbl[16])(visual, child, TRUE, reference);
}
static HRESULT DCompRemoveVisual(DCompUnknown *visual, DCompUnknown *child) {
    typedef HRESULT (STDMETHODCALLTYPE *Fn)(DCompUnknown *, DCompUnknown *);
    return ((Fn)visual->lpVtbl[17])(visual, child);
}
static HRESULT DCompSetOffset(DCompUnknown *visual, float x, float y) {
    typedef HRESULT (STDMETHODCALLTYPE *Fn)(DCompUnknown *, float);
    HRESULT hr = ((Fn)visual->lpVtbl[4])(visual, x);
    if (SUCCEEDED(hr)) hr = ((Fn)visual->lpVtbl[6])(visual, y);
    return hr;
}
static HRESULT DCompCreateSurface(DCompUnknown *device, UINT width, UINT height, DXGI_FORMAT format, DXGI_ALPHA_MODE alphaMode, DCompUnknown **surface) {
    typedef HRESULT (STDMETHODCALLTYPE *Fn)(DCompUnknown *, UINT, UINT, DXGI_FORMAT, DXGI_ALPHA_MODE, DCompUnknown **);
    return ((Fn)device->lpVtbl[8])(device, width, height, format, alphaMode, surface);
}
static HRESULT DCompSurfaceBeginDraw(DCompUnknown *surface, REFIID iid, void **update, POINT *offset) {
    typedef HRESULT (STDMETHODCALLTYPE *Fn)(DCompUnknown *, const RECT *, REFIID, void **, POINT *);
    return ((Fn)surface->lpVtbl[3])(surface, NULL, iid, update, offset);
}
static HRESULT DCompSurfaceEndDraw(DCompUnknown *surface) {
    typedef HRESULT (STDMETHODCALLTYPE *Fn)(DCompUnknown *);
    return ((Fn)surface->lpVtbl[4])(surface);
}
static HRESULT DCompCreateSurfaceFromHandle(DCompUnknown *device, HANDLE handle, IUnknown **surface) {
    typedef HRESULT (STDMETHODCALLTYPE *Fn)(DCompUnknown *, HANDLE, IUnknown **);
    return ((Fn)device->lpVtbl[10])(device, handle, surface);
}
static HRESULT DCompSetContent(DCompUnknown *visual, IUnknown *content) {
    typedef HRESULT (STDMETHODCALLTYPE *Fn)(DCompUnknown *, IUnknown *);
    return ((Fn)visual->lpVtbl[15])(visual, content);
}
static HRESULT DCompCommit(DCompUnknown *device) {
    typedef HRESULT (STDMETHODCALLTYPE *Fn)(DCompUnknown *);
    return ((Fn)device->lpVtbl[3])(device);
}
static void DCompRelease(DCompUnknown *object) {
    typedef ULONG (STDMETHODCALLTYPE *Fn)(DCompUnknown *);
    if (object) ((Fn)object->lpVtbl[2])(object);
}

#define APP_NAME L"FastVideoPlayer"
#define MAX_FILES 2048
#define TIMER_PREVIEW 1
#define TIMER_SMOKE 2
#define TIMER_SMOKE_SWITCH 3
#define TIMER_FULLSCREEN_COOLDOWN 5
#define TIMER_SMOKE_FULLSCREEN 6
#define FULLSCREEN_COOLDOWN_MS 300
#define SEEK_SECONDS 10.0
#define WM_APP_MEDIA_EVENT (WM_APP + 1)
#define WM_APP_SURFACE_READY (WM_APP + 2)
#define WM_APP_DCOMP_REFRESH (WM_APP + 3)
#define WM_APP_START_HELD_SOURCE (WM_APP + 4)

typedef struct NotifyObject {
    IMFMediaEngineNotify iface;
    LONG refs;
    HWND hwnd;
} NotifyObject;

typedef struct SurfaceUpdateRequest {
    IUnknown iface;
    LONG refs;
    IMFMediaEngine *engine;
    HWND hwnd;
    RECT dest;
    UINT generation;
    HRESULT hr;
    HANDLE swapchain;
    DWORD aspectWidth, aspectHeight;
} SurfaceUpdateRequest;

static HWND g_main, g_video, g_playlistPanel, g_list, g_status, g_infoPanel;
static WNDPROC g_videoOriginalProc;
static HBRUSH g_infoBrush, g_listBrush;
static IMFMediaEngine *g_engine;
static ID2D1Factory *g_d2dFactory;
static IUnknown *g_writeFactory;
static IMFMediaEngineNotify *g_notify;
static IMFDXGIDeviceManager *g_dxgiManager;
static ID3D11Device *g_d3dDevice;
static ID3D11DeviceContext *g_d3dContext;
static DCompUnknown *g_dcompDevice, *g_dcompTarget, *g_dcompRoot, *g_mediaVisual;
static IUnknown *g_dcompSurface;
static DCompUnknown *g_infoVisual, *g_infoSurface;
static BOOL g_dcompReady, g_windowlessEnabled, g_visualPlaybackReady, g_playWhenVisualReady;
static BOOL g_holdOldSurfaceUntilFirstFrame;
static BOOL g_heldSourceStarted;
static WCHAR g_files[MAX_FILES][MAX_PATH];
static WCHAR g_playlistDir[MAX_PATH];
static UINT g_fileCount, g_current = (UINT)-1;
static UINT g_previewSeconds = 0;
static BOOL g_fullscreen = FALSE, g_muted = FALSE, g_randomMode = FALSE;
static BOOL g_fullscreenTransition = FALSE;
static BOOL g_fullscreenRequestPending = FALSE;
static BOOL g_requestedFullscreen = FALSE;
static BOOL g_fullscreenCooldownActive = FALSE;
static BOOL g_dcompRefreshScheduled = FALSE;
static BOOL g_surfaceUpdateInFlight = FALSE;
static BOOL g_surfaceUpdateAgain = FALSE;
static BOOL g_surfaceMetadataPending = FALSE;
static BOOL g_mediaMetadataAvailable = FALSE;
static UINT g_surfaceGeneration = 0;
static HRESULT g_surfaceUpdateResult = S_OK;
static IMFAsyncCallback g_surfaceCallback;
static BOOL g_playlistVisible = FALSE;
static BOOL g_headlessSmokeTest = FALSE;
static BOOL g_headlessSmokeSelect = FALSE;
static int g_smokeExitCode = 0;
static int g_smokePhase = 0;
static BOOL g_infoVisible = FALSE;
static WCHAR g_infoText[MAX_PATH + 320];
static double g_videoAspect = 0.0;
static LONG_PTR g_windowStyle;
static LONG_PTR g_windowExStyle;
static WINDOWPLACEMENT g_placement = { sizeof(WINDOWPLACEMENT) };
static double g_volume = 0.0;

static HRESULT DrawInfoOverlay(void);
static void RequestDCompVideoSurfaceUpdate(BOOL metadataPending);
static HRESULT DetachDCompVideoSurface(void);
static void ScheduleDCompRefresh(void);
static void ToggleFullscreen(void);
static void QueueFullscreenToggle(void);
static void FitWindowToVideoAspect(int videoWidth, int panelWidth);

static void ConfigureWindowChrome(HWND hwnd) {
    BOOL darkMode = TRUE;
    COLORREF captionColor = RGB(18, 18, 18);
    COLORREF textColor = RGB(240, 240, 240);
    COLORREF borderColor = RGB(88, 88, 88);
    HRESULT hr = DwmSetWindowAttribute(hwnd, DWMWA_USE_IMMERSIVE_DARK_MODE,
        &darkMode, sizeof(darkMode));
    if (FAILED(hr)) {
        const DWORD legacyDarkModeAttribute = 19;
        DwmSetWindowAttribute(hwnd, legacyDarkModeAttribute, &darkMode, sizeof(darkMode));
    }
    DwmSetWindowAttribute(hwnd, DWMWA_CAPTION_COLOR, &captionColor, sizeof(captionColor));
    DwmSetWindowAttribute(hwnd, DWMWA_TEXT_COLOR, &textColor, sizeof(textColor));
    DwmSetWindowAttribute(hwnd, DWMWA_BORDER_COLOR, &borderColor, sizeof(borderColor));
}

static HRESULT STDMETHODCALLTYPE Notify_QueryInterface(IMFMediaEngineNotify *self, REFIID iid, void **out);
static ULONG STDMETHODCALLTYPE Notify_AddRef(IMFMediaEngineNotify *self);
static ULONG STDMETHODCALLTYPE Notify_Release(IMFMediaEngineNotify *self);
static HRESULT STDMETHODCALLTYPE Notify_Event(IMFMediaEngineNotify *self, DWORD event, DWORD_PTR param1, DWORD param2);

static IMFMediaEngineNotifyVtbl g_notifyVtbl = {
    Notify_QueryInterface, Notify_AddRef, Notify_Release, Notify_Event
};

static NotifyObject *NotifyFromInterface(IMFMediaEngineNotify *iface) {
    return (NotifyObject *)iface;
}

static HRESULT STDMETHODCALLTYPE Notify_QueryInterface(IMFMediaEngineNotify *self, REFIID iid, void **out) {
    if (!out) return E_POINTER;
    *out = NULL;
    if (IsEqualIID(iid, &IID_IUnknown) || IsEqualIID(iid, &IID_IMFMediaEngineNotify)) {
        *out = self;
        Notify_AddRef(self);
        return S_OK;
    }
    return E_NOINTERFACE;
}

static ULONG STDMETHODCALLTYPE Notify_AddRef(IMFMediaEngineNotify *self) {
    return (ULONG)InterlockedIncrement(&NotifyFromInterface(self)->refs);
}

static ULONG STDMETHODCALLTYPE Notify_Release(IMFMediaEngineNotify *self) {
    LONG refs = InterlockedDecrement(&NotifyFromInterface(self)->refs);
    if (!refs) HeapFree(GetProcessHeap(), 0, self);
    return (ULONG)refs;
}

static HRESULT STDMETHODCALLTYPE Notify_Event(IMFMediaEngineNotify *self, DWORD event, DWORD_PTR param1, DWORD param2) {
    NotifyObject *notify = NotifyFromInterface(self);
    (void)param1; (void)param2;
    if (notify->hwnd && !PostMessageW(notify->hwnd, WM_APP_MEDIA_EVENT, event, 0)) return HRESULT_FROM_WIN32(GetLastError());
    return S_OK;
}

static void SetStatus(const WCHAR *message) {
    if (g_status) SetWindowTextW(g_status, message ? message : L"");
}

static const WCHAR *CodecName(const GUID *major, const GUID *subtype, WCHAR *unknown, size_t unknownCch) {
    if (IsEqualGUID(major, &MFMediaType_Video)) {
        if (IsEqualGUID(subtype, &MFVideoFormat_H264)) return L"H.264/AVC";
        if (IsEqualGUID(subtype, &MFVideoFormat_HEVC) || IsEqualGUID(subtype, &MFVideoFormat_H265) || IsEqualGUID(subtype, &MFVideoFormat_HEVC_ES)) return L"HEVC/H.265";
        if (IsEqualGUID(subtype, &MFVideoFormat_AV1)) return L"AV1";
        if (IsEqualGUID(subtype, &MFVideoFormat_VP90)) return L"VP9";
        if (IsEqualGUID(subtype, &MFVideoFormat_VP80)) return L"VP8";
        if (IsEqualGUID(subtype, &MFVideoFormat_MJPG)) return L"Motion JPEG";
        if (IsEqualGUID(subtype, &MFVideoFormat_WVC1)) return L"VC-1";
        if (IsEqualGUID(subtype, &MFVideoFormat_WMV3)) return L"WMV 9";
        if (IsEqualGUID(subtype, &MFVideoFormat_MPEG2)) return L"MPEG-2";
        if (IsEqualGUID(subtype, &MFVideoFormat_MP4V)) return L"MPEG-4 Part 2";
        return L"未知视频编码";
    }
    if (IsEqualGUID(major, &MFMediaType_Audio)) {
        if (IsEqualGUID(subtype, &MFAudioFormat_AAC)) return L"AAC";
        if (IsEqualGUID(subtype, &MFAudioFormat_MP3)) return L"MP3";
        if (IsEqualGUID(subtype, &MFAudioFormat_WMAudioV8)) return L"WMA 8";
        if (IsEqualGUID(subtype, &MFAudioFormat_WMAudioV9)) return L"WMA 9";
        if (IsEqualGUID(subtype, &MFAudioFormat_PCM)) return L"PCM";
        if (IsEqualGUID(subtype, &MFAudioFormat_Float)) return L"PCM Float";
        if (IsEqualGUID(subtype, &MFAudioFormat_FLAC)) return L"FLAC";
        if (IsEqualGUID(subtype, &MFAudioFormat_Dolby_AC3)) return L"AC-3";
        return L"未知音频编码";
    }
    StringFromGUID2(subtype, unknown, (int)unknownCch);
    return unknown;
}

static void FormatBitrate(UINT64 bitsPerSecond, WCHAR *text, size_t textCch) {
    if (!bitsPerSecond) wcscpy_s(text, textCch, L"未提供");
    else if (bitsPerSecond >= 1000000)
        _snwprintf_s(text, textCch, _TRUNCATE, L"%.2f Mbps", bitsPerSecond / 1000000.0);
    else
        _snwprintf_s(text, textCch, _TRUNCATE, L"%llu kbps", (unsigned long long)((bitsPerSecond + 500) / 1000));
}

static BOOL ReadStreamGuid(IMFMediaEngineEx *engine, DWORD stream, REFGUID attribute, GUID *value) {
    PROPVARIANT prop;
    HRESULT hr;
    PropVariantInit(&prop);
    hr = IMFMediaEngineEx_GetStreamAttribute(engine, stream, attribute, &prop);
    if (SUCCEEDED(hr) && prop.vt == VT_CLSID && prop.puuid) *value = *prop.puuid;
    else hr = E_FAIL;
    PropVariantClear(&prop);
    return SUCCEEDED(hr);
}

static UINT64 ReadStreamBitrate(IMFMediaEngineEx *engine, DWORD stream, const GUID *major) {
    PROPVARIANT prop;
    UINT64 bitrate = 0;
    PropVariantInit(&prop);
    if (SUCCEEDED(IMFMediaEngineEx_GetStreamAttribute(engine, stream, &MF_MT_AVG_BITRATE, &prop))) {
        if (prop.vt == VT_UI4) bitrate = prop.ulVal;
        else if (prop.vt == VT_UI8) bitrate = prop.uhVal.QuadPart;
    }
    PropVariantClear(&prop);
    if (!bitrate && IsEqualGUID(major, &MFMediaType_Audio)) {
        PropVariantInit(&prop);
        if (SUCCEEDED(IMFMediaEngineEx_GetStreamAttribute(engine, stream, &MF_MT_AUDIO_AVG_BYTES_PER_SECOND, &prop))) {
            if (prop.vt == VT_UI4) bitrate = (UINT64)prop.ulVal * 8;
            else if (prop.vt == VT_UI8) bitrate = prop.uhVal.QuadPart * 8;
        }
        PropVariantClear(&prop);
    }
    return bitrate;
}

static void UpdateMediaInfo(void) {
    IMFMediaEngineEx *engineEx = NULL;
    WCHAR videoCodec[64] = L"未找到", audioCodec[64] = L"未找到";
    WCHAR videoRate[40] = L"未提供", audioRate[40] = L"未提供";
    DWORD streamCount = 0, width = 0, height = 0;
    UINT64 videoBitrate = 0, audioBitrate = 0;
    BOOL hasVideo = FALSE, hasAudio = FALSE;
    if (g_current == (UINT)-1 || g_current >= g_fileCount || !g_engine) {
        wcscpy_s(g_infoText, _countof(g_infoText), L"当前没有正在播放的视频");
        if (g_infoPanel) SetWindowTextW(g_infoPanel, g_infoText);
        if (g_dcompReady) DrawInfoOverlay();
        return;
    }
    if (IMFMediaEngine_GetReadyState(g_engine) < MF_MEDIA_ENGINE_READY_HAVE_METADATA) {
        wcscpy_s(g_infoText, _countof(g_infoText), L"正在读取媒体信息…");
        if (g_infoPanel) SetWindowTextW(g_infoPanel, g_infoText);
        if (g_dcompReady) DrawInfoOverlay();
        return;
    }
    if (FAILED(IMFMediaEngine_QueryInterface(g_engine, &IID_IMFMediaEngineEx, (void **)&engineEx))) {
        wcscpy_s(g_infoText, _countof(g_infoText), L"正在读取媒体信息…");
        if (g_infoPanel) SetWindowTextW(g_infoPanel, g_infoText);
        if (g_dcompReady) DrawInfoOverlay();
        return;
    }
    if (SUCCEEDED(IMFMediaEngineEx_GetNumberOfStreams(engineEx, &streamCount))) {
        for (DWORD i = 0; i < streamCount; ++i) {
            GUID major, subtype;
            WCHAR unknown[64] = L"";
            const WCHAR *codec;
            if (!ReadStreamGuid(engineEx, i, &MF_MT_MAJOR_TYPE, &major) ||
                !ReadStreamGuid(engineEx, i, &MF_MT_SUBTYPE, &subtype)) continue;
            codec = CodecName(&major, &subtype, unknown, _countof(unknown));
            if (IsEqualGUID(&major, &MFMediaType_Video) && !hasVideo) {
                wcscpy_s(videoCodec, _countof(videoCodec), codec);
                videoBitrate = ReadStreamBitrate(engineEx, i, &major);
                hasVideo = TRUE;
            } else if (IsEqualGUID(&major, &MFMediaType_Audio) && !hasAudio) {
                wcscpy_s(audioCodec, _countof(audioCodec), codec);
                audioBitrate = ReadStreamBitrate(engineEx, i, &major);
                hasAudio = TRUE;
            }
        }
    }
    IMFMediaEngineEx_GetNativeVideoSize(engineEx, &width, &height);
    IMFMediaEngineEx_Release(engineEx);
    FormatBitrate(videoBitrate, videoRate, _countof(videoRate));
    FormatBitrate(audioBitrate, audioRate, _countof(audioRate));
    if (width && height) {
        WCHAR dimensions[32];
        _snwprintf_s(dimensions, _countof(dimensions), _TRUNCATE, L"%lu×%lu", width, height);
        _snwprintf_s(g_infoText, _countof(g_infoText), _TRUNCATE,
            L"文件：%s\r\n视频：%s · %s · %s\r\n音频：%s · %s",
            PathFindFileNameW(g_files[g_current]), videoCodec, dimensions, videoRate, audioCodec, audioRate);
    } else {
        _snwprintf_s(g_infoText, _countof(g_infoText), _TRUNCATE,
            L"文件：%s\r\n视频：%s · %s\r\n音频：%s · %s",
            PathFindFileNameW(g_files[g_current]), videoCodec, videoRate, audioCodec, audioRate);
    }
    if (g_infoPanel) SetWindowTextW(g_infoPanel, g_infoText);
    if (g_dcompReady) DrawInfoOverlay();
    else if (g_infoVisible && g_infoPanel) SetWindowPos(g_infoPanel, HWND_TOP, 0, 0, 0, 0,
        SWP_NOMOVE | SWP_NOSIZE | SWP_NOACTIVATE | SWP_SHOWWINDOW);
}

static void ToggleMediaInfo(void) {
    g_infoVisible = !g_infoVisible;
    if (g_infoVisible) UpdateMediaInfo();
    if (g_dcompReady && g_infoVisual) {
        HRESULT hr;
        if (g_infoVisible) hr = DCompAddVisualAbove(g_dcompRoot, g_infoVisual, g_mediaVisual);
        else hr = DCompRemoveVisual(g_dcompRoot, g_infoVisual);
        if (SUCCEEDED(hr)) hr = DCompCommit(g_dcompDevice);
        if (FAILED(hr)) SetStatus(L"无法切换媒体信息图层");
    } else if (g_infoPanel) {
        ShowWindow(g_infoPanel, g_infoVisible ? SW_SHOWNOACTIVATE : SW_HIDE);
        if (g_infoVisible) SetWindowPos(g_infoPanel, HWND_TOP, 0, 0, 0, 0,
            SWP_NOMOVE | SWP_NOSIZE | SWP_NOACTIVATE | SWP_SHOWWINDOW);
    }
}

static void ArmPreviewTimer(void) {
    KillTimer(g_main, TIMER_PREVIEW);
    if (g_engine && g_current != (UINT)-1 && g_previewSeconds > 0)
        SetTimer(g_main, TIMER_PREVIEW, g_previewSeconds * 1000, NULL);
}

static void SetPreviewMode(UINT seconds) {
    WCHAR msg[96];
    g_previewSeconds = seconds;
    ArmPreviewTimer();
    if (seconds == 0) {
        SetStatus(L"正常连续播放");
    } else {
        _snwprintf_s(msg, _countof(msg), _TRUNCATE, L"%u 秒试播", seconds);
        SetStatus(msg);
    }
}

static int PlaylistPanelWidth(int clientWidth) {
    return min(300, max(0, clientWidth - 200));
}

static void FitWindowToVideoAspect(int videoWidth, int panelWidth) {
    RECT windowRect, clientRect;
    MONITORINFO mi;
    int currentClientHeight, nonClientWidth, nonClientHeight;
    int targetClientWidth, targetClientHeight, targetWindowWidth, targetWindowHeight;
    int maxWindowWidth, maxWindowHeight, x, y;
    BOOL wasTransition;
    if (!g_main || g_fullscreen || !GetWindowRect(g_main, &windowRect) || !GetClientRect(g_main, &clientRect)) return;
    currentClientHeight = clientRect.bottom - clientRect.top;
    nonClientWidth = windowRect.right - windowRect.left - (clientRect.right - clientRect.left);
    nonClientHeight = windowRect.bottom - windowRect.top - currentClientHeight;
    videoWidth = max(320, videoWidth);
    targetClientHeight = g_videoAspect > 0.0 ? (int)(videoWidth / g_videoAspect + 0.5) : currentClientHeight;
    mi.cbSize = sizeof(mi);
    if (GetMonitorInfoW(MonitorFromWindow(g_main, MONITOR_DEFAULTTONEAREST), &mi)) {
        maxWindowWidth = mi.rcWork.right - mi.rcWork.left;
        maxWindowHeight = mi.rcWork.bottom - mi.rcWork.top;
        maxWindowWidth = max(320, maxWindowWidth);
        maxWindowHeight = max(240, maxWindowHeight);
    } else {
        maxWindowWidth = windowRect.right - windowRect.left;
        maxWindowHeight = windowRect.bottom - windowRect.top;
        SetRect(&mi.rcWork, 0, 0, windowRect.right, windowRect.bottom);
    }
    targetClientWidth = videoWidth + panelWidth;
    targetWindowWidth = targetClientWidth + nonClientWidth;
    targetWindowHeight = targetClientHeight + nonClientHeight;
    if (targetWindowWidth > maxWindowWidth) {
        videoWidth = max(320, maxWindowWidth - nonClientWidth - panelWidth);
        targetClientWidth = videoWidth + panelWidth;
        if (g_videoAspect > 0.0) targetClientHeight = (int)(videoWidth / g_videoAspect + 0.5);
        targetWindowWidth = targetClientWidth + nonClientWidth;
        targetWindowHeight = targetClientHeight + nonClientHeight;
    }
    if (targetWindowHeight > maxWindowHeight) {
        targetClientHeight = max(180, maxWindowHeight - nonClientHeight);
        if (g_videoAspect > 0.0) videoWidth = max(320, (int)(targetClientHeight * g_videoAspect + 0.5));
        targetClientWidth = videoWidth + panelWidth;
        targetWindowWidth = targetClientWidth + nonClientWidth;
        targetWindowHeight = targetClientHeight + nonClientHeight;
    }
    if (targetWindowWidth > maxWindowWidth) {
        targetClientWidth = max(320 + panelWidth, maxWindowWidth - nonClientWidth);
        videoWidth = targetClientWidth - panelWidth;
        if (g_videoAspect > 0.0) targetClientHeight = max(180, (int)(videoWidth / g_videoAspect + 0.5));
        targetWindowWidth = targetClientWidth + nonClientWidth;
        targetWindowHeight = targetClientHeight + nonClientHeight;
    }
    x = windowRect.left;
    y = windowRect.top;
    if (x + targetWindowWidth > mi.rcWork.right) x = mi.rcWork.right - targetWindowWidth;
    if (y + targetWindowHeight > mi.rcWork.bottom) y = mi.rcWork.bottom - targetWindowHeight;
    if (x < mi.rcWork.left) x = mi.rcWork.left;
    if (y < mi.rcWork.top) y = mi.rcWork.top;
    wasTransition = g_fullscreenTransition;
    g_fullscreenTransition = TRUE;
    SetWindowPos(g_main, NULL, x, y, targetWindowWidth, targetWindowHeight,
        SWP_NOZORDER | SWP_NOACTIVATE | SWP_FRAMECHANGED);
    g_fullscreenTransition = wasTransition;
}

static void LayoutChildren(void) {
    RECT rc;
    int width, height;
    if (!g_main || !g_video) return;
    GetClientRect(g_main, &rc);
    width = rc.right - rc.left;
    height = rc.bottom - rc.top;
    if (g_fullscreen) {
        if (g_playlistPanel) ShowWindow(g_playlistPanel, SW_HIDE);
        if (g_list) ShowWindow(g_list, SW_HIDE);
        if (g_status) ShowWindow(g_status, SW_HIDE);
        MoveWindow(g_video, 0, 0, width, height, TRUE);
    } else {
        const int panelWidth = PlaylistPanelWidth(width);
        const int listTop = 8;
        const int statusHeight = 44;
        const int statusY = height - statusHeight - 8;
        int videoWidth = width;
        if (g_playlistVisible) {
            videoWidth = width - panelWidth;
            if (g_playlistPanel) {
                MoveWindow(g_playlistPanel, videoWidth, 0, panelWidth, height, TRUE);
                ShowWindow(g_playlistPanel, SW_SHOW);
            }
            if (g_list) {
                MoveWindow(g_list, videoWidth + 8, listTop, max(0, panelWidth - 16),
                    max(0, statusY - listTop - 4), TRUE);
                ShowWindow(g_list, SW_SHOW);
            }
            if (g_status) {
                MoveWindow(g_status, videoWidth + 8, statusY, max(0, panelWidth - 16), statusHeight, TRUE);
                ShowWindow(g_status, SW_SHOW);
            }
        } else {
            if (g_playlistPanel) ShowWindow(g_playlistPanel, SW_HIDE);
            if (g_list) ShowWindow(g_list, SW_HIDE);
            if (g_status) ShowWindow(g_status, SW_HIDE);
        }
        MoveWindow(g_video, 0, 0, max(0, videoWidth), height, TRUE);
    }
    if (!g_dcompReady && g_infoPanel) {
        SetWindowPos(g_infoPanel, HWND_TOP,
            g_fullscreen ? 28 : 24, 28, 580, 132, SWP_NOACTIVATE);
        ShowWindow(g_infoPanel, g_infoVisible ? SW_SHOWNOACTIVATE : SW_HIDE);
    }
}

static void ScheduleDCompRefresh(void) {
    if (!g_main || !g_dcompReady || g_dcompRefreshScheduled) return;
    g_dcompRefreshScheduled = PostMessageW(g_main, WM_APP_DCOMP_REFRESH, 0, 0) != 0;
}

static void TogglePlaylist(void) {
    if (g_fullscreen) {
        g_playlistVisible = TRUE;
        ToggleFullscreen();
    } else {
        RECT rc;
        int clientWidth = 0;
        int oldPanelWidth = 0;
        int videoWidth;
        int newPanelWidth;
        BOOL wasTransition = g_fullscreenTransition;
        if (GetClientRect(g_main, &rc)) {
            clientWidth = rc.right - rc.left;
            oldPanelWidth = g_playlistVisible ? PlaylistPanelWidth(clientWidth) : 0;
        }
        videoWidth = max(0, clientWidth - oldPanelWidth);
        g_playlistVisible = !g_playlistVisible;
        newPanelWidth = g_playlistVisible ? PlaylistPanelWidth(clientWidth + 300) : 0;
        g_fullscreenTransition = TRUE;
        FitWindowToVideoAspect(videoWidth, newPanelWidth);
        LayoutChildren();
        g_fullscreenTransition = wasTransition;
        ScheduleDCompRefresh();
    }
}

static void ToggleFullscreen(void) {
    MONITORINFO mi;
    if (!g_main) return;
    if (!g_fullscreen) {
        g_placement.length = sizeof(g_placement);
        GetWindowPlacement(g_main, &g_placement);
        g_windowStyle = GetWindowLongPtrW(g_main, GWL_STYLE);
        g_windowExStyle = GetWindowLongPtrW(g_main, GWL_EXSTYLE);
        mi.cbSize = sizeof(mi);
        GetMonitorInfoW(MonitorFromWindow(g_main, MONITOR_DEFAULTTONEAREST), &mi);
        SetWindowLongPtrW(g_main, GWL_STYLE, g_windowStyle & ~(LONG_PTR)WS_OVERLAPPEDWINDOW);
        SetWindowLongPtrW(g_main, GWL_EXSTYLE, g_windowExStyle & ~(LONG_PTR)WS_EX_WINDOWEDGE);
        g_fullscreen = TRUE;
        g_fullscreenTransition = TRUE;
        SetWindowPos(g_main, HWND_TOP, mi.rcMonitor.left, mi.rcMonitor.top,
            mi.rcMonitor.right - mi.rcMonitor.left, mi.rcMonitor.bottom - mi.rcMonitor.top,
            SWP_FRAMECHANGED | (g_headlessSmokeTest ? SWP_NOACTIVATE : SWP_SHOWWINDOW));
    } else {
        SetWindowLongPtrW(g_main, GWL_STYLE, g_windowStyle ? g_windowStyle : (WS_OVERLAPPEDWINDOW | WS_VISIBLE));
        SetWindowLongPtrW(g_main, GWL_EXSTYLE, g_windowExStyle ? g_windowExStyle : WS_EX_WINDOWEDGE);
        g_fullscreen = FALSE;
        g_fullscreenTransition = TRUE;
        if (g_headlessSmokeTest) {
            int width = g_placement.rcNormalPosition.right - g_placement.rcNormalPosition.left;
            int height = g_placement.rcNormalPosition.bottom - g_placement.rcNormalPosition.top;
            SetWindowPos(g_main, NULL, g_placement.rcNormalPosition.left, g_placement.rcNormalPosition.top,
                width, height, SWP_NOZORDER | SWP_NOACTIVATE | SWP_FRAMECHANGED);
        } else {
            SetWindowPlacement(g_main, &g_placement);
            SetWindowPos(g_main, NULL, 0, 0, 0, 0,
                SWP_NOMOVE | SWP_NOSIZE | SWP_NOZORDER | SWP_FRAMECHANGED);
        }
    }
    g_fullscreenTransition = FALSE;
    if (!g_fullscreen) {
        RECT rc;
        if (GetClientRect(g_main, &rc)) {
            int width = rc.right - rc.left;
            int panelWidth = g_playlistVisible ? PlaylistPanelWidth(width) : 0;
            FitWindowToVideoAspect(max(0, width - panelWidth), panelWidth);
        }
    }
    LayoutChildren();
    ScheduleDCompRefresh();
}

static void QueueFullscreenToggle(void) {
    if (!g_main) return;
    if (!g_fullscreenCooldownActive) {
        ToggleFullscreen();
        g_requestedFullscreen = g_fullscreen;
        g_fullscreenRequestPending = FALSE;
        g_fullscreenCooldownActive = TRUE;
        if (!SetTimer(g_main, TIMER_FULLSCREEN_COOLDOWN, FULLSCREEN_COOLDOWN_MS, NULL))
            g_fullscreenCooldownActive = FALSE;
        return;
    }
    if (!g_fullscreenRequestPending) g_requestedFullscreen = g_fullscreen;
    g_requestedFullscreen = !g_requestedFullscreen;
    g_fullscreenRequestPending = (g_requestedFullscreen != g_fullscreen);
}

static void RefreshPlaylist(const WCHAR *directory) {
    WIN32_FIND_DATAW fd;
    HANDLE find;
    WCHAR pattern[MAX_PATH];
    g_fileCount = 0;
    if (g_list) SendMessageW(g_list, LB_RESETCONTENT, 0, 0);
    if (directory && directory[0]) wcscpy_s(g_playlistDir, MAX_PATH, directory);
    else GetCurrentDirectoryW(MAX_PATH, g_playlistDir);
    _snwprintf_s(pattern, MAX_PATH, _TRUNCATE, L"%s\\*.mp4", g_playlistDir);
    find = FindFirstFileW(pattern, &fd);
    if (find != INVALID_HANDLE_VALUE) {
        do {
            if (!(fd.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY) && g_fileCount < MAX_FILES) {
                _snwprintf_s(g_files[g_fileCount], MAX_PATH, _TRUNCATE, L"%s\\%s", g_playlistDir, fd.cFileName);
                ++g_fileCount;
            }
        } while (FindNextFileW(find, &fd));
        FindClose(find);
    }
    for (UINT i = 0; i < g_fileCount; ++i) {
        for (UINT j = i + 1; j < g_fileCount; ++j) {
            if (_wcsicmp(g_files[i], g_files[j]) > 0) {
                WCHAR temp[MAX_PATH];
                wcscpy_s(temp, MAX_PATH, g_files[i]);
                wcscpy_s(g_files[i], MAX_PATH, g_files[j]);
                wcscpy_s(g_files[j], MAX_PATH, temp);
            }
        }
    }
    if (g_list) {
        for (UINT i = 0; i < g_fileCount; ++i)
            SendMessageW(g_list, LB_ADDSTRING, 0, (LPARAM)PathFindFileNameW(g_files[i]));
    }
    if (g_fileCount == 0) {
        SetStatus(L"此目录没有 MP4 文件");
    } else {
        WCHAR msg[128];
        _snwprintf_s(msg, 128, _TRUNCATE, L"%u 个视频 · %s", g_fileCount, g_playlistDir);
        SetStatus(msg);
    }
}

static HRESULT CreateMediaEngine(HWND playbackHwnd) {
    IMFMediaEngineClassFactory *factory = NULL;
    IMFAttributes *attrs = NULL;
    NotifyObject *notify = NULL;
    D3D_FEATURE_LEVEL level;
    HRESULT hr;
    UINT resetToken = 0;

    hr = D3D11CreateDevice(NULL, D3D_DRIVER_TYPE_HARDWARE, NULL,
        D3D11_CREATE_DEVICE_BGRA_SUPPORT | D3D11_CREATE_DEVICE_VIDEO_SUPPORT,
        NULL, 0, D3D11_SDK_VERSION, &g_d3dDevice, &level, &g_d3dContext);
    if (FAILED(hr)) {
        hr = D3D11CreateDevice(NULL, D3D_DRIVER_TYPE_HARDWARE, NULL,
            D3D11_CREATE_DEVICE_BGRA_SUPPORT, NULL, 0, D3D11_SDK_VERSION,
            &g_d3dDevice, &level, &g_d3dContext);
    }
    if (SUCCEEDED(hr)) {
        hr = MFCreateDXGIDeviceManager(&resetToken, &g_dxgiManager);
        if (SUCCEEDED(hr)) hr = IMFDXGIDeviceManager_ResetDevice(g_dxgiManager, (IUnknown *)g_d3dDevice, resetToken);
        if (FAILED(hr)) {
            if (g_dxgiManager) { IMFDXGIDeviceManager_Release(g_dxgiManager); g_dxgiManager = NULL; }
            if (g_d3dContext) { ID3D11DeviceContext_Release(g_d3dContext); g_d3dContext = NULL; }
            if (g_d3dDevice) { ID3D11Device_Release(g_d3dDevice); g_d3dDevice = NULL; }
        }
    }

    if (g_d3dDevice) {
        IDXGIDevice *dxgiDevice = NULL;
        hr = ID3D11Device_QueryInterface(g_d3dDevice, &IID_IDXGIDeviceLocal, (void **)&dxgiDevice);
        if (SUCCEEDED(hr)) hr = DCompositionCreateDevice(dxgiDevice, &IID_IDCompositionDeviceLocal, (void **)&g_dcompDevice);
        if (dxgiDevice) IDXGIDevice_Release(dxgiDevice);
        if (SUCCEEDED(hr)) hr = DCompCreateTarget(g_dcompDevice, playbackHwnd, FALSE, &g_dcompTarget);
        if (SUCCEEDED(hr)) hr = DCompCreateVisual(g_dcompDevice, &g_dcompRoot);
        if (SUCCEEDED(hr)) hr = DCompCreateVisual(g_dcompDevice, &g_mediaVisual);
        if (SUCCEEDED(hr)) hr = DCompCreateVisual(g_dcompDevice, &g_infoVisual);
        if (SUCCEEDED(hr)) hr = DCompCreateSurface(g_dcompDevice, 580, 132,
            DXGI_FORMAT_B8G8R8A8_UNORM, DXGI_ALPHA_MODE_PREMULTIPLIED, &g_infoSurface);
        if (SUCCEEDED(hr)) hr = DCompSetContent(g_infoVisual, (IUnknown *)g_infoSurface);
        if (SUCCEEDED(hr)) hr = DCompSetOffset(g_infoVisual, 24.0f, 28.0f);
        if (SUCCEEDED(hr)) hr = DCompAddVisual(g_dcompRoot, g_mediaVisual);
        if (SUCCEEDED(hr)) hr = DrawInfoOverlay();
        if (SUCCEEDED(hr)) hr = DCompSetRoot(g_dcompTarget, g_dcompRoot);
        if (SUCCEEDED(hr)) hr = DCompCommit(g_dcompDevice);
        if (SUCCEEDED(hr)) g_dcompReady = TRUE;
        else {
            if (g_dcompTarget) DCompSetRoot(g_dcompTarget, NULL);
            DCompRelease(g_infoSurface); g_infoSurface = NULL;
            DCompRelease(g_infoVisual); g_infoVisual = NULL;
            DCompRelease(g_mediaVisual); g_mediaVisual = NULL;
            DCompRelease(g_dcompRoot); g_dcompRoot = NULL;
            DCompRelease(g_dcompTarget); g_dcompTarget = NULL;
            DCompRelease(g_dcompDevice); g_dcompDevice = NULL;
        }
    }

    notify = (NotifyObject *)HeapAlloc(GetProcessHeap(), HEAP_ZERO_MEMORY, sizeof(*notify));
    if (!notify) return E_OUTOFMEMORY;
    notify->iface.lpVtbl = &g_notifyVtbl;
    notify->refs = 1;
    notify->hwnd = g_main;
    g_notify = &notify->iface;

    hr = MFCreateAttributes(&attrs, 4);
    if (SUCCEEDED(hr)) hr = IMFAttributes_SetUnknown(attrs, &MF_MEDIA_ENGINE_CALLBACK, (IUnknown *)g_notify);
    if (SUCCEEDED(hr) && !g_dcompReady) hr = IMFAttributes_SetUINT64(attrs, &MF_MEDIA_ENGINE_PLAYBACK_HWND, (UINT64)(UINT_PTR)playbackHwnd);
    if (SUCCEEDED(hr) && g_dxgiManager) hr = IMFAttributes_SetUnknown(attrs, &MF_MEDIA_ENGINE_DXGI_MANAGER, (IUnknown *)g_dxgiManager);
    if (SUCCEEDED(hr)) hr = CoCreateInstance(&CLSID_MFMediaEngineClassFactory, NULL, CLSCTX_INPROC_SERVER,
        &IID_IMFMediaEngineClassFactory, (void **)&factory);
    if (SUCCEEDED(hr)) hr = IMFMediaEngineClassFactory_CreateInstance(factory, 0, attrs, &g_engine);
    if (attrs) { IMFAttributes_Release(attrs); attrs = NULL; }
    if (factory) IMFMediaEngineClassFactory_Release(factory);
    return hr;
}

static HRESULT STDMETHODCALLTYPE SurfaceRequest_QueryInterface(IUnknown *self, REFIID iid, void **out) {
    if (!out) return E_POINTER;
    *out = NULL;
    if (IsEqualIID(iid, &IID_IUnknown)) {
        *out = self;
        IUnknown_AddRef(self);
        return S_OK;
    }
    return E_NOINTERFACE;
}

static ULONG STDMETHODCALLTYPE SurfaceRequest_AddRef(IUnknown *self) {
    return (ULONG)InterlockedIncrement(&((SurfaceUpdateRequest *)self)->refs);
}

static ULONG STDMETHODCALLTYPE SurfaceRequest_Release(IUnknown *self) {
    SurfaceUpdateRequest *request = (SurfaceUpdateRequest *)self;
    LONG refs = InterlockedDecrement(&request->refs);
    if (!refs) {
        if (request->engine) IMFMediaEngine_Release(request->engine);
        HeapFree(GetProcessHeap(), 0, request);
    }
    return (ULONG)refs;
}

static IUnknownVtbl g_surfaceRequestVtbl = {
    SurfaceRequest_QueryInterface, SurfaceRequest_AddRef, SurfaceRequest_Release
};

static ULONG STDMETHODCALLTYPE SurfaceCallback_AddRef(IMFAsyncCallback *self);

static HRESULT STDMETHODCALLTYPE SurfaceCallback_QueryInterface(IMFAsyncCallback *self, REFIID iid, void **out) {
    (void)self;
    if (!out) return E_POINTER;
    *out = NULL;
    if (IsEqualIID(iid, &IID_IUnknown) || IsEqualIID(iid, &IID_IMFAsyncCallback)) {
        *out = &g_surfaceCallback;
        SurfaceCallback_AddRef((IMFAsyncCallback *)*out);
        return S_OK;
    }
    return E_NOINTERFACE;
}

static ULONG STDMETHODCALLTYPE SurfaceCallback_AddRef(IMFAsyncCallback *self) {
    (void)self;
    return 2;
}

static ULONG STDMETHODCALLTYPE SurfaceCallback_Release(IMFAsyncCallback *self) {
    (void)self;
    return 1;
}

static HRESULT STDMETHODCALLTYPE SurfaceCallback_GetParameters(IMFAsyncCallback *self,
        DWORD *flags, DWORD *queue) {
    (void)self;
    if (flags) *flags = 0;
    if (queue) *queue = MFASYNC_CALLBACK_QUEUE_STANDARD;
    return S_OK;
}

static HRESULT STDMETHODCALLTYPE SurfaceCallback_Invoke(IMFAsyncCallback *self, IMFAsyncResult *result) {
    SurfaceUpdateRequest *request = NULL;
    IMFMediaEngineEx *engineEx = NULL;
    HRESULT hr;
    (void)self;
    hr = IMFAsyncResult_GetState(result, (IUnknown **)&request);
    if (SUCCEEDED(hr)) hr = IMFMediaEngine_QueryInterface(request->engine, &IID_IMFMediaEngineEx, (void **)&engineEx);
    if (SUCCEEDED(hr) && !g_windowlessEnabled) {
        hr = IMFMediaEngineEx_EnableWindowlessSwapchainMode(engineEx, TRUE);
        if (SUCCEEDED(hr)) g_windowlessEnabled = TRUE;
    }
    if (SUCCEEDED(hr))
        IMFMediaEngineEx_GetVideoAspectRatio(engineEx, &request->aspectWidth, &request->aspectHeight);
    if (SUCCEEDED(hr)) hr = IMFMediaEngineEx_UpdateVideoStream(engineEx, NULL, &request->dest, NULL);
    if (SUCCEEDED(hr)) hr = IMFMediaEngineEx_GetVideoSwapchainHandle(engineEx, &request->swapchain);
    if (engineEx) IMFMediaEngineEx_Release(engineEx);
    if (request) {
        request->hr = hr;
        if (!PostMessageW(request->hwnd, WM_APP_SURFACE_READY, 0, (LPARAM)request))
            SurfaceRequest_Release((IUnknown *)request);
    }
    return hr;
}

static IMFAsyncCallbackVtbl g_surfaceCallbackVtbl = {
    SurfaceCallback_QueryInterface, SurfaceCallback_AddRef, SurfaceCallback_Release,
    SurfaceCallback_GetParameters, SurfaceCallback_Invoke
};
static IMFAsyncCallback g_surfaceCallback = { &g_surfaceCallbackVtbl };

static void RequestDCompVideoSurfaceUpdate(BOOL metadataPending) {
    SurfaceUpdateRequest *request;
    RECT dest;
    HRESULT hr;
    if (!g_dcompReady || !g_engine || !g_mediaMetadataAvailable || g_holdOldSurfaceUntilFirstFrame) return;
    if (metadataPending) g_surfaceMetadataPending = TRUE;
    GetClientRect(g_video, &dest);
    if (dest.right <= 0) dest.right = 640;
    if (dest.bottom <= 0) dest.bottom = 480;
    ++g_surfaceGeneration;
    if (g_surfaceUpdateInFlight) {
        g_surfaceUpdateAgain = TRUE;
        return;
    }
    request = (SurfaceUpdateRequest *)HeapAlloc(GetProcessHeap(), HEAP_ZERO_MEMORY, sizeof(*request));
    if (!request) {
        g_surfaceUpdateResult = E_OUTOFMEMORY;
        SetStatus(L"视频表面更新失败：内存不足");
        if (g_headlessSmokeTest && !g_smokeExitCode) g_smokeExitCode = 32;
        if (g_surfaceMetadataPending) {
            g_surfaceMetadataPending = FALSE;
            PostMessageW(g_main, WM_APP_MEDIA_EVENT, MF_MEDIA_ENGINE_EVENT_LOADEDMETADATA, 1);
        }
        return;
    }
    request->iface.lpVtbl = &g_surfaceRequestVtbl;
    request->refs = 1;
    request->engine = g_engine;
    IMFMediaEngine_AddRef(request->engine);
    request->hwnd = g_main;
    request->dest = dest;
    request->generation = g_surfaceGeneration;
    g_surfaceUpdateInFlight = TRUE;
    hr = MFPutWorkItem(MFASYNC_CALLBACK_QUEUE_MULTITHREADED, &g_surfaceCallback, (IUnknown *)request);
    SurfaceRequest_Release((IUnknown *)request);
    if (FAILED(hr)) {
        g_surfaceUpdateInFlight = FALSE;
        g_surfaceUpdateResult = hr;
        SetStatus(L"无法排队更新视频画面");
        if (g_headlessSmokeTest && !g_smokeExitCode) g_smokeExitCode = 32;
        if (g_surfaceMetadataPending) {
            g_surfaceMetadataPending = FALSE;
            PostMessageW(g_main, WM_APP_MEDIA_EVENT, MF_MEDIA_ENGINE_EVENT_LOADEDMETADATA, 1);
        }
    }
}

static HRESULT ApplyDCompVideoSurface(HANDLE swapchain) {
    IUnknown *surface = NULL;
    HRESULT hr;
    if (!swapchain) return E_HANDLE;
    hr = DCompCreateSurfaceFromHandle(g_dcompDevice, swapchain, &surface);
    if (SUCCEEDED(hr)) hr = DCompSetContent(g_mediaVisual, surface);
    if (SUCCEEDED(hr)) hr = DCompCommit(g_dcompDevice);
    if (SUCCEEDED(hr)) {
        if (g_dcompSurface) IUnknown_Release(g_dcompSurface);
        g_dcompSurface = surface;
        surface = NULL;
        g_visualPlaybackReady = TRUE;
    }
    if (surface) IUnknown_Release(surface);
    return hr;
}

static HRESULT DetachDCompVideoSurface(void) {
    HRESULT hr;
    if (!g_dcompSurface || !g_dcompReady) return S_OK;
    hr = DCompSetContent(g_mediaVisual, NULL);
    if (SUCCEEDED(hr)) hr = DCompCommit(g_dcompDevice);
    if (SUCCEEDED(hr)) {
        IUnknown_Release(g_dcompSurface);
        g_dcompSurface = NULL;
    }
    return hr;
}

static HRESULT DrawInfoOverlay(void) {
    IDXGISurface *surface = NULL;
    ID2D1RenderTarget *target = NULL;
    ID2D1SolidColorBrush *shadowBrush = NULL, *textBrush = NULL;
    void *textFormat = NULL;
    POINT offset;
    D2D1_RENDER_TARGET_PROPERTIES props = { 0 };
    D2D1_MATRIX_3X2_F transform = { 1.0f, 0.0f, 0.0f, 1.0f, 0.0f, 0.0f };
    D2D1_COLOR_F clearColor = { 0.0f, 0.0f, 0.0f, 0.0f };
    D2D1_COLOR_F shadowColor = { 0.0f, 0.0f, 0.0f, 0.78f };
    D2D1_COLOR_F textColor = { 1.0f, 1.0f, 1.0f, 1.0f };
    D2D1_RECT_F shadowRect = { 15.5f, 13.5f, 567.5f, 125.5f };
    D2D1_RECT_F textRect = { 14.0f, 12.0f, 566.0f, 124.0f };
    D2D1_FACTORY_OPTIONS factoryOptions = { 0 };
    HRESULT hr, endHr = S_OK;
    BOOL drawingStarted = FALSE;
    if (!g_infoSurface || !g_dcompDevice) return E_UNEXPECTED;
    hr = DCompSurfaceBeginDraw(g_infoSurface, &IID_IDXGISurfaceLocal, (void **)&surface, &offset);
    if (SUCCEEDED(hr)) drawingStarted = TRUE;
    if (SUCCEEDED(hr) && !g_d2dFactory)
        hr = D2D1CreateFactory(D2D1_FACTORY_TYPE_SINGLE_THREADED,
            &IID_ID2D1Factory, &factoryOptions, (void **)&g_d2dFactory);
    if (SUCCEEDED(hr) && !g_writeFactory)
        hr = DWriteCreateFactory(0, &IID_IDWriteFactoryLocal, &g_writeFactory);
    props.type = D2D1_RENDER_TARGET_TYPE_DEFAULT;
    props.pixelFormat.format = DXGI_FORMAT_B8G8R8A8_UNORM;
    props.pixelFormat.alphaMode = D2D1_ALPHA_MODE_PREMULTIPLIED;
    props.dpiX = 96.0f;
    props.dpiY = 96.0f;
    if (SUCCEEDED(hr)) hr = D2DCreateSurfaceTarget(
        (DCompUnknown *)g_d2dFactory, surface, &props, &target);
    if (SUCCEEDED(hr)) hr = D2DCreateBrush(
        (DCompUnknown *)target, &shadowColor, &shadowBrush);
    if (SUCCEEDED(hr)) hr = D2DCreateBrush(
        (DCompUnknown *)target, &textColor, &textBrush);
    if (SUCCEEDED(hr)) hr = DWriteCreateTextFormat(g_writeFactory, L"Segoe UI", &textFormat);
    if (SUCCEEDED(hr)) hr = DWriteSetWordWrapping(textFormat, 0);
    if (SUCCEEDED(hr)) {
        transform.dx = (FLOAT)offset.x;
        transform.dy = (FLOAT)offset.y;
        D2DSetTransform((DCompUnknown *)target, &transform);
        D2DBeginDraw((DCompUnknown *)target);
        D2DClear((DCompUnknown *)target, &clearColor);
        D2DDrawText((DCompUnknown *)target, g_infoText, (UINT32)wcslen(g_infoText),
            textFormat, &shadowRect, (ID2D1Brush *)shadowBrush);
        D2DDrawText((DCompUnknown *)target, g_infoText, (UINT32)wcslen(g_infoText),
            textFormat, &textRect, (ID2D1Brush *)textBrush);
        hr = D2DEndDraw((DCompUnknown *)target);
    }
    if (textFormat) DCompRelease((DCompUnknown *)textFormat);
    if (textBrush) DCompRelease((DCompUnknown *)textBrush);
    if (shadowBrush) DCompRelease((DCompUnknown *)shadowBrush);
    if (target) DCompRelease((DCompUnknown *)target);
    if (surface) IDXGISurface_Release(surface);
    if (drawingStarted) {
        endHr = DCompSurfaceEndDraw(g_infoSurface);
        if (SUCCEEDED(hr)) hr = endHr;
    }
    if (SUCCEEDED(hr)) hr = DCompCommit(g_dcompDevice);
    return hr;
}

static void PlayAt(UINT index) {
    WCHAR uri[MAX_PATH * 3];
    DWORD uriChars = (DWORD)_countof(uri);
    HRESULT hr;
    if (!g_engine || index >= g_fileCount) return;
    KillTimer(g_main, TIMER_PREVIEW);
    g_playWhenVisualReady = FALSE;
    g_visualPlaybackReady = FALSE;
    g_holdOldSurfaceUntilFirstFrame = g_dcompReady && g_dcompSurface != NULL;
    g_heldSourceStarted = FALSE;
    g_mediaMetadataAvailable = FALSE;
    g_surfaceMetadataPending = FALSE;
    g_surfaceUpdateAgain = FALSE;
    g_surfaceUpdateResult = S_OK;
    ++g_surfaceGeneration;
    if (g_current != (UINT)-1) {
        IMFMediaEngine_Pause(g_engine);
        if (!g_holdOldSurfaceUntilFirstFrame && FAILED(DetachDCompVideoSurface()))
            SetStatus(L"旧视频画面尚未释放，将在新画面就绪后替换");
    }
    g_current = index;
    g_videoAspect = 0.0;
    if (g_list) SendMessageW(g_list, LB_SETCURSEL, index, 0);
    if (FAILED(UrlCreateFromPathW(g_files[index], uri, &uriChars, 0))) {
        g_holdOldSurfaceUntilFirstFrame = FALSE;
        DetachDCompVideoSurface();
        SetStatus(L"无法打开此文件路径");
        return;
    }
    IMFMediaEngine_SetVolume(g_engine, g_muted ? 0.0 : g_volume);
    hr = IMFMediaEngine_SetSource(g_engine, uri);
    if (SUCCEEDED(hr) && g_dcompReady) {
        g_playWhenVisualReady = TRUE;
        g_visualPlaybackReady = FALSE;
    } else if (SUCCEEDED(hr)) hr = IMFMediaEngine_Play(g_engine);
    if (FAILED(hr)) {
        g_holdOldSurfaceUntilFirstFrame = FALSE;
        DetachDCompVideoSurface();
        SetStatus(L"播放失败：请检查文件编码或系统解码器");
        return;
    }
    ArmPreviewTimer();
    {
        WCHAR msg[MAX_PATH + 80];
        if (g_previewSeconds > 0)
            _snwprintf_s(msg, _countof(msg), _TRUNCATE, L"%s%u 秒试播 ·\r\n%s", g_randomMode ? L"随机 · " : L"", g_previewSeconds, PathFindFileNameW(g_files[index]));
        else
            _snwprintf_s(msg, _countof(msg), _TRUNCATE, L"%s连续播放 ·\r\n%s", g_randomMode ? L"随机 · " : L"", PathFindFileNameW(g_files[index]));
        SetStatus(msg);
    }
}

static void NextVideo(void) {
    if (!g_fileCount) return;
    if (g_randomMode && g_fileCount > 1) {
        UINT next = (UINT)(rand() % (g_fileCount - 1));
        if (g_current != (UINT)-1 && next >= g_current) ++next;
        PlayAt(next);
    } else {
        PlayAt(g_current == (UINT)-1 ? 0 : (g_current + 1) % g_fileCount);
    }
}

static void ToggleRandomMode(void) {
    g_randomMode = !g_randomMode;
    if (g_randomMode) {
        if (g_fileCount > 1) NextVideo();
        else SetStatus(L"随机播放已开启");
    } else {
        SetStatus(L"顺序播放已开启");
    }
}

static BOOL SelectAndPlay(const WCHAR *selected) {
    WCHAR directory[MAX_PATH];
    UINT i;
    if (!selected || !selected[0]) return FALSE;
    wcscpy_s(directory, MAX_PATH, selected);
    PathRemoveFileSpecW(directory);
    RefreshPlaylist(directory);
    for (i = 0; i < g_fileCount; ++i) {
        if (_wcsicmp(g_files[i], selected) == 0) {
            PlayAt(i);
            return TRUE;
        }
    }
    SetStatus(L"所选视频未能加入播放列表");
    return FALSE;
}

static void OpenFileSelection(void) {
    OPENFILENAMEW ofn = { 0 };
    WCHAR selected[MAX_PATH] = L"";
    ofn.lStructSize = sizeof(ofn);
    ofn.hwndOwner = g_main;
    ofn.lpstrFilter = L"MP4 视频 (*.mp4)\0*.mp4\0所有文件 (*.*)\0*.*\0\0";
    ofn.lpstrFile = selected;
    ofn.nMaxFile = _countof(selected);
    ofn.lpstrInitialDir = g_playlistDir[0] ? g_playlistDir : NULL;
    ofn.lpstrTitle = L"选择 MP4 视频";
    ofn.Flags = OFN_FILEMUSTEXIST | OFN_PATHMUSTEXIST | OFN_NOCHANGEDIR;
    if (!GetOpenFileNameW(&ofn)) return;
    SelectAndPlay(selected);
}

static void PreviousVideo(void) {
    if (!g_fileCount) return;
    PlayAt(g_current == (UINT)-1 || g_current == 0 ? g_fileCount - 1 : g_current - 1);
}

static void SeekBy(double delta) {
    double now, duration;
    if (!g_engine) return;
    now = IMFMediaEngine_GetCurrentTime(g_engine);
    duration = IMFMediaEngine_GetDuration(g_engine);
    if (now < 0) now = 0;
    now += delta;
    if (duration > 0 && now > duration) now = duration;
    if (now < 0) now = 0;
    IMFMediaEngine_SetCurrentTime(g_engine, now);
}

static void AdjustVolume(double deltaPercent) {
    WCHAR msg[64];
    g_volume += deltaPercent / 100.0;
    if (g_volume < 0.0) g_volume = 0.0;
    if (g_volume > 1.0) g_volume = 1.0;
    g_muted = FALSE;
    if (g_engine) IMFMediaEngine_SetVolume(g_engine, g_volume);
    _snwprintf_s(msg, _countof(msg), _TRUNCATE, L"音量 %.1f%%", g_volume * 100.0);
    SetStatus(msg);
}

static LRESULT CALLBACK VideoWindowProc(HWND hwnd, UINT message, WPARAM wParam, LPARAM lParam) {
    if (message == WM_CTLCOLORSTATIC && (HWND)lParam == g_infoPanel) {
        SetTextColor((HDC)wParam, RGB(245, 245, 245));
        SetBkColor((HDC)wParam, RGB(18, 18, 18));
        return (LRESULT)g_infoBrush;
    }
    return CallWindowProcW(g_videoOriginalProc, hwnd, message, wParam, lParam);
}

static void DeleteSelectedVideo(void) {
    LRESULT selection = g_list ? SendMessageW(g_list, LB_GETCURSEL, 0, 0) : LB_ERR;
    UINT target = selection != LB_ERR ? (UINT)selection : g_current;
    WCHAR path[MAX_PATH], name[MAX_PATH];
    BOOL wasCurrent;
    if (target >= g_fileCount) return;
    wcscpy_s(path, MAX_PATH, g_files[target]);
    wcscpy_s(name, MAX_PATH, PathFindFileNameW(path));
    wasCurrent = target == g_current;
    if (wasCurrent && g_engine) {
        KillTimer(g_main, TIMER_PREVIEW);
        IMFMediaEngine_Pause(g_engine);
        g_holdOldSurfaceUntilFirstFrame = FALSE;
        DetachDCompVideoSurface();
        IMFMediaEngine_SetSource(g_engine, L"");
    }
    if (!DeleteFileW(path)) {
        SetStatus(L"删除失败：文件可能正被其他程序占用");
        return;
    }
    if (wasCurrent) g_current = (UINT)-1;
    else if (target < g_current) --g_current;
    RefreshPlaylist(g_playlistDir);
    if (wasCurrent && g_fileCount) {
        UINT next = target < g_fileCount ? target : g_fileCount - 1;
        PlayAt(next);
    } else {
        SetStatus(L"视频已删除；当前目录已没有 MP4 文件");
    }
    if (!wasCurrent && g_fileCount) {
        WCHAR msg[MAX_PATH + 32];
        _snwprintf_s(msg, _countof(msg), _TRUNCATE, L"已删除：%s", name);
        SetStatus(msg);
    }
}

static LRESULT CALLBACK WindowProc(HWND hwnd, UINT message, WPARAM wParam, LPARAM lParam) {
    switch (message) {
    case WM_CTLCOLORLISTBOX:
        if ((HWND)lParam == g_list) {
            SetTextColor((HDC)wParam, RGB(240, 240, 240));
            SetBkColor((HDC)wParam, RGB(0, 0, 0));
            return (LRESULT)(g_listBrush ? g_listBrush : GetStockObject(BLACK_BRUSH));
        }
        break;
    case WM_CTLCOLORSTATIC:
        if ((HWND)lParam == g_status) {
            SetTextColor((HDC)wParam, RGB(240, 240, 240));
            SetBkColor((HDC)wParam, RGB(0, 0, 0));
            return (LRESULT)(g_listBrush ? g_listBrush : GetStockObject(BLACK_BRUSH));
        }
        break;
    case WM_CREATE:
        g_main = hwnd;
        g_listBrush = CreateSolidBrush(RGB(0, 0, 0));
        g_video = CreateWindowExW(0, L"STATIC", L"", WS_CHILD | WS_VISIBLE | SS_BLACKRECT,
            0, 0, 1, 1, hwnd, (HMENU)100, GetModuleHandleW(NULL), NULL);
        if (g_video) g_videoOriginalProc = (WNDPROC)SetWindowLongPtrW(g_video, GWLP_WNDPROC, (LONG_PTR)VideoWindowProc);
        g_playlistPanel = CreateWindowExW(0, L"STATIC", L"", WS_CHILD | SS_BLACKRECT,
            0, 0, 1, 1, hwnd, (HMENU)104, GetModuleHandleW(NULL), NULL);
        g_list = CreateWindowExW(0, L"LISTBOX", NULL,
            WS_CHILD | WS_VSCROLL | LBS_NOTIFY | LBS_NOINTEGRALHEIGHT | LBS_HASSTRINGS,
            0, 8, 280, 300, hwnd, (HMENU)101, GetModuleHandleW(NULL), NULL);
        g_status = CreateWindowExW(0, L"STATIC", L"", WS_CHILD | SS_LEFT | SS_NOPREFIX,
            0, 1, 280, 24, hwnd, (HMENU)102, GetModuleHandleW(NULL), NULL);
        RefreshPlaylist(NULL);
        return 0;
    case WM_SIZE:
        LayoutChildren();
        if (g_dcompReady && g_mediaMetadataAvailable) ScheduleDCompRefresh();
        return 0;
    case WM_GETMINMAXINFO: {
        MINMAXINFO *mmi = (MINMAXINFO *)lParam;
        if (!g_fullscreen && g_videoAspect > 0.0) {
            RECT minimum = { 0, 0, 480 + (g_playlistVisible ? 300 : 0),
                max(180, (int)(480 / g_videoAspect + 0.5)) };
            AdjustWindowRectEx(&minimum, (DWORD)GetWindowLongPtrW(hwnd, GWL_STYLE), FALSE,
                (DWORD)GetWindowLongPtrW(hwnd, GWL_EXSTYLE));
            mmi->ptMinTrackSize.x = minimum.right - minimum.left;
            mmi->ptMinTrackSize.y = minimum.bottom - minimum.top;
        } else {
            mmi->ptMinTrackSize.x = 640;
            mmi->ptMinTrackSize.y = 360;
        }
        return 0;
    }
    case WM_SIZING:
        if (!g_fullscreen && g_videoAspect > 0.0) {
            RECT *bounds = (RECT *)lParam;
            RECT currentWindow, currentClient;
            if (GetWindowRect(hwnd, &currentWindow) && GetClientRect(hwnd, &currentClient)) {
                int nonClientWidth = currentWindow.right - currentWindow.left - currentClient.right;
                int nonClientHeight = currentWindow.bottom - currentWindow.top - currentClient.bottom;
                int panelWidth = g_playlistVisible ? 300 : 0;
                int leftEdge = (wParam == WMSZ_LEFT || wParam == WMSZ_TOPLEFT || wParam == WMSZ_BOTTOMLEFT);
                int topEdge = (wParam == WMSZ_TOP || wParam == WMSZ_TOPLEFT || wParam == WMSZ_TOPRIGHT);
                int heightDriven = (wParam == WMSZ_TOP || wParam == WMSZ_BOTTOM);
                int outerWidth = bounds->right - bounds->left;
                int outerHeight = bounds->bottom - bounds->top;
                int videoWidth, videoHeight, adjustedWidth, adjustedHeight;
                if (heightDriven) {
                    videoHeight = max(180, outerHeight - nonClientHeight);
                    videoWidth = max(320, (int)(videoHeight * g_videoAspect + 0.5));
                } else {
                    videoWidth = max(320, outerWidth - nonClientWidth - panelWidth);
                    videoHeight = max(180, (int)(videoWidth / g_videoAspect + 0.5));
                }
                adjustedWidth = videoWidth + panelWidth + nonClientWidth;
                adjustedHeight = videoHeight + nonClientHeight;
                if (leftEdge) bounds->left = bounds->right - adjustedWidth;
                else bounds->right = bounds->left + adjustedWidth;
                if (topEdge) bounds->top = bounds->bottom - adjustedHeight;
                else bounds->bottom = bounds->top + adjustedHeight;
            }
            return TRUE;
        }
        break;
    case WM_COMMAND:
        if (LOWORD(wParam) == 101 && HIWORD(wParam) == LBN_DBLCLK) {
            LRESULT sel = SendMessageW(g_list, LB_GETCURSEL, 0, 0);
            if (sel != LB_ERR) PlayAt((UINT)sel);
        }
        return 0;
    case WM_TIMER:
        if (wParam == TIMER_FULLSCREEN_COOLDOWN) {
            KillTimer(hwnd, TIMER_FULLSCREEN_COOLDOWN);
            g_fullscreenCooldownActive = FALSE;
            if (g_fullscreenRequestPending && g_fullscreen != g_requestedFullscreen) {
                g_fullscreenRequestPending = FALSE;
                ToggleFullscreen();
                g_requestedFullscreen = g_fullscreen;
                g_fullscreenCooldownActive = TRUE;
                if (!SetTimer(hwnd, TIMER_FULLSCREEN_COOLDOWN, FULLSCREEN_COOLDOWN_MS, NULL))
                    g_fullscreenCooldownActive = FALSE;
            } else {
                g_fullscreenRequestPending = FALSE;
                g_requestedFullscreen = g_fullscreen;
            }
            return 0;
        }
        if (wParam == TIMER_SMOKE_FULLSCREEN) {
            KillTimer(hwnd, TIMER_SMOKE_FULLSCREEN);
            if (g_smokePhase == 3) {
                if (!g_fullscreen || g_smokeExitCode) {
                    if (!g_smokeExitCode) g_smokeExitCode = 43;
                    DestroyWindow(hwnd);
                    return 0;
                }
                g_smokePhase = 4;
                for (UINT i = 0; i < 15; ++i) QueueFullscreenToggle();
                SetTimer(hwnd, TIMER_SMOKE_FULLSCREEN, 1000, NULL);
            } else if (g_smokePhase == 4) {
                if (g_fullscreen || g_fullscreenRequestPending) {
                    if (!g_smokeExitCode) g_smokeExitCode = 44;
                }
                KillTimer(hwnd, TIMER_SMOKE);
                KillTimer(hwnd, TIMER_SMOKE_SWITCH);
                DestroyWindow(hwnd);
            }
            return 0;
        }
        if (wParam == TIMER_SMOKE) {
            KillTimer(hwnd, TIMER_SMOKE);
            g_smokeExitCode = 34;
            DestroyWindow(hwnd);
            return 0;
        }
        if (wParam == TIMER_SMOKE_SWITCH) {
            KillTimer(hwnd, TIMER_SMOKE_SWITCH);
            if (g_smokePhase == 1 && g_current != (UINT)-1) {
                UINT current = g_fileCount > 1 ? (g_current + 1) % g_fileCount : g_current;
                g_smokePhase = 2;
                PlayAt(current);
                if (!g_playWhenVisualReady) {
                    g_smokeExitCode = 35;
                    DestroyWindow(hwnd);
                }
            }
            return 0;
        }
        if (wParam == TIMER_PREVIEW) {
            KillTimer(hwnd, TIMER_PREVIEW);
            NextVideo();
        }
        return 0;
    case WM_APP_MEDIA_EVENT:
        if (wParam == MF_MEDIA_ENGINE_EVENT_ENDED) {
            if (g_headlessSmokeTest) return 0;
            KillTimer(hwnd, TIMER_PREVIEW);
            NextVideo();
        }
        else if (wParam == MF_MEDIA_ENGINE_EVENT_ERROR) {
            if (g_holdOldSurfaceUntilFirstFrame) {
                g_holdOldSurfaceUntilFirstFrame = FALSE;
                DetachDCompVideoSurface();
            }
            SetStatus(L"视频解码失败或格式不受支持");
            if (g_headlessSmokeTest) { g_smokeExitCode = 33; DestroyWindow(hwnd); }
        }
        else if (wParam == MF_MEDIA_ENGINE_EVENT_LOADEDMETADATA) {
            if (IMFMediaEngine_GetReadyState(g_engine) < MF_MEDIA_ENGINE_READY_HAVE_METADATA) return 0;
            g_mediaMetadataAvailable = TRUE;
            if (g_dcompReady && g_holdOldSurfaceUntilFirstFrame) {
                /* Start after the metadata notification has fully unwound. */
                if (!g_heldSourceStarted)
                    PostMessageW(hwnd, WM_APP_START_HELD_SOURCE, 0, 0);
                return 0;
            }
            if (g_dcompReady && lParam == 0) {
                RequestDCompVideoSurfaceUpdate(TRUE);
                return 0;
            }
            HRESULT videoHr = g_dcompReady ? g_surfaceUpdateResult : S_OK;
            if (FAILED(videoHr)) {
                WCHAR errorText[96];
                _snwprintf_s(errorText, _countof(errorText), _TRUNCATE, L"视频合成初始化失败：0x%08lX", (unsigned long)videoHr);
                SetStatus(errorText);
            }
            if (!g_fullscreen && g_videoAspect > 0.0) {
                RECT rc;
                if (GetClientRect(g_main, &rc)) {
                    int width = rc.right - rc.left;
                    int panelWidth = g_playlistVisible ? PlaylistPanelWidth(width) : 0;
                    FitWindowToVideoAspect(max(0, width - panelWidth), panelWidth);
                }
            }
            if (g_headlessSmokeTest) {
                g_playWhenVisualReady = FALSE;
                if (FAILED(videoHr)) g_smokeExitCode = 31;
                else if (g_smokePhase == 0) {
                    double initialVolume = IMFMediaEngine_GetVolume(g_engine);
                    if (initialVolume > 0.000001) {
                        g_smokeExitCode = 37;
                        DestroyWindow(hwnd);
                        return 0;
                    }
                    if (FAILED(IMFMediaEngine_Play(g_engine))) {
                        g_smokeExitCode = 36;
                        DestroyWindow(hwnd);
                        return 0;
                    }
                    g_smokePhase = 1;
                    SetTimer(hwnd, TIMER_SMOKE_SWITCH, 700, NULL);
                    return 0;
                } else if (g_smokePhase == 2) {
                    g_smokePhase = 3;
                    for (UINT i = 0; i < 17; ++i) QueueFullscreenToggle();
                    SetTimer(hwnd, TIMER_SMOKE_FULLSCREEN, 1000, NULL);
                    return 0;
                }
                if (g_smokePhase != 3 && g_smokeExitCode == 0) return 0;
                KillTimer(hwnd, TIMER_SMOKE);
                KillTimer(hwnd, TIMER_SMOKE_SWITCH);
                DestroyWindow(hwnd);
                return 0;
            }
            if (SUCCEEDED(videoHr) && g_playWhenVisualReady) {
                    g_playWhenVisualReady = FALSE;
                    if (FAILED(IMFMediaEngine_Play(g_engine))) SetStatus(L"视频开始播放失败");
            }
            if (g_infoVisible) UpdateMediaInfo();
        } else if (wParam == MF_MEDIA_ENGINE_EVENT_FIRSTFRAMEREADY &&
                   g_holdOldSurfaceUntilFirstFrame && g_mediaMetadataAvailable) {
            g_holdOldSurfaceUntilFirstFrame = FALSE;
            RequestDCompVideoSurfaceUpdate(TRUE);
        } else if (g_infoVisible && wParam == MF_MEDIA_ENGINE_EVENT_LOADEDDATA) UpdateMediaInfo();
        return 0;
    case WM_APP_START_HELD_SOURCE:
        if (g_holdOldSurfaceUntilFirstFrame && !g_heldSourceStarted) {
            g_heldSourceStarted = TRUE;
            g_playWhenVisualReady = FALSE;
            if (FAILED(IMFMediaEngine_Play(g_engine))) {
                g_holdOldSurfaceUntilFirstFrame = FALSE;
                DetachDCompVideoSurface();
                SetStatus(L"新视频启动失败");
                if (g_headlessSmokeTest) {
                    g_smokeExitCode = 36;
                    DestroyWindow(hwnd);
                }
            }
        }
        return 0;
    case WM_APP_SURFACE_READY: {
        SurfaceUpdateRequest *request = (SurfaceUpdateRequest *)lParam;
        BOOL metadataPending;
        HRESULT updateHr;
        if (!request) return 0;
        g_surfaceUpdateInFlight = FALSE;
        updateHr = request->hr;
        if (SUCCEEDED(updateHr) && request->generation == g_surfaceGeneration && !g_surfaceUpdateAgain) {
            if (request->aspectWidth && request->aspectHeight)
                g_videoAspect = (double)request->aspectWidth / (double)request->aspectHeight;
            updateHr = ApplyDCompVideoSurface(request->swapchain);
        }
        SurfaceRequest_Release((IUnknown *)request);
        if (g_surfaceUpdateAgain) {
            g_surfaceUpdateAgain = FALSE;
            RequestDCompVideoSurfaceUpdate(FALSE);
            return 0;
        }
        g_surfaceUpdateResult = updateHr;
        if (FAILED(updateHr)) {
            SetStatus(L"切换显示模式后无法更新视频表面");
            if (g_headlessSmokeTest && !g_smokeExitCode) g_smokeExitCode = 32;
            DCompCommit(g_dcompDevice);
        }
        metadataPending = g_surfaceMetadataPending;
        g_surfaceMetadataPending = FALSE;
        if (metadataPending) PostMessageW(hwnd, WM_APP_MEDIA_EVENT, MF_MEDIA_ENGINE_EVENT_LOADEDMETADATA, 1);
        return 0;
    }
    case WM_APP_DCOMP_REFRESH:
        g_dcompRefreshScheduled = FALSE;
        if (g_infoVisual) DCompSetOffset(g_infoVisual, (float)(g_fullscreen ? 28 : 24), 28.0f);
        if (g_dcompReady && g_mediaMetadataAvailable) RequestDCompVideoSurfaceUpdate(FALSE);
        return 0;
    case WM_DESTROY:
        KillTimer(hwnd, TIMER_PREVIEW);
        KillTimer(hwnd, TIMER_SMOKE);
        KillTimer(hwnd, TIMER_SMOKE_SWITCH);
        KillTimer(hwnd, TIMER_FULLSCREEN_COOLDOWN);
        KillTimer(hwnd, TIMER_SMOKE_FULLSCREEN);
        g_fullscreenRequestPending = FALSE;
        g_fullscreenCooldownActive = FALSE;
        g_dcompRefreshScheduled = FALSE;
        if (g_infoPanel) { DestroyWindow(g_infoPanel); g_infoPanel = NULL; }
        if (g_engine) {
            IMFMediaEngine_Shutdown(g_engine);
            IMFMediaEngine_Release(g_engine);
            g_engine = NULL;
        }
        if (g_dcompTarget) DCompSetRoot(g_dcompTarget, NULL);
        if (g_dcompSurface) { IUnknown_Release(g_dcompSurface); g_dcompSurface = NULL; }
        DCompRelease(g_infoSurface);
        DCompRelease(g_infoVisual);
        DCompRelease(g_mediaVisual);
        DCompRelease(g_dcompRoot);
        DCompRelease(g_dcompTarget);
        DCompRelease(g_dcompDevice);
        DCompRelease((DCompUnknown *)g_d2dFactory); g_d2dFactory = NULL;
        DCompRelease((DCompUnknown *)g_writeFactory); g_writeFactory = NULL;
        if (g_notify) { IMFMediaEngineNotify_Release(g_notify); g_notify = NULL; }
        if (g_dxgiManager) IMFDXGIDeviceManager_Release(g_dxgiManager);
        if (g_d3dContext) ID3D11DeviceContext_Release(g_d3dContext);
        if (g_d3dDevice) ID3D11Device_Release(g_d3dDevice);
        if (g_infoBrush) DeleteObject(g_infoBrush);
        if (g_listBrush) DeleteObject(g_listBrush);
        MFShutdown();
        CoUninitialize();
        PostQuitMessage(g_smokeExitCode);
        return 0;
    }
    return DefWindowProcW(hwnd, message, wParam, lParam);
}

int WINAPI wWinMain(HINSTANCE instance, HINSTANCE previous, PWSTR commandLine, int showCommand) {
    WNDCLASSEXW wc = { 0 };
    HWND hwnd;
    MSG msg;
    HRESULT hr;
    (void)previous; (void)showCommand;
    g_headlessSmokeTest = commandLine && wcsstr(commandLine, L"--smoke-test") != NULL;
    g_headlessSmokeSelect = commandLine && wcsstr(commandLine, L"--smoke-select") != NULL;
    hr = CoInitializeEx(NULL, COINIT_MULTITHREADED);
    if (FAILED(hr)) return 1;
    hr = MFStartup(MF_VERSION, MFSTARTUP_FULL);
    if (FAILED(hr)) { CoUninitialize(); return 2; }
    srand((unsigned int)(GetTickCount() ^ GetCurrentProcessId()));

    wc.cbSize = sizeof(wc);
    wc.style = CS_HREDRAW | CS_VREDRAW;
    wc.lpfnWndProc = WindowProc;
    wc.hInstance = instance;
    wc.hCursor = LoadCursorW(NULL, IDC_ARROW);
    wc.hbrBackground = (HBRUSH)GetStockObject(BLACK_BRUSH);
    wc.lpszClassName = L"MinimalMp4PlayerWindow";
    if (!RegisterClassExW(&wc)) { MFShutdown(); CoUninitialize(); return 3; }

    hwnd = CreateWindowExW(WS_EX_WINDOWEDGE, wc.lpszClassName, APP_NAME, WS_OVERLAPPEDWINDOW,
        CW_USEDEFAULT, CW_USEDEFAULT, 1000, 650, NULL, NULL, instance, NULL);
    if (!hwnd) { MFShutdown(); CoUninitialize(); return 4; }
    ConfigureWindowChrome(hwnd);
    hr = CreateMediaEngine(g_video);
    if (FAILED(hr)) {
        if (!g_headlessSmokeTest) {
            WCHAR errorText[192];
            _snwprintf_s(errorText, _countof(errorText), _TRUNCATE,
                L"无法初始化 Media Foundation / D3D11 硬件播放。\r\nHRESULT：0x%08lX\r\nDirectComposition：%s",
                (unsigned long)hr, g_dcompReady ? L"已启用" : L"不可用（使用 HWND 回退）");
            MessageBoxW(hwnd, errorText, APP_NAME, MB_ICONERROR | MB_OK);
        }
        DestroyWindow(hwnd);
        return 5;
    }
    if (g_headlessSmokeTest) {
        if (!g_dcompReady) {
            g_smokeExitCode = 40;
            DestroyWindow(hwnd);
            return g_smokeExitCode;
        }
        if (!g_fileCount) {
            g_smokeExitCode = 41;
            DestroyWindow(hwnd);
            return g_smokeExitCode;
        }
        if (g_headlessSmokeSelect) {
            WCHAR selected[MAX_PATH];
            wcscpy_s(selected, MAX_PATH, g_files[0]);
            if (!SelectAndPlay(selected) || g_current != 0) {
                g_smokeExitCode = 42;
                DestroyWindow(hwnd);
                return g_smokeExitCode;
            }
        }
        if (g_fileCount) {
            PlayAt(0);
            SetTimer(hwnd, TIMER_SMOKE, 15000, NULL);
        } else {
            DestroyWindow(hwnd);
            return 0;
        }
    } else if (!g_dcompReady) {
        g_infoPanel = CreateWindowExW(0, L"STATIC", L"",
            WS_CHILD | SS_LEFT | SS_NOPREFIX,
            28, 28, 580, 132, g_video, (HMENU)103, GetModuleHandleW(NULL), NULL);
        g_infoBrush = CreateSolidBrush(RGB(18, 18, 18));
    }
    if (!g_headlessSmokeTest && g_fileCount) {
        PlayAt(0);
        ToggleFullscreen();
    } else if (!g_headlessSmokeTest) {
        ShowWindow(hwnd, SW_SHOWMAXIMIZED);
        UpdateWindow(hwnd);
        SetStatus(L"当前工作目录没有 MP4，请选择一个视频");
        OpenFileSelection();
        if (g_current != (UINT)-1) ToggleFullscreen();
    }
    while (GetMessageW(&msg, NULL, 0, 0) > 0) {
        if ((msg.message == WM_KEYDOWN || msg.message == WM_SYSKEYDOWN) &&
            (msg.hwnd == g_main || IsChild(g_main, msg.hwnd))) {
            switch (msg.wParam) {
            case VK_ESCAPE: DestroyWindow(g_main); continue;
            case 'F':
            case VK_RETURN:
                if ((msg.lParam & 0x40000000L) == 0) QueueFullscreenToggle();
                continue;
            case 'L':
                if (GetKeyState(VK_CONTROL) & 0x8000) OpenFileSelection();
                else TogglePlaylist();
                continue;
            case 'R': ToggleRandomMode(); continue;
            case VK_TAB: ToggleMediaInfo(); continue;
            case VK_SPACE: NextVideo(); continue;
            case '0': case VK_NUMPAD0: SetPreviewMode(0); continue;
            case '1': case VK_NUMPAD1: SetPreviewMode(10); continue;
            case '2': case VK_NUMPAD2: SetPreviewMode(20); continue;
            case '3': case VK_NUMPAD3: SetPreviewMode(30); continue;
            case '9': case VK_NUMPAD9: SetPreviewMode(5); continue;
            case VK_LEFT: SeekBy(-SEEK_SECONDS); continue;
            case VK_RIGHT: SeekBy(SEEK_SECONDS); continue;
            case VK_UP: AdjustVolume(2.5); continue;
            case VK_DOWN: AdjustVolume(-2.5); continue;
            case VK_DELETE:
                if (GetKeyState(VK_SHIFT) & 0x8000) DeleteSelectedVideo();
                continue;
            case VK_OEM_4: PreviousVideo(); continue;
            case VK_OEM_6: NextVideo(); continue;
            }
        }
        if (msg.message == WM_CHAR && (msg.hwnd == g_main || IsChild(g_main, msg.hwnd))) {
            if (msg.wParam == L'[') { PreviousVideo(); continue; }
            if (msg.wParam == L']') { NextVideo(); continue; }
        }
        TranslateMessage(&msg);
        DispatchMessageW(&msg);
    }
    return (int)msg.wParam;
}
