Lib d2d1.dll,\
    D2D1ComputeMaximumScaleFactor,\
    D2D1ConvertColorSpace,\
    D2D1CreateDevice,\
    D2D1CreateDeviceContext,\
    D2D1CreateFactory,\
    D2D1GetGradientMeshInteriorPointsFromCoonsPatch,\
    D2D1InvertMatrix,\
    D2D1IsMatrixInvertible,\
    D2D1MakeRotateMatrix,\
    D2D1MakeSkewMatrix,\
    D2D1SinCos,\
    D2D1Tan,\
    D2D1Vec3Length

aliases UINT32,\
    D2D1_FACTORY_TYPE

declare HRESULT,\
D2D1CreateFactory,\
    _In_,       D2D1_FACTORY_TYPE,          factoryType,\
    _In_,       REFIID,                riid,\
    _In_opt_,   ptr(D2D1_FACTORY_OPTIONS),  pFactoryOptions,\
    _Out_,      ptr(void),                 ppIFactory


enum D2D1_FACTORY_TYPE_SINGLE_THREADED,\
  D2D1_FACTORY_TYPE_MULTI_THREADED


struc ID2D1Resource
    .IUnknown       resb IUnknown_size
        POINTER .GetFactory
endstruc

struc ID2D1Factory
    .IUnknown     resb IUnknown_size
    POINTER       .ReloadSystemMetrics
    POINTER       .GetDesktopDpi
    POINTER       .CreateRectangleGeometry
    POINTER       .CreateRoundedRectangleGeometry
    POINTER       .CreateEllipseGeometry
    POINTER       .CreateGeometryGroup
    POINTER       .CreateTransformedGeometry
    POINTER       .CreatePathGeometry
    POINTER       .CreateStrokeStyle
    POINTER       .CreateDrawingStateBlock
    POINTER       .CreateWicBitmapRenderTarget
    POINTER       .CreateHwndRenderTarget
    POINTER       .CreateDxgiSurfaceRenderTarget
    POINTER       .CreateDCRenderTarget
endstruc

comdeclare HRESULT,\
CreateHwndRenderTarget,\
    const,ptr(D2D1_RENDER_TARGET_PROPERTIES)     , renderTargetProperties,\
    const,ptr(D2D1_HWND_RENDER_TARGET_PROPERTIES),hwndRenderTargetProperties,\
    out,ptr(ID2D1HwndRenderTarget),hwndRenderTarget

enum D2D1_PRESENT_OPTIONS_NONE,\
    D2D1_PRESENT_OPTIONS_RETAIN_CONTENTS,\
    D2D1_PRESENT_OPTIONS_IMMEDIATELY

aliases UINT32,\
    D2D1_RENDER_TARGET_TYPE,D2D1_RENDER_TARGET_USAGE,D2D1_FEATURE_LEVEL,DXGI_FORMAT,D2D1_ALPHA_MODE

enum D2D1_RENDER_TARGET_TYPE_DEFAULT,\
    D2D1_RENDER_TARGET_TYPE_SOFTWARE,\
    D2D1_RENDER_TARGET_TYPE_HARDWARE

struc D2D1_PIXEL_FORMAT
    DXGI_FORMAT     .format;
    D2D1_ALPHA_MODE .alphaMode;
endstruc

struc D2D1_RENDER_TARGET_PROPERTIES
    D2D1_RENDER_TARGET_TYPE  .type;
    .pixelFormat            resb D2D1_PIXEL_FORMAT_size
    FLOAT                    .dpiX;
    FLOAT                    .dpiY;
    D2D1_RENDER_TARGET_USAGE .usage;
    D2D1_FEATURE_LEVEL       .minLevel;
endstruc

enum D2D1_RENDER_TARGET_USAGE_NONE,\
    D2D1_RENDER_TARGET_USAGE_FORCE_BITMAP_REMOTING,\
    D2D1_RENDER_TARGET_USAGE_GDI_COMPATIBLE

enum D2D1_FEATURE_LEVEL_DEFAULT,\
    D2D1_FEATURE_LEVEL_9,\
    D2D1_FEATURE_LEVEL_10


enum D2D1_ALPHA_MODE_UNKNOWN,\
    D2D1_ALPHA_MODE_PREMULTIPLIED,\
    D2D1_ALPHA_MODE_STRAIGHT,\
    D2D1_ALPHA_MODE_IGNORE

