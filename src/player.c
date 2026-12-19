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
#include <d3d10.h>
#include <dxgi.h>
#include <dxgi1_2.h>
#include <dwmapi.h>
#include <shellapi.h>
#include <stdio.h>
#include <stdlib.h>
#include <wchar.h>
#include "app_resource.h"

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
#pragma comment(lib, "advapi32.lib")
#pragma comment(lib, "shell32.lib")

typedef struct DCompUnknown { const void **lpVtbl; } DCompUnknown;
static const GUID IID_IDCompositionDeviceLocal = { 0xc37ea93a, 0xe7aa, 0x450d, { 0xb1, 0x6f, 0x97, 0x46, 0xcb, 0x04, 0x07, 0xf3 } };
static const GUID IID_IDXGIDeviceLocal = { 0x54ec77fa, 0x1377, 0x44e6, { 0x8c, 0x32, 0x88, 0xfd, 0x5f, 0x44, 0xc8, 0x4c } };
static const GUID IID_ID3D10MultithreadLocal = { 0x9b7e4e00, 0x342c, 0x4106, { 0xa1, 0x9f, 0x4f, 0x27, 0x04, 0xf6, 0x89, 0xf0 } };
static const GUID IID_IDXGISurfaceLocal = { 0xcafcb56c, 0x6ac3, 0x4889, { 0xbf, 0x47, 0x9e, 0x23, 0xbb, 0xd2, 0x60, 0xec } };
static const GUID IID_IDXGISurface1Local = { 0x4ae63092, 0x6327, 0x4c1b, { 0x80, 0xae, 0xbf, 0xe1, 0x2e, 0xa3, 0x2b, 0x86 } };
static const GUID IID_IDWriteFactoryLocal = { 0xb859ee5a, 0xd838, 0x4b5b, { 0xa2, 0xe8, 0x1a, 0xdc, 0x7d, 0x93, 0xdb, 0x48 } };
extern HRESULT WINAPI DCompositionCreateDevice(IDXGIDevice *dxgiDevice, REFIID iid, void **device);
extern HRESULT WINAPI DWriteCreateFactory(UINT32 factoryType, REFIID iid, IUnknown **factory);
extern void WINAPI SHChangeNotify(LONG eventId, UINT flags, LPCVOID item1, LPCVOID item2);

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
static void D2DFillRect(DCompUnknown *target, const D2D1_RECT_F *rect, ID2D1Brush *brush) {
    typedef void (STDMETHODCALLTYPE *Fn)(ID2D1RenderTarget *, const D2D1_RECT_F *, ID2D1Brush *);
    /* ID2D1RenderTarget::FillRectangle is vtable slot 16 (IUnknown is 0-2). */
    ((Fn)target->lpVtbl[17])((ID2D1RenderTarget *)target, rect, brush);
}
static void D2DFillEllipse(DCompUnknown *target, const D2D1_ELLIPSE *ellipse, ID2D1Brush *brush) {
    typedef void (STDMETHODCALLTYPE *Fn)(ID2D1RenderTarget *, const D2D1_ELLIPSE *, ID2D1Brush *);
    ((Fn)target->lpVtbl[21])((ID2D1RenderTarget *)target, ellipse, brush);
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
static HRESULT DCompSetTransform(DCompUnknown *visual, const D2D1_MATRIX_3X2_F *matrix) {
    typedef HRESULT (STDMETHODCALLTYPE *Fn)(DCompUnknown *, const D2D1_MATRIX_3X2_F *);
    return ((Fn)visual->lpVtbl[8])(visual, matrix);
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
#define TIMER_SMOKE_FULLSCREEN 6
#define TIMER_CONTROLS 7
#define CONTROL_SURFACE_WIDTH 4096
#define IDM_ASSOCIATE_VIDEO_FORMATS 4001
#define SHCNE_ASSOCCHANGED 0x08000000L
#define SHCNF_IDLIST 0x0000
#define SEEK_SECONDS 10.0
#define WM_APP_MEDIA_EVENT (WM_APP + 1)
#define WM_APP_DCOMP_REFRESH (WM_APP + 3)
#define WM_APP_START_HELD_SOURCE (WM_APP + 4)

typedef struct NotifyObject {
    IMFMediaEngineNotify iface;
    LONG refs;
    HWND hwnd;
} NotifyObject;

static HWND g_main, g_video, g_playlistPanel, g_list, g_status, g_infoPanel;
static BOOL g_controlsVisible = FALSE, g_draggingSeek = FALSE;
static BOOL g_draggingVolume = FALSE, g_overlayVisualVisible = FALSE;
static BOOL g_controlVisualVisible = FALSE;
static BOOL g_controlsFromKeyboard = FALSE;
static double g_seekPreview = 0.0;
static ULONGLONG g_lastControlInput = 0;
static WNDPROC g_videoOriginalProc, g_listOriginalProc;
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
static DCompUnknown *g_infoVisual, *g_infoSurface, *g_controlVisual, *g_controlSurface;
static BOOL g_dcompReady, g_windowlessEnabled, g_visualPlaybackReady, g_playWhenVisualReady;
static BOOL g_holdOldSurfaceUntilFirstFrame;
static BOOL g_heldSourceStarted;
static WCHAR g_files[MAX_FILES][MAX_PATH];
static WCHAR g_playlistDir[MAX_PATH];
static UINT g_fileCount, g_current = (UINT)-1;
static UINT g_previewSeconds = 0;
static BOOL g_fullscreen = FALSE, g_muted = FALSE, g_randomMode = FALSE;
static BOOL g_playbackAwake = FALSE;
static BOOL g_fullscreenTransition = FALSE;
static BOOL g_dcompRefreshScheduled = FALSE;
static BOOL g_mediaMetadataAvailable = FALSE;
static HRESULT g_surfaceUpdateResult = S_OK;
static BOOL g_playlistVisible = FALSE;
static BOOL g_headlessSmokeTest = FALSE;
static BOOL g_headlessSmokeSelect = FALSE;
static BOOL g_headlessSmokeAssociation = FALSE;
static WCHAR g_associatedFile[MAX_PATH];
static int g_smokeExitCode = 0;
static int g_smokePhase = 0;
static BOOL g_infoVisible = FALSE;
static WCHAR g_infoText[MAX_PATH + 320];
static double g_videoAspect = 0.0;
static LONG_PTR g_windowStyle;
static LONG_PTR g_windowExStyle;
static WINDOWPLACEMENT g_placement = { sizeof(WINDOWPLACEMENT) };
static double g_volume = 0.0;
static UINT g_videoRotation = 0;
static HRESULT DrawInfoOverlay(void);
static HRESULT SetInfoOverlayVisible(BOOL visible);
static void ArmPreviewTimer(void);
static void SetStatus(const WCHAR *message);

static void SetPlaybackAwake(BOOL awake) {
    if (g_playbackAwake == awake) return;
    if (SetThreadExecutionState(ES_CONTINUOUS | (awake ? ES_SYSTEM_REQUIRED | ES_DISPLAY_REQUIRED : 0)))
        g_playbackAwake = awake;
}

static void TogglePlayback(void) {
    if (!g_engine || g_current == (UINT)-1 || !g_mediaMetadataAvailable) return;
    if (IMFMediaEngine_IsPaused(g_engine)) {
        if (SUCCEEDED(IMFMediaEngine_Play(g_engine))) {
            ArmPreviewTimer();
            SetStatus(L"继续播放");
        }
    } else if (SUCCEEDED(IMFMediaEngine_Pause(g_engine))) {
        KillTimer(g_main, TIMER_PREVIEW);
        SetPlaybackAwake(FALSE);
        SetStatus(L"已暂停");
    }
}
static HRESULT DrawPlaybackControls(void);
static HRESULT SetControlOverlayVisible(BOOL visible);

static void LoadSavedVolume(void) {
    HKEY key;
    DWORD value = 0, size = sizeof(value), type = 0;
    if (RegOpenKeyExW(HKEY_CURRENT_USER, L"Software\\FastVideoPlayer", 0, KEY_QUERY_VALUE, &key) == ERROR_SUCCESS) {
        if (RegQueryValueExW(key, L"VolumePermille", NULL, &type, (BYTE *)&value, &size) == ERROR_SUCCESS &&
            type == REG_DWORD && value <= 1000) g_volume = (double)value / 1000.0;
        RegCloseKey(key);
    }
}

static void SaveVolume(void) {
    HKEY key;
    DWORD disposition, value = (DWORD)(g_volume * 1000.0 + 0.5);
    if (RegCreateKeyExW(HKEY_CURRENT_USER, L"Software\\FastVideoPlayer", 0, NULL, 0,
        KEY_SET_VALUE, NULL, &key, &disposition) == ERROR_SUCCESS) {
        RegSetValueExW(key, L"VolumePermille", 0, REG_DWORD, (const BYTE *)&value, sizeof(value));
        RegCloseKey(key);
    }
}

static void GetControlGeometry(HWND hwnd, RECT *client, int *top, int *seekStart,
        int *seekEnd, int *volumeStart, int *volumeEnd) {
    int panelWidth;
    GetClientRect(hwnd, client);
    panelWidth = min(CONTROL_SURFACE_WIDTH, max(480, client->right));
    *top = max(0, client->bottom - 132);
    *seekStart = 28;
    *volumeStart = panelWidth - 148;
    *volumeEnd = panelWidth - 24;
    *seekEnd = *volumeStart - 28;
}

static void ShowPlaybackControls(BOOL fromKeyboard) {
    RECT rc;
    if (!g_video || !g_dcompReady || !g_controlVisual || !GetClientRect(g_video, &rc)) return;
    g_controlsVisible = TRUE;
    g_controlsFromKeyboard = fromKeyboard;
    g_lastControlInput = GetTickCount64();
    DCompSetOffset(g_controlVisual, 0.0f, (float)max(0, rc.bottom - 132));
    DrawPlaybackControls();
    SetControlOverlayVisible(TRUE);
    SetTimer(g_main, TIMER_CONTROLS, 250, NULL);
}

static void UpdatePlaybackControls(void) {
    double duration, current;
    if (!g_controlsVisible) return;
    if (!g_draggingSeek && !g_draggingVolume && GetTickCount64() - g_lastControlInput >= 5000) {
        g_controlsVisible = FALSE;
        KillTimer(g_main, TIMER_CONTROLS);
        SetControlOverlayVisible(FALSE);
        return;
    }
    if (!g_engine || g_draggingSeek || g_draggingVolume) return;
    duration = IMFMediaEngine_GetDuration(g_engine);
    current = IMFMediaEngine_GetCurrentTime(g_engine);
    if (duration > 0.0 && current >= 0.0) {
    }
    DrawPlaybackControls();
}

static void RequestDCompVideoSurfaceUpdate(BOOL metadataPending);
static HRESULT DetachDCompVideoSurface(void);
static HRESULT ApplyDCompVideoSurface(HANDLE swapchain);
static HRESULT ApplyVideoRotation(void);
static void ScheduleDCompRefresh(void);
static void ToggleFullscreen(void);
static void QueueFullscreenToggle(void);
static void FitWindowToVideoAspect(int videoWidth, int panelWidth);
static BOOL ParseLaunchVideoPath(PCWSTR commandLine, PWSTR path, size_t pathCount);
static void ShowFileAssociationMenu(HWND owner, LPARAM location);
static BOOL RegisterVideoFileTypes(void);

static BOOL IsSupportedVideoPath(PCWSTR path) {
    PCWSTR extension = PathFindExtensionW(path);
    return extension && (
        _wcsicmp(extension, L".mp4") == 0 ||
        _wcsicmp(extension, L".mkv") == 0 ||
        _wcsicmp(extension, L".mov") == 0 ||
        _wcsicmp(extension, L".avi") == 0);
}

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
        DCompSetOffset(g_infoVisual, 24.0f, 28.0f);
        hr = DrawInfoOverlay();
        if (SUCCEEDED(hr)) hr = SetInfoOverlayVisible(g_infoVisible);
        if (FAILED(hr)) SetStatus(L"无法切换媒体信息图层");
    } else if (g_infoPanel) {
        ShowWindow(g_infoPanel, g_infoVisible ? SW_SHOWNOACTIVATE : SW_HIDE);
        if (g_infoVisible) SetWindowPos(g_infoPanel, HWND_TOP, 0, 0, 0, 0,
            SWP_NOMOVE | SWP_NOSIZE | SWP_NOACTIVATE | SWP_SHOWWINDOW);
    }
}

