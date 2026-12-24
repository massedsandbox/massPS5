#include <windows.h>
#include <d3d11.h>
#include <wrl/client.h>
using Microsoft::WRL::ComPtr;
static ComPtr<ID3D11Device> device;
static ComPtr<ID3D11DeviceContext> context;
static ComPtr<IDXGISwapChain> swap;
static ComPtr<ID3D11RenderTargetView> target;
static bool resize(UINT w,UINT h){
 if(!swap||!w||!h)return false;
 context->OMSetRenderTargets(0,nullptr,nullptr);target.Reset();
 if(FAILED(swap->ResizeBuffers(0,w,h,DXGI_FORMAT_UNKNOWN,0)))return false;
 ComPtr<ID3D11Texture2D> buffer;
 return SUCCEEDED(swap->GetBuffer(0,IID_PPV_ARGS(buffer.GetAddressOf())))&&SUCCEEDED(device->CreateRenderTargetView(buffer.Get(),nullptr,target.GetAddressOf()));
}
static LRESULT CALLBACK proc(HWND h,UINT m,WPARAM w,LPARAM l){
 if(m==WM_DESTROY){PostQuitMessage(0);return 0;}
 if(m==WM_SIZE&&swap&&w!=SIZE_MINIMIZED){resize(LOWORD(l),HIWORD(l));return 0;}
 if(m==WM_KEYDOWN&&w==VK_ESCAPE){DestroyWindow(h);return 0;}
 return DefWindowProcW(h,m,w,l);
}
int WINAPI wWinMain(HINSTANCE instance,HINSTANCE,PWSTR,int show){
 WNDCLASSW wc{};wc.hInstance=instance;wc.lpfnWndProc=proc;wc.lpszClassName=L"massPS5";wc.hCursor=LoadCursorW(nullptr,IDC_ARROW);
 if(!RegisterClassW(&wc))return 1;
 HWND h=CreateWindowW(wc.lpszClassName,L"massPS5 - Renderer Preview",WS_OVERLAPPEDWINDOW,CW_USEDEFAULT,CW_USEDEFAULT,1280,720,nullptr,nullptr,instance,nullptr);
 if(!h)return 1;
 DXGI_SWAP_CHAIN_DESC sd{};sd.BufferCount=2;sd.BufferDesc.Format=DXGI_FORMAT_R8G8B8A8_UNORM;sd.BufferUsage=DXGI_USAGE_RENDER_TARGET_OUTPUT;sd.OutputWindow=h;sd.SampleDesc.Count=1;sd.Windowed=TRUE;sd.SwapEffect=DXGI_SWAP_EFFECT_DISCARD;
 HRESULT hr=D3D11CreateDeviceAndSwapChain(nullptr,D3D_DRIVER_TYPE_HARDWARE,nullptr,D3D11_CREATE_DEVICE_BGRA_SUPPORT,nullptr,0,D3D11_SDK_VERSION,&sd,swap.GetAddressOf(),device.GetAddressOf(),nullptr,context.GetAddressOf());
 if(FAILED(hr)){MessageBoxW(h,L"Direct3D initialization failed.",L"massPS5",MB_ICONERROR);return 1;}
 RECT r{};GetClientRect(h,&r);if(!resize(r.right,r.bottom))return 1;
 ShowWindow(h,show);MSG msg{};
 for(;;){while(PeekMessageW(&msg,nullptr,0,0,PM_REMOVE)){if(msg.message==WM_QUIT)return 0;TranslateMessage(&msg);DispatchMessageW(&msg);}
 if(IsIconic(h)||!target){Sleep(50);continue;}
 const float color[]={0.025f,0.035f,0.065f,1};context->ClearRenderTargetView(target.Get(),color);
 hr=swap->Present(1,0);if(FAILED(hr))return 1;if(hr==DXGI_STATUS_OCCLUDED)Sleep(50);
 }
}