enum DXGI_FORMAT_UNKNOWN,0,\
	DXGI_FORMAT_R32G32B32A32_TYPELESS,1,\
	DXGI_FORMAT_R32G32B32A32_FLOAT,2,\
	DXGI_FORMAT_R32G32B32A32_UINT,3,\
	DXGI_FORMAT_R32G32B32A32_SINT,4,\
	DXGI_FORMAT_R32G32B32_TYPELESS,5,\
	DXGI_FORMAT_R32G32B32_FLOAT,6,\
	DXGI_FORMAT_R32G32B32_UINT,7,\
	DXGI_FORMAT_R32G32B32_SINT,8,\
	DXGI_FORMAT_R16G16B16A16_TYPELESS,9,\
	DXGI_FORMAT_R16G16B16A16_FLOAT,10,\
	DXGI_FORMAT_R16G16B16A16_UNORM,11,\
	DXGI_FORMAT_R16G16B16A16_UINT,12,\
	DXGI_FORMAT_R16G16B16A16_SNORM,13,\
	DXGI_FORMAT_R16G16B16A16_SINT,14,\
	DXGI_FORMAT_R32G32_TYPELESS,15,\
	DXGI_FORMAT_R32G32_FLOAT,16,\
	DXGI_FORMAT_R32G32_UINT,17,\
	DXGI_FORMAT_R32G32_SINT,18,\
	DXGI_FORMAT_R32G8X24_TYPELESS,19,\
	DXGI_FORMAT_D32_FLOAT_S8X24_UINT,20,\
	DXGI_FORMAT_R32_FLOAT_X8X24_TYPELESS,21,\
	DXGI_FORMAT_X32_TYPELESS_G8X24_UINT,22,\
	DXGI_FORMAT_R10G10B10A2_TYPELESS,23,\
	DXGI_FORMAT_R10G10B10A2_UNORM,24,\
	DXGI_FORMAT_R10G10B10A2_UINT,25,\
	DXGI_FORMAT_R11G11B10_FLOAT,26,\
	DXGI_FORMAT_R8G8B8A8_TYPELESS,27,\
	DXGI_FORMAT_R8G8B8A8_UNORM,28,\
	DXGI_FORMAT_R8G8B8A8_UNORM_SRGB,29,\
	DXGI_FORMAT_R8G8B8A8_UINT,30,\
	DXGI_FORMAT_R8G8B8A8_SNORM,31,\
	DXGI_FORMAT_R8G8B8A8_SINT,32,\
	DXGI_FORMAT_R16G16_TYPELESS,33,\
	DXGI_FORMAT_R16G16_FLOAT,34,\
	DXGI_FORMAT_R16G16_UNORM,35,\
	DXGI_FORMAT_R16G16_UINT,36,\
	DXGI_FORMAT_R16G16_SNORM,37,\
	DXGI_FORMAT_R16G16_SINT,38,\
	DXGI_FORMAT_R32_TYPELESS,39,\
	DXGI_FORMAT_D32_FLOAT,40,\
	DXGI_FORMAT_R32_FLOAT,41,\
	DXGI_FORMAT_R32_UINT,42,\
	DXGI_FORMAT_R32_SINT,43,\
	DXGI_FORMAT_R24G8_TYPELESS,44,\
	DXGI_FORMAT_D24_UNORM_S8_UINT,45,\
	DXGI_FORMAT_R24_UNORM_X8_TYPELESS,46,\
	DXGI_FORMAT_X24_TYPELESS_G8_UINT,47,\
	DXGI_FORMAT_R8G8_TYPELESS,48,\
	DXGI_FORMAT_R8G8_UNORM,49,\
	DXGI_FORMAT_R8G8_UINT,50,\
	DXGI_FORMAT_R8G8_SNORM,51,\
	DXGI_FORMAT_R8G8_SINT,52,\
	DXGI_FORMAT_R16_TYPELESS,53,\
	DXGI_FORMAT_R16_FLOAT,54,\
	DXGI_FORMAT_D16_UNORM,55,\
	DXGI_FORMAT_R16_UNORM,56,\
	DXGI_FORMAT_R16_UINT,57,\
	DXGI_FORMAT_R16_SNORM,58,\
	DXGI_FORMAT_R16_SINT,59,\
	DXGI_FORMAT_R8_TYPELESS,60,\
	DXGI_FORMAT_R8_UNORM,61,\
	DXGI_FORMAT_R8_UINT,62,\
	DXGI_FORMAT_R8_SNORM,63,\
	DXGI_FORMAT_R8_SINT,64,\
	DXGI_FORMAT_A8_UNORM,65,\
	DXGI_FORMAT_R1_UNORM,66,\
	DXGI_FORMAT_R9G9B9E5_SHAREDEXP,67,\
	DXGI_FORMAT_R8G8_B8G8_UNORM,68,\
	DXGI_FORMAT_G8R8_G8B8_UNORM,69,\
	DXGI_FORMAT_BC1_TYPELESS,70,\
	DXGI_FORMAT_BC1_UNORM,71,\
	DXGI_FORMAT_BC1_UNORM_SRGB,72,\
	DXGI_FORMAT_BC2_TYPELESS,73,\
	DXGI_FORMAT_BC2_UNORM,74,\
	DXGI_FORMAT_BC2_UNORM_SRGB,75,\
	DXGI_FORMAT_BC3_TYPELESS,76,\
	DXGI_FORMAT_BC3_UNORM,77,\
	DXGI_FORMAT_BC3_UNORM_SRGB,78,\
	DXGI_FORMAT_BC4_TYPELESS,79,\
	DXGI_FORMAT_BC4_UNORM,80,\
	DXGI_FORMAT_BC4_SNORM,81,\
	DXGI_FORMAT_BC5_TYPELESS,82,\
	DXGI_FORMAT_BC5_UNORM,83,\
	DXGI_FORMAT_BC5_SNORM,84,\
	DXGI_FORMAT_B5G6R5_UNORM,85,\
	DXGI_FORMAT_B5G5R5A1_UNORM,86,\
	DXGI_FORMAT_B8G8R8A8_UNORM,87,\
	DXGI_FORMAT_B8G8R8X8_UNORM,88,\
	DXGI_FORMAT_R10G10B10_XR_BIAS_A2_UNORM,89,\
	DXGI_FORMAT_B8G8R8A8_TYPELESS,90,\
	DXGI_FORMAT_B8G8R8A8_UNORM_SRGB,91,\
	DXGI_FORMAT_B8G8R8X8_TYPELESS,92,\
	DXGI_FORMAT_B8G8R8X8_UNORM_SRGB,93,\
	DXGI_FORMAT_BC6H_TYPELESS,94,\
	DXGI_FORMAT_BC6H_UF16,95,\
	DXGI_FORMAT_BC6H_SF16,96,\
	DXGI_FORMAT_BC7_TYPELESS,97,\
	DXGI_FORMAT_BC7_UNORM,98,\
	DXGI_FORMAT_BC7_UNORM_SRGB,99,\
	DXGI_FORMAT_AYUV,100,\
	DXGI_FORMAT_Y410,101,\
	DXGI_FORMAT_Y416,102,\
	DXGI_FORMAT_NV12,103,\
	DXGI_FORMAT_P010,104,\
	DXGI_FORMAT_P016,105,\
	DXGI_FORMAT_420_OPAQUE,106,\
	DXGI_FORMAT_YUY2,107,\
	DXGI_FORMAT_Y210,108,\
	DXGI_FORMAT_Y216,109,\
	DXGI_FORMAT_NV11,110,\
	DXGI_FORMAT_AI44,111,\
	DXGI_FORMAT_IA44,112,\
	DXGI_FORMAT_P8,113,\
	DXGI_FORMAT_A8P8,114,\
	DXGI_FORMAT_B4G4R4A4_UNORM,115,\
	DXGI_FORMAT_P208,130,\
	DXGI_FORMAT_V208,131,\
	DXGI_FORMAT_V408,132,\
	DXGI_FORMAT_SAMPLER_FEEDBACK_MIN_MIP_OPAQUE,189,\
	DXGI_FORMAT_SAMPLER_FEEDBACK_MIP_REGION_USED_OPAQUE,\
	DXGI_FORMAT_A4B4G4R4_UNORM