static HRESULT ApplyVideoRotation(void) {
    D2D1_MATRIX_3X2_F matrix = { 1.0f, 0.0f, 0.0f, 1.0f, 0.0f, 0.0f };
    RECT rc;
    FLOAT cx, cy, scale = 1.0f;
    FLOAT cosine, sine;
    HRESULT hr;
    if (!g_dcompReady || !g_mediaVisual || !g_video) return S_OK;
    if (g_videoRotation == 0) hr = DCompSetTransform(g_mediaVisual, &matrix);
    else {
        if (!GetClientRect(g_video, &rc)) return HRESULT_FROM_WIN32(GetLastError());
        cx = (FLOAT)(rc.right - rc.left) * 0.5f;
        cy = (FLOAT)(rc.bottom - rc.top) * 0.5f;
        if (g_videoRotation == 90 || g_videoRotation == 270)
            if (cx > 0.0f && cy > 0.0f) scale = min(cx / cy, cy / cx);
        cosine = g_videoRotation == 180 ? -1.0f : 0.0f;
        sine = g_videoRotation == 90 ? 1.0f : (g_videoRotation == 270 ? -1.0f : 0.0f);
        matrix.m11 = cosine * scale;
        matrix.m12 = sine * scale;
        matrix.m21 = -sine * scale;
        matrix.m22 = cosine * scale;
        matrix.dx = cx - matrix.m11 * cx - matrix.m21 * cy;
        matrix.dy = cy - matrix.m12 * cx - matrix.m22 * cy;
        hr = DCompSetTransform(g_mediaVisual, &matrix);
    }
    if (SUCCEEDED(hr)) hr = DCompCommit(g_dcompDevice);
    return hr;
}