struc ID2D1RenderTarget 
    .ID2D1Resource     resb ID2D1Resource_size
        POINTER .CreateBitmap
        POINTER .CreateBitmapFromWicBitmap
        POINTER .CreateSharedBitmap
        POINTER .CreateBitmapBrush
        POINTER .CreateSolidColorBrush
        POINTER .CreateGradientStopCollection
        POINTER .CreateLinearGradientBrush
        POINTER .CreateRadialGradientBrush
        POINTER .CreateCompatibleRenderTarget
        POINTER .CreateLayer
        POINTER .CreateMesh
        POINTER .DrawLine
        POINTER .DrawRectangle
        POINTER .FillRectangle
        POINTER .DrawRoundedRectangle
        POINTER .FillRoundedRectangle
        POINTER .DrawEllipse
        POINTER .FillEllipse
        POINTER .DrawGeometry
        POINTER .FillGeometry
        POINTER .FillMesh
        POINTER .FillOpacityMask
        POINTER .DrawBitmap
        POINTER .DrawText
        POINTER .DrawTextLayout
        POINTER .DrawGlyphRun
        POINTER .SetTransform
        POINTER .GetTransform
        POINTER .SetAntialiasMode
        POINTER .GetAntialiasMode
        POINTER .SetTextAntialiasMode
        POINTER .GetTextAntialiasMode
        POINTER .SetTextRenderingParams
        POINTER .GetTextRenderingParams
        POINTER .SetTags
        POINTER .GetTags
        POINTER .PushLayer
        POINTER .PopLayer
        POINTER .Flush
        POINTER .SaveDrawingState
        POINTER .RestoreDrawingState
        POINTER .PushAxisAlignedClip
        POINTER .PopAxisAlignedClip
        POINTER .Clear
        POINTER .BeginDraw
        POINTER .EndDraw
        POINTER .GetPixelFormat
        POINTER .SetDpi
        POINTER .GetDpi
        POINTER .GetSize
        POINTER .GetPixelSize
        POINTER .GetMaximumBitmapSize
        POINTER .IsSupported
endstruc

comdeclare HRESULT,\
CreateSolidColorBrush,\
    const,ptr(D2D1_COLOR_F),color,\
    const,ptr(D2D1_BRUSH_PROPERTIES),brushProperties,\
    out,ptr(ID2D1SolidColorBrush),solidColorBrush

struc ID2D1Brush
    .IUnknown       resb IUnknown_size
	POINTER .GetFactory
	POINTER .SetOpacity
	POINTER .SetTransform
	POINTER .GetOpacity
	POINTER .GetTransform
endstruc

struc ID2D1SolidColorBrush 
	.ID2D1Brush resb ID2D1Brush_size
	POINTER .SetColor
	POINTER .GetColor
endstruc

comdeclare void,\
SetColor,\
  	[in],ptr(const D2D1_COLOR_F),color

comdeclare VOID,BeginDraw
comdeclare HRESULT,\
EndDraw,\
    [out optional],ptr(D2D1_TAG),tag1,\
    [out optional],ptr(D2D1_TAG),tag2

comdeclare void,\
Clear,\
    const,ptr(D2D1_COLOR_F),clearColor

aliases UINT64,\
    D2D1_POINT_2F,D2D_POINT_2F

%define POINT_2F(x,y) __float32__(x)+(__float32__(y)<<32)


comdeclare void,\
FillRectangle,\
    const,ptr(D2D1_RECT_F),rect,\
    in,dptr(ID2D1Brush),brush

struc D2D_RECT_F
  FLOAT .left;
  FLOAT .top;
  FLOAT .right;
  FLOAT .bottom;
endstruc

comdeclare void,\
DrawLine,\
    in,             D2D1_POINT_2F,          point0,\
    in,             D2D1_POINT_2F,          point1,\
    [in],           dptr(ID2D1Brush),       brush,\
    in,             FLOAT,                  strokeWidth,\
    [in optional],  ptr(ID2D1StrokeStyle),  strokeStyle

comdeclare void,\
GetDpi,\
    [out],ptr(FLOAT),dpiX,\
    [out],ptr(FLOAT),dpiY


comdeclare HRESULT,\
CreateDCRenderTarget,\
    [in],ptr(const D2D1_RENDER_TARGET_PROPERTIES),renderTargetProperties,\
    [out],ptr(ID2D1DCRenderTarget),dcRenderTarget