static void RotateVideo(void) {
    if (!g_dcompReady) {
        SetStatus(L"当前显示路径不支持旋转");
        return;
    }
    g_videoRotation = (g_videoRotation + 90) % 360;
    if (FAILED(ApplyVideoRotation())) {
        g_videoRotation = (g_videoRotation + 270) % 360;
        SetStatus(L"视频旋转失败");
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
    ApplyVideoRotation();
    ScheduleDCompRefresh();
}

static void QueueFullscreenToggle(void) {
    ToggleFullscreen();
}

static void RefreshPlaylist(const WCHAR *directory) {
    WIN32_FIND_DATAW fd;
    HANDLE find;
    WCHAR pattern[MAX_PATH];
    g_fileCount = 0;
    if (g_list) SendMessageW(g_list, LB_RESETCONTENT, 0, 0);
    if (directory && directory[0]) wcscpy_s(g_playlistDir, MAX_PATH, directory);
    else GetCurrentDirectoryW(MAX_PATH, g_playlistDir);
    _snwprintf_s(pattern, MAX_PATH, _TRUNCATE, L"%s\\*.*", g_playlistDir);
    find = FindFirstFileW(pattern, &fd);
    if (find != INVALID_HANDLE_VALUE) {
        do {
            if (!(fd.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY) &&
                IsSupportedVideoPath(fd.cFileName) && g_fileCount < MAX_FILES) {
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
        SetStatus(L"此目录没有 MP4、MKV、MOV 或 AVI 文件");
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
        ID3D10Multithread *multithread = NULL;
        hr = ID3D11Device_QueryInterface(g_d3dDevice, &IID_ID3D10MultithreadLocal, (void **)&multithread);
        if (SUCCEEDED(hr)) {
            ID3D10Multithread_SetMultithreadProtected(multithread, TRUE);
            if (!ID3D10Multithread_GetMultithreadProtected(multithread)) hr = E_FAIL;
            ID3D10Multithread_Release(multithread);
        }
    }
    if (FAILED(hr) && g_d3dDevice) {
        if (g_d3dContext) { ID3D11DeviceContext_Release(g_d3dContext); g_d3dContext = NULL; }
        ID3D11Device_Release(g_d3dDevice); g_d3dDevice = NULL;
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
        if (SUCCEEDED(hr)) hr = DCompCreateVisual(g_dcompDevice, &g_controlVisual);
        if (SUCCEEDED(hr)) hr = DCompCreateSurface(g_dcompDevice, 580, 132,
            DXGI_FORMAT_B8G8R8A8_UNORM, DXGI_ALPHA_MODE_PREMULTIPLIED, &g_infoSurface);
        if (SUCCEEDED(hr)) hr = DCompSetContent(g_infoVisual, (IUnknown *)g_infoSurface);
        if (SUCCEEDED(hr)) hr = DCompSetOffset(g_infoVisual, 24.0f, 28.0f);
        if (SUCCEEDED(hr)) hr = DCompCreateSurface(g_dcompDevice, CONTROL_SURFACE_WIDTH, 132,
            DXGI_FORMAT_B8G8R8A8_UNORM, DXGI_ALPHA_MODE_PREMULTIPLIED, &g_controlSurface);
        if (SUCCEEDED(hr)) hr = DCompSetContent(g_controlVisual, (IUnknown *)g_controlSurface);
        if (SUCCEEDED(hr)) hr = DCompAddVisual(g_dcompRoot, g_mediaVisual);
        if (SUCCEEDED(hr)) hr = DrawInfoOverlay();
        if (SUCCEEDED(hr)) hr = DCompSetRoot(g_dcompTarget, g_dcompRoot);
        if (SUCCEEDED(hr)) hr = DCompCommit(g_dcompDevice);
        if (SUCCEEDED(hr)) g_dcompReady = TRUE;
        else {
            if (g_dcompTarget) DCompSetRoot(g_dcompTarget, NULL);
            DCompRelease(g_infoSurface); g_infoSurface = NULL;
            DCompRelease(g_infoVisual); g_infoVisual = NULL;
            DCompRelease(g_controlSurface); g_controlSurface = NULL;
            DCompRelease(g_controlVisual); g_controlVisual = NULL;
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

static void EnsureFullscreenLayout(void) {
    MONITORINFO mi;
    RECT current, mainClient, videoClient;
    BOOL layoutChanged = FALSE;
    if (!g_fullscreen || !g_main) return;
    mi.cbSize = sizeof(mi);
    if (!GetMonitorInfoW(MonitorFromWindow(g_main, MONITOR_DEFAULTTONEAREST), &mi) ||
        !GetWindowRect(g_main, &current)) return;
    if (current.left != mi.rcMonitor.left || current.top != mi.rcMonitor.top ||
        current.right != mi.rcMonitor.right || current.bottom != mi.rcMonitor.bottom) {
        SetWindowPos(g_main, HWND_TOP, mi.rcMonitor.left, mi.rcMonitor.top,
            mi.rcMonitor.right - mi.rcMonitor.left, mi.rcMonitor.bottom - mi.rcMonitor.top,
            SWP_FRAMECHANGED | (g_headlessSmokeTest ? SWP_NOACTIVATE : SWP_SHOWWINDOW));
        layoutChanged = TRUE;
    }
    if (!GetClientRect(g_main, &mainClient) || !GetClientRect(g_video, &videoClient)) return;
    if (layoutChanged || videoClient.right != mainClient.right || videoClient.bottom != mainClient.bottom)
        LayoutChildren();
}

static HRESULT ConfigureVideoStreamDestination(void) {
    IMFMediaEngineEx *engineEx = NULL;
    DWORD aspectWidth = 0, aspectHeight = 0;
    RECT dest, client;
    HRESULT hr;
    if (!g_dcompReady || !g_engine || !g_mediaMetadataAvailable) return E_UNEXPECTED;
    EnsureFullscreenLayout();
    if (!GetClientRect(g_video, &dest)) return HRESULT_FROM_WIN32(GetLastError());
    if (g_headlessSmokeTest && g_fullscreen) {
        if (!GetClientRect(g_main, &client) || dest.right != client.right || dest.bottom != client.bottom)
            return E_UNEXPECTED;
    }
    if (dest.right <= 0 || dest.bottom <= 0) return E_INVALIDARG;
    hr = IMFMediaEngine_QueryInterface(g_engine, &IID_IMFMediaEngineEx, (void **)&engineEx);
    if (SUCCEEDED(hr) && !g_windowlessEnabled) {
        hr = IMFMediaEngineEx_EnableWindowlessSwapchainMode(engineEx, TRUE);
        if (SUCCEEDED(hr)) g_windowlessEnabled = TRUE;
    }
    if (SUCCEEDED(hr)) {
        if (SUCCEEDED(IMFMediaEngineEx_GetVideoAspectRatio(engineEx, &aspectWidth, &aspectHeight)) &&
            aspectWidth && aspectHeight)
            g_videoAspect = (double)aspectWidth / (double)aspectHeight;
        hr = IMFMediaEngineEx_UpdateVideoStream(engineEx, NULL, &dest, NULL);
    }
    if (engineEx) IMFMediaEngineEx_Release(engineEx);
    return hr;
}

static void RequestDCompVideoSurfaceUpdate(BOOL metadataPending) {
    IMFMediaEngineEx *engineEx = NULL;
    HANDLE swapchain = NULL;
    HRESULT hr;
    if (!g_dcompReady || !g_engine || !g_mediaMetadataAvailable || g_holdOldSurfaceUntilFirstFrame) return;
    hr = ConfigureVideoStreamDestination();
    if (SUCCEEDED(hr))
        hr = IMFMediaEngine_QueryInterface(g_engine, &IID_IMFMediaEngineEx, (void **)&engineEx);
    if (SUCCEEDED(hr)) hr = IMFMediaEngineEx_GetVideoSwapchainHandle(engineEx, &swapchain);
    if (engineEx) IMFMediaEngineEx_Release(engineEx);
    if (SUCCEEDED(hr)) hr = ApplyDCompVideoSurface(swapchain);
    g_surfaceUpdateResult = hr;
    if (FAILED(hr)) {
        SetStatus(L"切换显示模式后无法更新视频表面");
        if (g_headlessSmokeTest && !g_smokeExitCode) g_smokeExitCode = 32;
    }
    if (metadataPending) PostMessageW(g_main, WM_APP_MEDIA_EVENT, MF_MEDIA_ENGINE_EVENT_LOADEDMETADATA, 1);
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
        if (g_infoVisible) {
            D2DDrawText((DCompUnknown *)target, g_infoText, (UINT32)wcslen(g_infoText),
                textFormat, &shadowRect, (ID2D1Brush *)shadowBrush);
            D2DDrawText((DCompUnknown *)target, g_infoText, (UINT32)wcslen(g_infoText),
                textFormat, &textRect, (ID2D1Brush *)textBrush);
        }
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

static HRESULT DrawPlaybackControls(void) {
    IDXGISurface *surface = NULL;
    ID2D1RenderTarget *target = NULL;
    ID2D1SolidColorBrush *panelBrush = NULL, *textBrush = NULL, *trackBrush = NULL, *fillBrush = NULL;
    void *textFormat = NULL;
    POINT offset;
    RECT videoRect;
    FLOAT panelWidth = 640.0f;
    D2D1_RENDER_TARGET_PROPERTIES props = { 0 };
    D2D1_MATRIX_3X2_F transform = { 1.0f, 0.0f, 0.0f, 1.0f, 0.0f, 0.0f };
    D2D1_COLOR_F clearColor = { 0.0f, 0.0f, 0.0f, 0.0f };
    D2D1_COLOR_F panelColor = { 0.0f, 0.0f, 0.0f, 0.76f };
    D2D1_COLOR_F textColor = { 1.0f, 1.0f, 1.0f, 1.0f };
    D2D1_COLOR_F trackColor = { 0.30f, 0.30f, 0.30f, 0.92f };
    D2D1_COLOR_F fillColor = { 0.10f, 0.55f, 0.95f, 1.0f };
    D2D1_RECT_F panel, track, fill, volumeTrack, volumeFill, textRect;
    D2D1_ELLIPSE seekKnob, volumeKnob;
    D2D1_FACTORY_OPTIONS factoryOptions = { 0 };
    HRESULT hr, endHr = S_OK;
    BOOL drawingStarted = FALSE;
    double duration = g_engine ? IMFMediaEngine_GetDuration(g_engine) : 0.0;
    double current = g_engine ? IMFMediaEngine_GetCurrentTime(g_engine) : 0.0;
    float progress = duration > 0.0 ? (float)(g_draggingSeek ? g_seekPreview : current / duration) : 0.0f;
    float seekStart = 28.0f, volumeStart, volumeEnd, seekEnd, seekKnobX, volumeKnobX;
    WCHAR timeText[96];
    if (!g_controlSurface || !g_dcompDevice) return E_UNEXPECTED;
    if (g_video && GetClientRect(g_video, &videoRect))
        panelWidth = (FLOAT)min(CONTROL_SURFACE_WIDTH, max(480, videoRect.right));
    volumeStart = panelWidth - 148.0f;
    volumeEnd = panelWidth - 24.0f;
    seekEnd = volumeStart - 28.0f;
    if (progress < 0.0f) progress = 0.0f;
    if (progress > 1.0f) progress = 1.0f;
    seekKnobX = seekStart + (seekEnd - seekStart) * progress;
    volumeKnobX = volumeStart + (volumeEnd - volumeStart) * (FLOAT)g_volume;
    panel = (D2D1_RECT_F){ 0.0f, 0.0f, panelWidth, 132.0f };
    track = (D2D1_RECT_F){ seekStart, 78.0f, seekEnd, 86.0f };
    fill = (D2D1_RECT_F){ seekStart, 78.0f, seekKnobX, 86.0f };
    volumeTrack = (D2D1_RECT_F){ volumeStart, 78.0f, volumeEnd, 86.0f };
    volumeFill = (D2D1_RECT_F){ volumeStart, 78.0f, volumeKnobX, 86.0f };
    seekKnob = (D2D1_ELLIPSE){ { seekKnobX, 82.0f }, 9.0f, 9.0f };
    volumeKnob = (D2D1_ELLIPSE){ { volumeKnobX, 82.0f }, 9.0f, 9.0f };
    textRect = (D2D1_RECT_F){ 18.0f, 12.0f, panelWidth - 18.0f, 64.0f };
    _snwprintf_s(timeText, _countof(timeText), _TRUNCATE,
        L"%02u:%02u / %02u:%02u       音量 %.0f%%",
        (unsigned)(current / 60), (unsigned)current % 60,
        (unsigned)(duration / 60), (unsigned)duration % 60, g_volume * 100.0);
    hr = DCompSurfaceBeginDraw(g_controlSurface, &IID_IDXGISurfaceLocal, (void **)&surface, &offset);
    if (SUCCEEDED(hr)) drawingStarted = TRUE;
    if (SUCCEEDED(hr) && !g_d2dFactory)
        hr = D2D1CreateFactory(D2D1_FACTORY_TYPE_SINGLE_THREADED,
            &IID_ID2D1Factory, &factoryOptions, (void **)&g_d2dFactory);
    if (SUCCEEDED(hr) && !g_writeFactory)
        hr = DWriteCreateFactory(0, &IID_IDWriteFactoryLocal, &g_writeFactory);
    props.type = D2D1_RENDER_TARGET_TYPE_DEFAULT;
    props.pixelFormat.format = DXGI_FORMAT_B8G8R8A8_UNORM;
    props.pixelFormat.alphaMode = D2D1_ALPHA_MODE_PREMULTIPLIED;
    props.dpiX = 96.0f; props.dpiY = 96.0f;
    if (SUCCEEDED(hr)) hr = D2DCreateSurfaceTarget((DCompUnknown *)g_d2dFactory, surface, &props, &target);
    if (SUCCEEDED(hr)) hr = D2DCreateBrush((DCompUnknown *)target, &panelColor, &panelBrush);
    if (SUCCEEDED(hr)) hr = D2DCreateBrush((DCompUnknown *)target, &textColor, &textBrush);
    if (SUCCEEDED(hr)) hr = D2DCreateBrush((DCompUnknown *)target, &trackColor, &trackBrush);
    if (SUCCEEDED(hr)) hr = D2DCreateBrush((DCompUnknown *)target, &fillColor, &fillBrush);
    if (SUCCEEDED(hr)) hr = DWriteCreateTextFormat(g_writeFactory, L"Segoe UI", &textFormat);
    if (SUCCEEDED(hr)) hr = DWriteSetWordWrapping(textFormat, 0);
    if (SUCCEEDED(hr)) {
        transform.dx = (FLOAT)offset.x; transform.dy = (FLOAT)offset.y;
        D2DSetTransform((DCompUnknown *)target, &transform);
        D2DBeginDraw((DCompUnknown *)target);
        D2DClear((DCompUnknown *)target, &clearColor);
        D2DFillRect((DCompUnknown *)target, &panel, (ID2D1Brush *)panelBrush);
        D2DFillRect((DCompUnknown *)target, &track, (ID2D1Brush *)trackBrush);
        D2DFillRect((DCompUnknown *)target, &fill, (ID2D1Brush *)fillBrush);
        D2DFillRect((DCompUnknown *)target, &volumeTrack, (ID2D1Brush *)trackBrush);
        D2DFillRect((DCompUnknown *)target, &volumeFill, (ID2D1Brush *)fillBrush);
        D2DFillEllipse((DCompUnknown *)target, &seekKnob, (ID2D1Brush *)textBrush);
        D2DFillEllipse((DCompUnknown *)target, &volumeKnob, (ID2D1Brush *)textBrush);
        D2DDrawText((DCompUnknown *)target, timeText, (UINT32)wcslen(timeText), textFormat,
            &textRect, (ID2D1Brush *)textBrush);
        hr = D2DEndDraw((DCompUnknown *)target);
    }
    if (textFormat) DCompRelease((DCompUnknown *)textFormat);
    if (fillBrush) DCompRelease((DCompUnknown *)fillBrush);
    if (trackBrush) DCompRelease((DCompUnknown *)trackBrush);
    if (textBrush) DCompRelease((DCompUnknown *)textBrush);
    if (panelBrush) DCompRelease((DCompUnknown *)panelBrush);
    if (target) DCompRelease((DCompUnknown *)target);
    if (surface) IDXGISurface_Release(surface);
    if (drawingStarted) {
        endHr = DCompSurfaceEndDraw(g_controlSurface);
        if (SUCCEEDED(hr)) hr = endHr;
    }
    if (SUCCEEDED(hr)) hr = DCompCommit(g_dcompDevice);
    return hr;
}

static HRESULT SetInfoOverlayVisible(BOOL visible) {
    HRESULT hr = S_OK;
    if (!g_dcompReady || !g_dcompRoot || !g_infoVisual) return E_UNEXPECTED;
    if (visible && !g_overlayVisualVisible) {
        hr = DCompAddVisualAbove(g_dcompRoot, g_infoVisual, g_mediaVisual);
        if (SUCCEEDED(hr)) g_overlayVisualVisible = TRUE;
    } else if (!visible && g_overlayVisualVisible) {
        hr = DCompRemoveVisual(g_dcompRoot, g_infoVisual);
        if (SUCCEEDED(hr)) g_overlayVisualVisible = FALSE;
    }
    if (SUCCEEDED(hr)) hr = DCompCommit(g_dcompDevice);
    return hr;
}

static HRESULT SetControlOverlayVisible(BOOL visible) {
    HRESULT hr = S_OK;
    if (!g_dcompReady || !g_dcompRoot || !g_controlVisual) return E_UNEXPECTED;
    if (visible && !g_controlVisualVisible) {
        hr = DCompAddVisualAbove(g_dcompRoot, g_controlVisual, g_mediaVisual);
        if (SUCCEEDED(hr)) g_controlVisualVisible = TRUE;
    } else if (!visible && g_controlVisualVisible) {
        hr = DCompRemoveVisual(g_dcompRoot, g_controlVisual);
        if (SUCCEEDED(hr)) g_controlVisualVisible = FALSE;
    }
    if (SUCCEEDED(hr)) hr = DCompCommit(g_dcompDevice);
    return hr;
}

static void PlayAt(UINT index) {
    WCHAR uri[MAX_PATH * 3];
    DWORD uriChars = (DWORD)_countof(uri);
    HRESULT hr;
    if (!g_engine || index >= g_fileCount) return;
    SetPlaybackAwake(FALSE);
    KillTimer(g_main, TIMER_PREVIEW);
    g_playWhenVisualReady = FALSE;
    g_visualPlaybackReady = FALSE;
    g_holdOldSurfaceUntilFirstFrame = g_dcompReady && g_dcompSurface != NULL;
    g_heldSourceStarted = FALSE;
    g_mediaMetadataAvailable = FALSE;
    g_surfaceUpdateResult = S_OK;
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

static BOOL ParseLaunchVideoPath(PCWSTR commandLine, PWSTR path, size_t pathCount) {
    PCWSTR start, end;
    WCHAR fullPath[MAX_PATH];
    DWORD length;
    if (!commandLine || !path || pathCount < 2) return FALSE;
    while (*commandLine == L' ' || *commandLine == L'\t') ++commandLine;
    if (!*commandLine || *commandLine == L'-') return FALSE;
    if (*commandLine == L'"') {
        start = ++commandLine;
        end = wcschr(start, L'"');
        if (!end) return FALSE;
    } else {
        start = commandLine;
        end = start;
        while (*end && *end != L' ' && *end != L'\t') ++end;
    }
    if (end == start || (size_t)(end - start) >= pathCount) return FALSE;
    wmemcpy(path, start, (size_t)(end - start));
    path[end - start] = L'\0';
    if (!IsSupportedVideoPath(path)) return FALSE;
    length = GetFullPathNameW(path, MAX_PATH, fullPath, NULL);
    if (!length || length >= MAX_PATH) return FALSE;
    return wcscpy_s(path, pathCount, fullPath) == 0;
}

static BOOL SetUserRegistryString(PCWSTR keyPath, PCWSTR valueName, PCWSTR value) {
    HKEY key = NULL;
    DWORD bytes = (DWORD)((wcslen(value) + 1) * sizeof(WCHAR));
    LONG result = RegCreateKeyExW(HKEY_CURRENT_USER, keyPath, 0, NULL, 0,
        KEY_SET_VALUE, NULL, &key, NULL);
    if (result != ERROR_SUCCESS) return FALSE;
    result = RegSetValueExW(key, valueName, 0, REG_SZ, (const BYTE *)value, bytes);
    RegCloseKey(key);
    return result == ERROR_SUCCESS;
}

static BOOL AddOpenWithProgId(PCWSTR extension, PCWSTR progId) {
    WCHAR keyPath[96];
    HKEY key = NULL;
    LONG result;
    _snwprintf_s(keyPath, _countof(keyPath), _TRUNCATE,
        L"Software\\Classes\\%s\\OpenWithProgids", extension);
    result = RegCreateKeyExW(HKEY_CURRENT_USER, keyPath, 0, NULL, 0,
        KEY_SET_VALUE, NULL, &key, NULL);
    if (result != ERROR_SUCCESS) return FALSE;
    result = RegSetValueExW(key, progId, 0, REG_NONE, NULL, 0);
    RegCloseKey(key);
    return result == ERROR_SUCCESS;
}

static BOOL RegisterVideoFileTypes(void) {
    static const WCHAR *extensions[] = { L".mp4", L".mkv", L".mov", L".avi" };
    WCHAR executable[MAX_PATH], progId[96], keyPath[256];
    WCHAR iconPath[MAX_PATH + 16], openCommand[MAX_PATH * 2 + 32];
    DWORD length = GetModuleFileNameW(NULL, executable, _countof(executable));
    if (!length || length >= _countof(executable)) return FALSE;
    _snwprintf_s(iconPath, _countof(iconPath), _TRUNCATE, L"\"%s\",0", executable);
    _snwprintf_s(openCommand, _countof(openCommand), _TRUNCATE, L"\"%s\" \"%%1\"", executable);
    if (!SetUserRegistryString(L"Software\\RegisteredApplications", APP_NAME,
            L"Software\\FastVideoPlayer\\Capabilities") ||
        !SetUserRegistryString(L"Software\\FastVideoPlayer\\Capabilities", L"ApplicationName", APP_NAME) ||
        !SetUserRegistryString(L"Software\\FastVideoPlayer\\Capabilities", L"ApplicationDescription",
            L"极简视频播放器，支持 MP4、MKV、MOV 和 AVI 文件") ||
        !SetUserRegistryString(L"Software\\Classes\\Applications\\FastVideoPlayer.exe\\DefaultIcon",
            NULL, iconPath) ||
        !SetUserRegistryString(L"Software\\Classes\\Applications\\FastVideoPlayer.exe\\shell\\open\\command",
            NULL, openCommand)) return FALSE;

    for (UINT i = 0; i < _countof(extensions); ++i) {
        _snwprintf_s(progId, _countof(progId), _TRUNCATE, L"FastVideoPlayer%s", extensions[i]);
        _snwprintf_s(keyPath, _countof(keyPath), _TRUNCATE, L"Software\\Classes\\%s", progId);
        if (!SetUserRegistryString(keyPath, NULL, L"FastVideoPlayer 视频文件") ||
            !SetUserRegistryString(keyPath, L"FriendlyTypeName", L"FastVideoPlayer 视频文件")) return FALSE;
        _snwprintf_s(keyPath, _countof(keyPath), _TRUNCATE, L"Software\\Classes\\%s\\DefaultIcon", progId);
        if (!SetUserRegistryString(keyPath, NULL, iconPath)) return FALSE;
        _snwprintf_s(keyPath, _countof(keyPath), _TRUNCATE, L"Software\\Classes\\%s\\shell\\open\\command", progId);
        if (!SetUserRegistryString(keyPath, NULL, openCommand) ||
            !AddOpenWithProgId(extensions[i], progId) ||
            !SetUserRegistryString(L"Software\\FastVideoPlayer\\Capabilities\\FileAssociations",
                extensions[i], progId) ||
            !SetUserRegistryString(L"Software\\Classes\\Applications\\FastVideoPlayer.exe\\SupportedTypes",
                extensions[i], L"")) return FALSE;
    }
    SHChangeNotify(SHCNE_ASSOCCHANGED, SHCNF_IDLIST, NULL, NULL);
    return TRUE;
}

static void ShowFileAssociationMenu(HWND owner, LPARAM location) {
    HMENU menu = CreatePopupMenu();
    POINT point;
    UINT command;
    HINSTANCE launched;
    if (!menu) return;
    AppendMenuW(menu, MF_STRING, IDM_ASSOCIATE_VIDEO_FORMATS,
        L"设置 MP4、MKV、MOV、AVI 默认程序…");
    if (GET_X_LPARAM(location) == -1 && GET_Y_LPARAM(location) == -1) {
        GetCursorPos(&point);
    } else {
        point.x = GET_X_LPARAM(location);
        point.y = GET_Y_LPARAM(location);
    }
    command = TrackPopupMenu(menu, TPM_RETURNCMD | TPM_RIGHTBUTTON,
        point.x, point.y, 0, owner, NULL);
    DestroyMenu(menu);
    if (command != IDM_ASSOCIATE_VIDEO_FORMATS) return;
    if (!RegisterVideoFileTypes()) {
        MessageBoxW(owner, L"注册视频文件关联失败。", APP_NAME, MB_ICONERROR | MB_OK);
        return;
    }
    launched = ShellExecuteW(owner, L"open",
        L"ms-settings:defaultapps?registeredAppUser=FastVideoPlayer", NULL, NULL, SW_SHOWNORMAL);
    if ((INT_PTR)launched <= 32) {
        launched = ShellExecuteW(owner, L"open", L"ms-settings:defaultapps", NULL, NULL, SW_SHOWNORMAL);
    }
    if ((INT_PTR)launched <= 32) {
        MessageBoxW(owner,
            L"已登记 MP4、MKV、MOV、AVI 格式。请到 Windows 设置的“默认应用”中选择 FastVideoPlayer。",
            APP_NAME, MB_ICONINFORMATION | MB_OK);
    } else {
        SetStatus(L"已登记四种视频格式，请在 Windows 默认应用设置中确认");
    }
}

static void OpenFileSelection(void) {
    OPENFILENAMEW ofn = { 0 };
    WCHAR selected[MAX_PATH] = L"";
    ofn.lStructSize = sizeof(ofn);
    ofn.hwndOwner = g_main;
    ofn.lpstrFilter = L"视频文件 (*.mp4;*.mkv;*.mov;*.avi)\0*.mp4;*.mkv;*.mov;*.avi\0所有文件 (*.*)\0*.*\0\0";
    ofn.lpstrFile = selected;
    ofn.nMaxFile = _countof(selected);
    ofn.lpstrInitialDir = g_playlistDir[0] ? g_playlistDir : NULL;
    ofn.lpstrTitle = L"选择视频文件";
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
    SaveVolume();
    _snwprintf_s(msg, _countof(msg), _TRUNCATE, L"音量 %.1f%%", g_volume * 100.0);
    SetStatus(msg);
}

static LRESULT CALLBACK VideoWindowProc(HWND hwnd, UINT message, WPARAM wParam, LPARAM lParam) {
    if (message == WM_LBUTTONDOWN) {
        POINT pt = { GET_X_LPARAM(lParam), GET_Y_LPARAM(lParam) };
        RECT rc;
        int top, seekStart, seekEnd, volumeStart, volumeEnd;
        if (!g_controlsVisible) ShowPlaybackControls(FALSE);
        GetControlGeometry(hwnd, &rc, &top, &seekStart, &seekEnd, &volumeStart, &volumeEnd);
        if (g_controlsVisible && pt.y >= top + 62 && pt.y <= top + 102) {
            g_lastControlInput = GetTickCount64();
            if (pt.x >= seekStart - 8 && pt.x <= seekEnd + 8) {
                double duration = g_engine ? IMFMediaEngine_GetDuration(g_engine) : 0.0;
                if (duration > 0.0) {
                    g_draggingSeek = TRUE;
                    SetCapture(hwnd);
                    g_seekPreview = (double)(pt.x - seekStart) / (seekEnd - seekStart);
                    if (g_seekPreview < 0.0) g_seekPreview = 0.0; if (g_seekPreview > 1.0) g_seekPreview = 1.0;
                    DrawInfoOverlay();
                }
            } else if (pt.x >= volumeStart - 8 && pt.x <= volumeEnd + 8) {
                g_draggingVolume = TRUE;
                SetCapture(hwnd);
                g_volume = (double)(pt.x - volumeStart) / (volumeEnd - volumeStart);
                if (g_volume < 0.0) g_volume = 0.0; if (g_volume > 1.0) g_volume = 1.0;
                g_muted = FALSE;
                if (g_engine) IMFMediaEngine_SetVolume(g_engine, g_volume);
                DrawInfoOverlay();
            }
        }
        return 0;
    }
    if (message == WM_MOUSEMOVE && (g_draggingSeek || g_draggingVolume)) {
        int x = GET_X_LPARAM(lParam);
        RECT rc;
        int top, seekStart, seekEnd, volumeStart, volumeEnd;
        GetControlGeometry(hwnd, &rc, &top, &seekStart, &seekEnd, &volumeStart, &volumeEnd);
        g_lastControlInput = GetTickCount64();
        if (g_draggingSeek && g_engine) {
            g_seekPreview = (double)(x - seekStart) / (seekEnd - seekStart);
            if (g_seekPreview < 0.0) g_seekPreview = 0.0; if (g_seekPreview > 1.0) g_seekPreview = 1.0;
        } else if (g_draggingVolume) {
            g_volume = (double)(x - volumeStart) / (volumeEnd - volumeStart);
            if (g_volume < 0.0) g_volume = 0.0; if (g_volume > 1.0) g_volume = 1.0;
            g_muted = FALSE;
            if (g_engine) IMFMediaEngine_SetVolume(g_engine, g_volume);
        }
        DrawInfoOverlay();
        return 0;
    }
    if (message == WM_LBUTTONUP && (g_draggingSeek || g_draggingVolume)) {
        if (g_draggingSeek && g_engine) {
            double duration = IMFMediaEngine_GetDuration(g_engine);
            if (duration > 0.0) IMFMediaEngine_SetCurrentTime(g_engine, duration * g_seekPreview);
        }
        if (g_draggingVolume) SaveVolume();
        g_draggingSeek = g_draggingVolume = FALSE;
        ReleaseCapture();
        return 0;
    }
    if (message == WM_CONTEXTMENU) {
        ShowFileAssociationMenu(g_main, lParam);
        return 0;
    }
    if (message == WM_CTLCOLORSTATIC && (HWND)lParam == g_infoPanel) {
        SetTextColor((HDC)wParam, RGB(245, 245, 245));
        SetBkColor((HDC)wParam, RGB(18, 18, 18));
        return (LRESULT)g_infoBrush;
    }
    return CallWindowProcW(g_videoOriginalProc, hwnd, message, wParam, lParam);
}

static LRESULT CALLBACK ListWindowProc(HWND hwnd, UINT message, WPARAM wParam, LPARAM lParam) {
    if (message == WM_CONTEXTMENU) {
        ShowFileAssociationMenu(g_main, lParam);
        return 0;
    }
    return CallWindowProcW(g_listOriginalProc, hwnd, message, wParam, lParam);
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
        SetStatus(L"视频已删除；当前目录已没有支持的视频文件");
    }
    if (!wasCurrent && g_fileCount) {
        WCHAR msg[MAX_PATH + 32];
        _snwprintf_s(msg, _countof(msg), _TRUNCATE, L"已删除：%s", name);
        SetStatus(msg);
    }
}

static LRESULT CALLBACK WindowProc(HWND hwnd, UINT message, WPARAM wParam, LPARAM lParam) {
    switch (message) {
    case WM_LBUTTONDOWN: {
        POINT point = { GET_X_LPARAM(lParam), GET_Y_LPARAM(lParam) };
        RECT videoRect;
        if (g_video && GetWindowRect(g_video, &videoRect)) {
            MapWindowPoints(NULL, hwnd, (POINT *)&videoRect, 2);
            if (PtInRect(&videoRect, point)) {
                ShowPlaybackControls(FALSE);
                MapWindowPoints(hwnd, g_video, &point, 1);
                SendMessageW(g_video, WM_LBUTTONDOWN, wParam, MAKELPARAM(point.x, point.y));
            }
        }
        return 0;
    }
    case WM_CONTEXTMENU:
        ShowFileAssociationMenu(hwnd, lParam);
        return 0;
    case WM_PARENTNOTIFY:
        /* Some STATIC subclasses do not receive pointer-down consistently while
           Media Engine owns the composed video surface. Catch the child click here. */
        if (LOWORD(wParam) == WM_LBUTTONDOWN && HIWORD(wParam) == 100) {
            ShowPlaybackControls(FALSE);
            return 0;
        }
        break;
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
        if (g_list) g_listOriginalProc = (WNDPROC)SetWindowLongPtrW(g_list, GWLP_WNDPROC, (LONG_PTR)ListWindowProc);
        g_status = CreateWindowExW(0, L"STATIC", L"", WS_CHILD | SS_LEFT | SS_NOPREFIX,
            0, 1, 280, 24, hwnd, (HMENU)102, GetModuleHandleW(NULL), NULL);
        RefreshPlaylist(NULL);
        return 0;
    case WM_SIZE:
        LayoutChildren();
        ApplyVideoRotation();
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
        if (wParam == TIMER_CONTROLS) { UpdatePlaybackControls(); return 0; }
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
                if (g_fullscreen) {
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
                ToggleFullscreen();
                MoveWindow(g_video, 0, 0, 120, 80, TRUE);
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
        if (wParam == MF_MEDIA_ENGINE_EVENT_PLAYING) SetPlaybackAwake(TRUE);
        else if (wParam == MF_MEDIA_ENGINE_EVENT_PAUSE || wParam == MF_MEDIA_ENGINE_EVENT_WAITING || wParam == MF_MEDIA_ENGINE_EVENT_ENDED ||
                 wParam == MF_MEDIA_ENGINE_EVENT_ERROR) SetPlaybackAwake(FALSE);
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
                /* Configure the full destination before Play can render the new source's first frame. */
                g_surfaceUpdateResult = ConfigureVideoStreamDestination();
                if (FAILED(g_surfaceUpdateResult)) {
                    SetStatus(L"无法设置新视频的显示区域");
                    if (g_headlessSmokeTest) {
                        g_smokeExitCode = 49;
                        DestroyWindow(hwnd);
                    }
                    return 0;
                }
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
                    if (g_fullscreen) QueueFullscreenToggle();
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
    case WM_APP_DCOMP_REFRESH:
        g_dcompRefreshScheduled = FALSE;
        if (g_infoVisual) DCompSetOffset(g_infoVisual, 24.0f, 28.0f);
        if (g_controlVisual && g_controlsVisible) {
            RECT rc; GetClientRect(g_video, &rc);
            DCompSetOffset(g_controlVisual, 0.0f, (float)max(0, rc.bottom - 132));
            DrawPlaybackControls();
        }
        if (g_dcompReady && g_mediaMetadataAvailable) RequestDCompVideoSurfaceUpdate(FALSE);
        return 0;
    case WM_DESTROY:
        SetPlaybackAwake(FALSE);
        KillTimer(hwnd, TIMER_CONTROLS);
        KillTimer(hwnd, TIMER_PREVIEW);
        KillTimer(hwnd, TIMER_SMOKE);
        KillTimer(hwnd, TIMER_SMOKE_SWITCH);
        KillTimer(hwnd, TIMER_SMOKE_FULLSCREEN);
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
        DCompRelease(g_controlSurface);
        DCompRelease(g_controlVisual);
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
    BOOL smokeFileSelected = FALSE;
    (void)previous; (void)showCommand;
    g_headlessSmokeTest = commandLine && wcsstr(commandLine, L"--smoke-test") != NULL;
    g_headlessSmokeSelect = commandLine && wcsstr(commandLine, L"--smoke-select") != NULL;
    g_headlessSmokeAssociation = commandLine && wcsstr(commandLine, L"--smoke-association") != NULL;
    if (!g_headlessSmokeTest) LoadSavedVolume();
    ParseLaunchVideoPath(commandLine, g_associatedFile, _countof(g_associatedFile));
    hr = CoInitializeEx(NULL, COINIT_MULTITHREADED);
    if (FAILED(hr)) return 1;
    hr = MFStartup(MF_VERSION, MFSTARTUP_FULL);
    if (FAILED(hr)) { CoUninitialize(); return 2; }
    srand((unsigned int)(GetTickCount() ^ GetCurrentProcessId()));

    wc.cbSize = sizeof(wc);
    wc.style = CS_HREDRAW | CS_VREDRAW;
    wc.lpfnWndProc = WindowProc;
    wc.hInstance = instance;
    wc.hIcon = LoadIconW(instance, MAKEINTRESOURCEW(IDI_APP));
    wc.hIconSm = wc.hIcon;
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
        if (g_headlessSmokeAssociation) {
            if (!g_associatedFile[0] || !SelectAndPlay(g_associatedFile) ||
                g_current >= g_fileCount || _wcsicmp(g_files[g_current], g_associatedFile) != 0 ||
                (g_fileCount > 1 && g_current == 0)) {
                g_smokeExitCode = 42;
                DestroyWindow(hwnd);
                return g_smokeExitCode;
            }
            smokeFileSelected = TRUE;
        } else if (!g_fileCount) {
            g_smokeExitCode = 41;
            DestroyWindow(hwnd);
            return g_smokeExitCode;
        } else if (g_headlessSmokeSelect) {
            WCHAR selected[MAX_PATH];
            wcscpy_s(selected, MAX_PATH, g_files[0]);
            if (!SelectAndPlay(selected) || g_current != 0) {
                g_smokeExitCode = 42;
                DestroyWindow(hwnd);
                return g_smokeExitCode;
            }
            smokeFileSelected = TRUE;
        }
        if (g_fileCount) {
            if (!smokeFileSelected) PlayAt(0);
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
    if (!g_headlessSmokeTest && g_associatedFile[0]) {
        if (SelectAndPlay(g_associatedFile)) ToggleFullscreen();
        else {
            ShowWindow(hwnd, SW_SHOWMAXIMIZED);
            SetStatus(L"无法找到关联启动时指定的视频文件");
        }
    } else if (!g_headlessSmokeTest && g_fileCount) {
        PlayAt(0);
        ToggleFullscreen();
    } else if (!g_headlessSmokeTest) {
        ShowWindow(hwnd, SW_SHOWMAXIMIZED);
        UpdateWindow(hwnd);
        SetStatus(L"当前工作目录没有支持的视频，请选择一个视频");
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
            case 'R':
                if (GetKeyState(VK_CONTROL) & 0x8000) {
                    if ((msg.lParam & 0x40000000L) == 0) RotateVideo();
                } else ToggleRandomMode();
                continue;
            case VK_TAB: ShowPlaybackControls(TRUE); ToggleMediaInfo(); continue;
            case VK_SPACE:
                if ((msg.lParam & 0x40000000L) == 0) TogglePlayback();
                continue;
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
