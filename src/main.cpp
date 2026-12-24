#include <windows.h>
#include <d3d11.h>
#include <d2d1.h>
#include <dwrite.h>
#include <cmath>
#include <cstring>
#include <cstdlib>
#include <vector>
#include <shellapi.h>
#include <shlwapi.h>
#include <string>
#include "WebView2.h"
#include <wrl.h>
#pragma comment(lib,"ole32.lib")
#pragma comment(lib,"shlwapi.lib")
#include <wininet.h>
#pragma comment(lib,"shell32.lib")
#pragma comment(lib,"wininet.lib")
#include <mmsystem.h>
#pragma comment(lib,"winmm.lib")
#pragma comment(lib,"advapi32.lib")
#pragma comment(lib,"d2d1.lib")
#pragma comment(lib,"dwrite.lib")
#include <wrl/client.h>
using Microsoft::WRL::ComPtr;
static ComPtr<ID3D11Device> device;
static ComPtr<ID3D11DeviceContext> context;
static ComPtr<IDXGISwapChain> swap;
static ComPtr<ID3D11RenderTargetView> target;
static ComPtr<ID2D1Factory> factory;
static ComPtr<IDWriteFactory> fonts;
static ComPtr<ID2D1RenderTarget> ui;
static ComPtr<ID2D1SolidColorBrush> brush;
static int page=0, selected=0, media=0, control=0, profile=1;
static bool center=false, full=false;
static wchar_t browserInput[512]=L""; static HWND webWindow=nullptr,webAddress=nullptr;static ComPtr<ICoreWebView2Controller> webController;static ComPtr<ICoreWebView2> webView;static std::wstring pendingUrl;
static void webLayout(){if(!webWindow)return;RECT r{};GetClientRect(webWindow,&r);MoveWindow(webAddress,12,10,r.right>260?r.right-260:100,30,TRUE);for(int i=0;i<3;i++)MoveWindow(GetDlgItem(webWindow,201+i),r.right-238+i*76,10,70,30,TRUE);if(webController){r.top=50;webController->put_Bounds(r);}}
static void webNavigate(){wchar_t buf[2048];GetWindowTextW(webAddress,buf,2048);std::wstring u=buf;if(u.empty())return;if(u.rfind(L"https://",0)!=0&&u.rfind(L"http://",0)!=0){if(u.find(L".")!=std::wstring::npos&&u.find(L" ")==std::wstring::npos)u=L"https://"+u;else{wchar_t e[8192];DWORD n=8192;if(FAILED(UrlEscapeW(buf,e,&n,URL_ESCAPE_SEGMENT_ONLY)))return;u=std::wstring(L"https://www.google.com/search?q=")+e;}}pendingUrl=u;if(webView)webView->Navigate(u.c_str());}
static LRESULT CALLBACK webProc(HWND h,UINT m,WPARAM w,LPARAM l){if(m==WM_SIZE){webLayout();return 0;}if(m==WM_COMMAND){switch(LOWORD(w)){case 201:webNavigate();break;case 202:if(webView)webView->GoBack();break;case 203:DestroyWindow(h);break;}return 0;}if(m==WM_DESTROY){if(webController)webController->Close();webView.Reset();webController.Reset();HWND parent=GetParent(h);webWindow=nullptr;webAddress=nullptr;if(parent)SetFocus(parent);return 0;}return DefWindowProcW(h,m,w,l);}
static void openWeb(HWND owner,const wchar_t* url){if(webWindow){SetWindowTextW(webAddress,url);webNavigate();ShowWindow(webWindow,SW_SHOW);return;}WNDCLASSW wc{};wc.hInstance=GetModuleHandleW(nullptr);wc.lpfnWndProc=webProc;wc.lpszClassName=L"massPS5Browser";wc.hCursor=LoadCursorW(nullptr,IDC_ARROW);wc.hbrBackground=(HBRUSH)(COLOR_WINDOW+1);RegisterClassW(&wc);RECT bounds{};GetClientRect(owner,&bounds);webWindow=CreateWindowW(wc.lpszClassName,L"massPS5 Browser",WS_CHILD|WS_VISIBLE|WS_CLIPCHILDREN|WS_CLIPSIBLINGS,0,0,bounds.right,bounds.bottom,owner,nullptr,wc.hInstance,nullptr);if(!webWindow)return;webAddress=CreateWindowExW(WS_EX_CLIENTEDGE,L"EDIT",url,WS_CHILD|WS_VISIBLE|ES_AUTOHSCROLL,0,0,100,30,webWindow,nullptr,wc.hInstance,nullptr);const wchar_t* labels[]={L"Go",L"Back",L"Close"};for(int i=0;i<3;i++)CreateWindowW(L"BUTTON",labels[i],WS_CHILD|WS_VISIBLE,0,0,70,30,webWindow,(HMENU)(INT_PTR)(201+i),wc.hInstance,nullptr);webLayout();pendingUrl=url;HWND host=webWindow;wchar_t data[MAX_PATH];DWORD n=GetEnvironmentVariableW(L"LOCALAPPDATA",data,MAX_PATH);std::wstring folder=(n&&n<MAX_PATH)?std::wstring(data)+L"\\massPS5\\Browser":L"massPS5Browser";
 HRESULT hr=CreateCoreWebView2EnvironmentWithOptions(nullptr,folder.c_str(),nullptr,Microsoft::WRL::Callback<ICoreWebView2CreateCoreWebView2EnvironmentCompletedHandler>([host](HRESULT result,ICoreWebView2Environment* env)->HRESULT{if(host!=webWindow)return S_OK;if(FAILED(result)||!env){MessageBoxW(host,L"Install Microsoft WebView2 Runtime to use the embedded browser.",L"massPS5 Browser",MB_OK);return S_OK;}return env->CreateCoreWebView2Controller(host,Microsoft::WRL::Callback<ICoreWebView2CreateCoreWebView2ControllerCompletedHandler>([host](HRESULT result,ICoreWebView2Controller* c)->HRESULT{if(host!=webWindow||FAILED(result)||!c)return S_OK;webController=c;c->get_CoreWebView2(webView.GetAddressOf());webLayout();c->put_IsVisible(TRUE);if(webView){EventRegistrationToken token{};webView->add_NewWindowRequested(Microsoft::WRL::Callback<ICoreWebView2NewWindowRequestedEventHandler>([](ICoreWebView2*,ICoreWebView2NewWindowRequestedEventArgs* args)->HRESULT{LPWSTR uri=nullptr;args->get_Uri(&uri);args->put_Handled(TRUE);if(uri){if(webView)webView->Navigate(uri);CoTaskMemFree(uri);}return S_OK;}).Get(),&token);webView->Navigate(pendingUrl.c_str());}return S_OK;}).Get());}).Get());if(FAILED(hr))MessageBoxW(host,L"WebView2 Runtime is required.",L"massPS5 Browser",MB_OK);}
static int game=-1,score=0; static float gx=640,gy=550,bx=640,by=350,vx=240,vy=-230,gameTime=0; static bool gameOver=false; static int detail=-1; static bool notifications=true; static int appRow=0;
static bool music=false; 
static bool plusActive=false, soundEnabled=true; static int topFocus=-1, settingsRow=0, profileTab=0; static wchar_t userName[64]=L"massPS5"; static bool extraUser=false; static wchar_t draftName[64]={}; static bool nameError=false; static bool deleteConfirm=false,deleteError=false;
static void clickSound(WPARAM key){
 if(!soundEnabled)return;
 struct Wave { char riff[4]; DWORD size; char wave[4],fmt[4]; DWORD fmtSize; WORD format,channels; DWORD rate,bytes; WORD align,bits; char data[4]; DWORD length; short pcm[9600]; };
 static Wave tones[3]{};static bool ready=false;
 if(!ready){for(int j=0;j<3;j++){auto& v=tones[j];memcpy(v.riff,"RIFF",4);memcpy(v.wave,"WAVE",4);memcpy(v.fmt,"fmt ",4);memcpy(v.data,"data",4);v.size=sizeof(Wave)-8;v.fmtSize=16;v.format=1;v.channels=1;v.rate=48000;v.bytes=96000;v.align=2;v.bits=16;v.length=sizeof(v.pcm);
 for(int i=0;i<9600;i++){float t=i/48000.f;float f=j==0?720.f:j==1?940.f:480.f;float env=fminf(1,t/.008f)*expf(-t*(j==0?42.f:22.f));v.pcm[i]=(short)(2300*env*(sinf(6.2831853f*f*t)+.27f*sinf(6.2831853f*f*1.5f*t)));}}ready=true;}
 int j=key==VK_RETURN?1:key==VK_ESCAPE?2:0;PlaySoundW(reinterpret_cast<LPCWSTR>(&tones[j]),nullptr,SND_MEMORY|SND_ASYNC|SND_NODEFAULT);
}
static HWAVEOUT ambientOut=nullptr;
static WAVEHDR ambientHeader{};
static std::vector<short> ambientPCM;
static void audio(bool on){
 if(on==music)return;music=on;
 if(!on){if(ambientOut){waveOutReset(ambientOut);waveOutUnprepareHeader(ambientOut,&ambientHeader,sizeof(ambientHeader));waveOutClose(ambientOut);ambientOut=nullptr;}return;}
 constexpr int rate=22050, seconds=32, count=rate*seconds;
 if(ambientPCM.empty()){
 ambientPCM.resize(count*2);
 const float notes[4][4]={{130.813f,196.f,261.626f,329.628f},{110.f,164.814f,220.f,261.626f},{87.307f,130.813f,174.614f,220.f},{98.f,146.832f,196.f,293.665f}};
 constexpr float tau=6.283185307f;
 for(int i=0;i<count;i++){float t=float(i)/rate;float sum=0;
 for(int c=0;c<4;c++){float d=t-c*8.f;while(d<0)d+=seconds;while(d>=seconds)d-=seconds;if(d>=12.f)continue;float env=sinf(3.14159265f*d/12.f);env*=env;
 for(int j=0;j<4;j++){float f=notes[c][j];sum+=env*(sinf(tau*f*d+.3f*sinf(tau*.13f*d))+ .22f*sinf(tau*2*f*d))*(j==0?1.f:.55f);}}
 float shimmer=.16f*sinf(tau*523.252f*t)*powf(.5f+.5f*cosf(tau*t/8.f),8.f);
 ambientPCM[2*i]=(short)(650*(sum+shimmer));ambientPCM[2*i+1]=(short)(650*(sum-shimmer));}
 }
 WAVEFORMATEX fmt{};fmt.wFormatTag=WAVE_FORMAT_PCM;fmt.nChannels=2;fmt.nSamplesPerSec=rate;fmt.wBitsPerSample=16;fmt.nBlockAlign=4;fmt.nAvgBytesPerSec=rate*4;
 if(waveOutOpen(&ambientOut,WAVE_MAPPER,&fmt,0,0,CALLBACK_NULL)!=MMSYSERR_NOERROR){ambientOut=nullptr;music=false;return;}
 ambientHeader={};ambientHeader.lpData=reinterpret_cast<LPSTR>(ambientPCM.data());ambientHeader.dwBufferLength=DWORD(ambientPCM.size()*sizeof(short));ambientHeader.dwFlags=WHDR_BEGINLOOP|WHDR_ENDLOOP;ambientHeader.dwLoops=0xffffffff;
 if(waveOutPrepareHeader(ambientOut,&ambientHeader,sizeof(ambientHeader))!=MMSYSERR_NOERROR){waveOutClose(ambientOut);ambientOut=nullptr;return;}
 if(waveOutWrite(ambientOut,&ambientHeader,sizeof(ambientHeader))!=MMSYSERR_NOERROR){waveOutUnprepareHeader(ambientOut,&ambientHeader,sizeof(ambientHeader));waveOutClose(ambientOut);ambientOut=nullptr;}
}
static RECT oldWindow{};
static ULONGLONG started=0;
static float focus=0, panel=0, fade=0, hue=0;
static int lastPage=-1,lastSelected=-1,lastMedia=-1,lastDetail=-1; static float detailAnim=1,screenAnim=1,tabAnim=0,rowAnim=0,mediaAnim=0;
static ULONGLONG lastFrame=0;
static void color(float r,float g,float b,float a=1){brush->SetColor(D2D1::ColorF(r,g,b,a));}
static void rect(float x,float y,float w,float h,float radius=0){ui->FillRoundedRectangle(D2D1::RoundedRect(D2D1::RectF(x,y,x+w,y+h),radius,radius),brush.Get());}
static void circle(float x,float y,float r){ui->FillEllipse(D2D1::Ellipse(D2D1::Point2F(x,y),r,r),brush.Get());}
static void label(const wchar_t* t,float x,float y,float w,float h,float size,bool middle=false){
 ComPtr<IDWriteTextFormat> f;if(FAILED(fonts->CreateTextFormat(L"Segoe UI",nullptr,DWRITE_FONT_WEIGHT_NORMAL,DWRITE_FONT_STYLE_NORMAL,DWRITE_FONT_STRETCH_NORMAL,size,L"en-us",f.GetAddressOf())))return;
 if(middle)f->SetTextAlignment(DWRITE_TEXT_ALIGNMENT_CENTER);
 ui->DrawText(t,(UINT32)wcslen(t),f.Get(),D2D1::RectF(x,y,x+w,y+h),brush.Get());
}
static void outline(float x,float y,float w,float h,float radius){ui->DrawRoundedRectangle(D2D1::RoundedRect(D2D1::RectF(x,y,x+w,y+h),radius,radius),brush.Get(),2);}
static void line(float x,float y,float a,float b,float w=2){ui->DrawLine(D2D1::Point2F(x,y),D2D1::Point2F(a,b),brush.Get(),w);}
static void ring(float x,float y,float r){ui->DrawEllipse(D2D1::Ellipse(D2D1::Point2F(x,y),r,r),brush.Get(),2);}
static void psMark(float x,float y,float k){
 auto old=D2D1::Matrix3x2F::Identity();ui->GetTransform(&old);
 auto aa=ui->GetAntialiasMode();ui->SetAntialiasMode(D2D1_ANTIALIAS_MODE_PER_PRIMITIVE);
 ui->SetTransform(D2D1::Matrix3x2F::Scale(k,k)*D2D1::Matrix3x2F::Translation(x,y)*old);
 color(1,1,1);
 ComPtr<ID2D1PathGeometry> g;ComPtr<ID2D1GeometrySink> p;
 if(SUCCEEDED(factory->CreatePathGeometry(g.GetAddressOf()))&&SUCCEEDED(g->Open(p.GetAddressOf()))){
 p->BeginFigure(D2D1::Point2F(-5,-25),D2D1_FIGURE_BEGIN_FILLED);
 p->AddBezier(D2D1::BezierSegment(D2D1::Point2F(16,-20),D2D1::Point2F(22,-17),D2D1::Point2F(22,-7)));
 p->AddBezier(D2D1::BezierSegment(D2D1::Point2F(22,3),D2D1::Point2F(15,5),D2D1::Point2F(9,1)));
 p->AddLine(D2D1::Point2F(9,-12));p->AddBezier(D2D1::BezierSegment(D2D1::Point2F(9,-16),D2D1::Point2F(4,-18),D2D1::Point2F(4,-13)));
 p->AddLine(D2D1::Point2F(4,24));p->AddLine(D2D1::Point2F(-5,21));p->EndFigure(D2D1_FIGURE_END_CLOSED);
 p->BeginFigure(D2D1::Point2F(-8,0),D2D1_FIGURE_BEGIN_FILLED);
 p->AddBezier(D2D1::BezierSegment(D2D1::Point2F(-38,8),D2D1::Point2F(-37,13),D2D1::Point2F(-16,17)));
 p->AddLine(D2D1::Point2F(-8,15));p->AddLine(D2D1::Point2F(-8,10));
 p->AddBezier(D2D1::BezierSegment(D2D1::Point2F(-25,13),D2D1::Point2F(-28,9),D2D1::Point2F(-8,5)));p->EndFigure(D2D1_FIGURE_END_CLOSED);
 p->BeginFigure(D2D1::Point2F(7,9),D2D1_FIGURE_BEGIN_FILLED);
 p->AddBezier(D2D1::BezierSegment(D2D1::Point2F(28,1),D2D1::Point2F(43,10),D2D1::Point2F(27,17)));
 p->AddLine(D2D1::Point2F(7,24));p->AddLine(D2D1::Point2F(7,18));
 p->AddBezier(D2D1::BezierSegment(D2D1::Point2F(32,10),D2D1::Point2F(22,9),D2D1::Point2F(7,14)));p->EndFigure(D2D1_FIGURE_END_CLOSED);
 if(SUCCEEDED(p->Close()))ui->FillGeometry(g.Get(),brush.Get());
 }
 ui->SetTransform(old);ui->SetAntialiasMode(aa);
}
static void glyph(int id,float x,float y,float scale=1){
 auto old=D2D1::Matrix3x2F::Identity();ui->GetTransform(&old);
 auto aa=ui->GetAntialiasMode();ui->SetAntialiasMode(D2D1_ANTIALIAS_MODE_PER_PRIMITIVE);
 ui->SetTransform(D2D1::Matrix3x2F::Scale(scale,scale)*D2D1::Matrix3x2F::Translation(x,y)*old);
 // Each icon is a single filled geometry; inner contours use alternate fill.
 static const wchar_t* paths[]={
 L"M -15 0 L 0 -14 L 15 0 L 11 3 L 11 14 L 3 14 L 3 5 L -3 5 L -3 14 L -11 14 L -11 3 Z",
 L"M -15 -12 L 8 -12 L 8 -8 L -11 -8 L -11 7 L -15 7 Z M -7 -5 L 15 -5 L 15 13 L -7 13 Z M -3 -1 L -3 9 L 11 9 L 11 -1 Z",
 L"M -13 9 C -8 4 -10 -7 -5 -10 C -3 -15 3 -15 5 -10 C 10 -7 8 4 13 9 Z M -4 12 C -3 17 3 17 4 12 Z",
 L"M -13 -12 C -22 -12 -22 2 -13 2 C -4 2 -4 -12 -13 -12 Z M 8 -12 C -1 -12 -1 2 8 2 C 17 2 17 -12 8 -12 Z M -22 13 C -22 1 -4 1 -4 13 Z M -1 13 C -1 1 17 1 17 13 Z",
 L"M -3 -14 L 13 -18 L 13 6 C 13 14 1 14 1 7 C 1 3 6 1 9 2 L 9 -9 L 1 -7 L 1 12 C 1 20 -12 20 -12 13 C -12 8 -7 6 -3 8 Z",
 L"M -15 -6 L -8 -6 L 2 -14 L 2 14 L -8 6 L -15 6 Z M 6 -9 C 15 -5 15 5 6 9 L 6 5 C 10 2 10 -2 6 -5 Z M 9 -15 C 24 -8 24 8 9 15 L 9 11 C 19 5 19 -5 9 -11 Z",
 L"M -10 -9 C -17 -9 -20 3 -18 10 C -16 16 -9 10 -5 5 L 5 5 C 9 10 16 16 18 10 C 20 3 17 -9 10 -9 Z M -12 -4 L -8 -4 L -8 -1 L -5 -1 L -5 3 L -8 3 L -8 6 L -12 6 L -12 3 L -15 3 L -15 -1 L -12 -1 Z M 8 -4 C 4 -4 4 2 8 2 C 12 2 12 -4 8 -4 Z M 13 1 C 9 1 9 7 13 7 C 17 7 17 1 13 1 Z",
 L"M 0 -15 C -10 -15 -10 -1 0 -1 C 10 -1 10 -15 0 -15 Z M -15 14 C -15 -3 15 -3 15 14 Z",
 L"M -2 -16 L 2 -16 L 2 1 L -2 1 Z M -7 -12 C -23 -3 -14 17 0 17 C 14 17 23 -3 7 -12 L 5 -8 C 17 -1 10 13 0 13 C -10 13 -17 -1 -5 -8 Z",
 L"M -4 -15 C -19 -15 -19 7 -4 7 C 0 7 2 6 4 4 L 14 14 L 17 11 L 7 1 C 13 -8 5 -15 -4 -15 Z M -4 -11 C 7 -11 7 3 -4 3 C -15 3 -15 -11 -4 -11 Z",
 L"M -3 -16 L 3 -16 L 5 -11 L 9 -9 L 14 -10 L 17 -4 L 13 0 L 13 4 L 16 8 L 12 13 L 7 12 L 3 16 L -3 16 L -5 11 L -9 9 L -14 10 L -17 4 L -13 0 L -13 -4 L -16 -8 L -12 -13 L -7 -12 Z M 0 -6 C -8 -6 -8 6 0 6 C 8 6 8 -6 0 -6 Z",
 L"M -14 -7 L -7 -7 C -7 -20 7 -20 7 -7 L 14 -7 L 16 15 L -16 15 Z M -4 -7 L 4 -7 C 4 -15 -4 -15 -4 -7 Z M -10 -3 L -12 11 L 12 11 L 10 -3 Z",
 L"M -14 -14 L -2 -14 L -2 -2 L -14 -2 Z M 2 -14 L 14 -14 L 14 -2 L 2 -2 Z M -14 2 L -2 2 L -2 14 L -14 14 Z M 2 2 L 14 2 L 14 14 L 2 14 Z",
 L"M -9 -15 L 16 0 L -9 15 Z M -5 -8 L -5 8 L 8 0 Z",
 L"M -5 -16 L 5 -16 L 5 -5 L 16 -5 L 16 5 L 5 5 L 5 16 L -5 16 L -5 5 L -16 5 L -16 -5 L -5 -5 Z",
 L"M 0 -16 C -22 -16 -22 16 0 16 C 22 16 22 -16 0 -16 Z M 0 -12 C 16 -12 16 12 0 12 C -16 12 -16 -12 0 -12 Z M -9 9 L -4 -4 L 12 -12 L 4 5 Z",
 L"M -17 -12 L 17 -12 L 17 3 L 13 3 L 13 -8 L -13 -8 L -13 8 L -2 8 L -2 12 L -17 12 Z M 0 0 L 18 0 L 18 14 L 0 14 Z M 9 3 C 3 3 3 11 9 11 C 15 11 15 3 9 3 Z",
 L"M -16 -14 L -8 -14 L -8 -6 L -16 -6 Z M -4 -14 L 4 -14 L 4 -6 L -4 -6 Z M 8 -14 L 16 -14 L 16 -6 L 8 -6 Z M -16 -2 L -8 -2 L -8 6 L -16 6 Z M -4 -2 L 4 -2 L 4 6 L -4 6 Z M 4 8 C 0 8 0 16 4 16 L 14 16 C 20 16 20 8 14 8 Z",
 L"M -16 -10 L -5 -15 L 7 -10 L -4 -5 Z M -16 0 L -5 -5 L 7 0 L -4 5 Z M -16 10 L -5 5 L 7 10 L -4 15 Z",
 L"M -15 -8 C -15 -19 15 -19 15 -8 L 15 7 C 15 18 -15 18 -15 7 Z M -10 -5 L -10 5 L 10 5 L 10 -5 Z"
 };
 int idx=id==23?13:id;if(idx<0||idx>=20)idx=12;
 ComPtr<ID2D1PathGeometry> g;ComPtr<ID2D1GeometrySink> p;
 if(SUCCEEDED(factory->CreatePathGeometry(g.GetAddressOf()))&&SUCCEEDED(g->Open(p.GetAddressOf()))){
 p->SetFillMode(D2D1_FILL_MODE_ALTERNATE);const wchar_t* q=paths[idx];bool open=false;
 auto num=[&](){while(*q==L' ')++q;wchar_t* e;float v=(float)wcstod(q,&e);q=e;return v;};
 auto pt=[&](){float a=num(),b=num();return D2D1::Point2F(a,b);};
 while(*q){wchar_t c=*q++;if(c==L'M'){if(open)p->EndFigure(D2D1_FIGURE_END_CLOSED);p->BeginFigure(pt(),D2D1_FIGURE_BEGIN_FILLED);open=true;}else if(c==L'L')p->AddLine(pt());else if(c==L'C'){auto a=pt(),b=pt(),c=pt();p->AddBezier(D2D1::BezierSegment(a,b,c));}else if(c==L'Z'&&open){p->EndFigure(D2D1_FIGURE_END_CLOSED);open=false;}}
 if(open)p->EndFigure(D2D1_FIGURE_END_CLOSED);if(SUCCEEDED(p->Close()))ui->FillGeometry(g.Get(),brush.Get());
 }
 ui->SetTransform(old);ui->SetAntialiasMode(aa);
}
static const wchar_t* games[]={L"PlayStation Store",L"Explore",L"Neon Runner",L"Pixel Breakout",L"Share Factory",L"Astro Dodge",L"PlayStation Plus",L"Remote Play",L"Media Gallery",L"Accessories",L"Game Library"};
static const wchar_t* symbols[]={L"\u25a3",L"\u2726",L"\u25b3",L"\u25c7",L"\u25a7",L"\u25a6"};
static const wchar_t* apps[]={L"Media Home",L"Music",L"Video",L"Gallery",L"Library",L"Settings"};
static const wchar_t* controls[]={L"Home",L"Switcher",L"Notifications",L"Game Base",L"Music",L"Sound",L"Accessories",L"Profile",L"Power"};
static void startGame(int id){game=id;score=0;gx=640;gy=550;bx=640;by=350;vx=240;vy=-230;gameTime=0;gameOver=false;}
static void drawGame(float dt){
 color(.025f,.035f,.07f);rect(0,0,1280,720);color(1,1,1);label(game==0?L"Neon Runner":game==1?L"Pixel Breakout":L"Astro Dodge",65,35,1100,60,36);
 if(!gameOver){gameTime+=dt;if(GetAsyncKeyState(VK_LEFT)&0x8000)gx-=dt*550;if(GetAsyncKeyState(VK_RIGHT)&0x8000)gx+=dt*550;gx=fmaxf(85,fminf(1195,gx));
 if(game==1){bx+=vx*dt;by+=vy*dt;if(bx<75||bx>1205){vx=-vx;bx=fmaxf(75,fminf(1205,bx));}if(by<125){by=125;vy=fabsf(vy);score++;}if(vy>0&&by>=535&&by<565&&fabsf(bx-gx)<85){vy=-fabsf(vy)*1.04f;by=534;vx+=(bx-gx)*2;}if(by>650)gameOver=true;}
 else {for(int i=0;i<5;i++){float y=fmodf(gameTime*(game==0?230:180)+i*137,650);float x=100+fmodf(i*271+floorf((gameTime*(game==0?230:180)+i*137)/650)*193,1080);if(fabsf(x-gx)<43&&fabsf(y-550)<34)gameOver=true;}score=(int)(gameTime*10);}}
 color(.12f,.18f,.28f);rect(60,110,1160,530,12);color(.25f,.85f,1);rect(gx-(game==1?75:24),550,game==1?150:48,18,8);
 if(game==1){color(1,.8f,.3f);circle(bx,by,12);}else for(int i=0;i<5;i++){float y=fmodf(gameTime*(game==0?230:180)+i*137,650);float x=100+fmodf(i*271+floorf((gameTime*(game==0?230:180)+i*137)/650)*193,1080);if(y>115&&y<630){color(game==0?1.f:.65f,.25f,.55f);rect(x-20,y-20,40,40,8);}}
 wchar_t buf[64];swprintf_s(buf,L"Score: %d",score);color(1,1,1);label(buf,900,40,300,50,26);label(L"Left / Right   Move     Enter   Restart     Esc   Exit",65,665,1150,40,20);if(gameOver){color(0,0,0,.75f);rect(0,220,1280,240);color(1,1,1);label(L"Game over",0,260,1280,70,48,true);label(L"Press Enter to restart",0,350,1280,50,26,true);}
}
static void draw(){
 if(!ui||!brush)return;
 auto sz=ui->GetSize();ui->BeginDraw();ui->SetTransform(D2D1::Matrix3x2F::Scale(sz.width/1280,sz.height/720));
 float t=float(GetTickCount64()-started)/1000;
 if(page==0&&t>14.0f)page=3;
 audio(page==2&&soundEnabled);
 ULONGLONG now=GetTickCount64();float dt=lastFrame?fminf(.05f,float(now-lastFrame)/1000):.016f;lastFrame=now;if(game>=0){drawGame(dt);ui->EndDraw();return;}
 if(lastPage!=page){fade=.65f;screenAnim=0;lastPage=page;} if(lastDetail!=detail){detailAnim=0;lastDetail=detail;} screenAnim=fminf(1,screenAnim+dt*2.8f);detailAnim=fminf(1,detailAnim+dt*3.2f);tabAnim+=(profileTab-tabAnim)*(1-expf(-dt*16));rowAnim+=(settingsRow-rowAnim)*(1-expf(-dt*18));mediaAnim+=(media-mediaAnim)*(1-expf(-dt*15));
 if(lastSelected!=selected||lastMedia!=media){lastSelected=selected;lastMedia=media;fade=fmaxf(fade,.12f);}
 fade=fmaxf(0,fade-dt*2.8f);
 panel+=(float(center)-panel)*(1-expf(-dt*13));
 hue+=(selected-hue)*(1-expf(-dt*7));
 ComPtr<ID2D1GradientStopCollection> stops;ComPtr<ID2D1LinearGradientBrush> bg;
 D2D1_GRADIENT_STOP gs[]={{0,D2D1::ColorF(0.10f,0.10f,0.14f)},{1,D2D1::ColorF(0.015f,0.02f,0.045f)}};
 if(page==2){gs[0].color=D2D1::ColorF(0.06f+hue*.018f,0.12f,0.23f);}
 if(SUCCEEDED(ui->CreateGradientStopCollection(gs,2,stops.GetAddressOf()))&&SUCCEEDED(ui->CreateLinearGradientBrush(D2D1::LinearGradientBrushProperties(D2D1::Point2F(0,0),D2D1::Point2F(1280,720)),stops.Get(),bg.GetAddressOf())))ui->FillRectangle(D2D1::RectF(0,0,1280,720),bg.Get());
 if(page!=2){
 if(page!=0||t<3||t>=7){for(int i=0;i<260;i++){float x=fmodf(i*137.31f+t*(4+i%7),1280);float y=fmodf(i*71.13f+20*sinf(t*.3f+i),720);if(y<0)y+=720;color(.95f,.82f,.61f,.035f+.22f*(1+sinf(i+t))*.5f);circle(x,y,.5f+(i%7)*.45f);}
 for(int i=0;i<35;i++){color(.95f,.78f,.62f,.006f);circle(140,0,35+i*12);}}
 color(1,1,1);
 if(page==0){if(t>=3&&t<7){color(0,0,0);rect(0,0,1280,720);color(1,1,1,fminf(1,fminf(t-3,7-t)));psMark(640,350,2.0f);}else if(t>=7&&t<11.5f){
 float u=t-7;float in=fminf(1,u/1.25f),out=fminf(1,(4.5f-u)/1.1f);
 float opacity=in*in*(3-2*in)*out*out*(3-2*out);
 float y=337+12*powf(1-in,3);
 color(0,0,0,.45f*opacity);rect(0,0,1280,720);
 color(.96f,.97f,1,opacity);label(L"Welcome to PS5",0,y,1280,70,30,true);
 }}
 else if(page==3){label(L"Press the PS button on your controller.",0,175,1280,50,25,true);ring(640,365,26);glyph(6,640,365,1.1f);label(L"Enter to continue",0,650,1280,40,18,true);}
 else if(page==4){color(.035f,.045f,.07f);rect(0,0,1280,720);color(1,1,1);label(L"Add User",100,90,1080,65,40);label(L"Enter a local user name",100,165,1080,50,25);color(.12f,.15f,.21f);rect(100,245,1080,75,8);color(.9f,.94f,1);outline(100,245,1080,75,8);label(draftName[0]?draftName:L"Type your name...",120,263,1040,50,28);color(.9f,.92f,.96f);rect(100,375,300,55,27);color(.05f,.07f,.1f);label(L"Create user",100,387,300,40,24,true);color(1,1,1);label(L"Enter  Confirm     Esc  Cancel     Backspace  Delete",100,620,1080,50,22);if(nameError){color(1,.45f,.4f);label(L"Enter a valid name or check local storage permissions.",100,455,1080,50,22);}}
 else {label(L"Welcome Back",0,100,1280,65,32,true);color(.75f,.75f,.8f);label(L"Who's using this controller?",0,165,1280,40,23,true);
 for(int i=0;i<(extraUser?3:2);i++){float x=535+i*210-(extraUser?105:0); color(.23f,.25f,.32f);circle(x,350,62);color(1,1,1);if(i==profile)ui->DrawEllipse(D2D1::Ellipse(D2D1::Point2F(x,350),72,72),brush.Get(),2);if(i==0){line(x-15,350,x+15,350,3);line(x,335,x,365,3);}else glyph(7,x,350,2.5f);label(i==0?L"Add User":i==1?L"massPS5":userName,x-90,430,180,40,22,true);}
 label(profile==2?L"Enter  Select     Delete  Remove user":L"Enter  Select",0,655,1280,40,18,true);if(deleteConfirm){color(0,0,0,.85f);rect(0,0,1280,720);color(.12f,.15f,.22f);rect(300,220,680,280,18);color(1,1,1);label(L"Delete local user?",300,250,680,65,36,true);label(userName,320,325,640,50,26,true);label(L"Enter  Delete     Esc  Cancel",300,425,680,45,23,true);}if(deleteError){color(1,.4f,.4f);label(L"Could not remove user from local storage.",0,580,1280,45,22,true);}}
 }else{
 color(1,1,1,media?.5f:1);label(L"Games",65,34,120,50,27);color(1,1,1,media?1:.5f);label(L"Media",180,34,120,50,27);color(1,1,1);rect(65+115*mediaAnim,70,78,2,1);
 color(1,1,1);glyph(9,974,49,.8f);glyph(10,1030,49,.8f);glyph(7,1086,49,.8f);if(topFocus>=0)ring(974+topFocus*56,49,22);SYSTEMTIME st;GetLocalTime(&st);wchar_t clock[16];wsprintfW(clock,L"%02u:%02u",st.wHour,st.wMinute);label(clock,1160,36,100,40,23);
 focus+=(selected-focus)*(1-expf(-dt*15));
 for(int i=0;i<(media?6:11);i++){float scale=1+.28f* (1-fminf(1,fabsf(i-focus)));float w=74+48*(scale-1)/.28f,x=32+i*76+48*fminf(1,fmaxf(0,i-focus)),y=90;
 color(i==0?.08f:.045f,i==0?.35f:.065f,i==0?.72f:.095f,.92f);rect(x,y,w,w,9);color(.9f,.94f,1);const int ids[]={11,15,6,13,18,19,14,23,16,6,17};if(!media&&i==6)color(1,.78f,.12f);const int mids[]={0,4,13,12,12,10};glyph((media?mids:ids)[i],x+w/2,y+w/2,w/65);if(i==selected)outline(x-4,y-4,w+8,w+8,15);}
 color(1,1,1);label((media?apps:games)[selected],32+selected*76+130,172,600,40,22);
 for(int i=0;i<18;i++){color(.08f,.32f,.42f,.065f);line(850+i*34,245,440+i*55,720,28);}
 for(int i=0;i<80;i++){color(.55f,.75f,.85f,.12f);circle(700+fmodf(i*137.3f,570),230+fmodf(i*73.2f,470),1+i%2);}
 color(1,1,1);label((media?apps:games)[selected],65,345,1100,90,56);color(.75f,.8f,.9f);label(selected==0?L"Discover":L"Activities",70,430,850,45,24);
 color(.9f,.92f,.96f);rect(70,505,220,52,26);color(.08f,.1f,.15f);label(L"Open",70,516,220,40,23,true);
 color(.8f,.85f,.95f);label(L"Tab  Games / Media     F2  Control Center     Esc  Switch user",65,665,1150,40,18);
 if(detail>=0){color(.025f,.035f,.06f,1);rect(0,0,1280,720);float offset=36*powf(1-detailAnim,3);ui->SetTransform(D2D1::Matrix3x2F::Translation(offset,0)*D2D1::Matrix3x2F::Scale(sz.width/1280,sz.height/720));color(1,1,1);label(detail==20?L"Profile":detail==21?L"Settings":detail==22?L"Browser":detail==30?L"System":detail==31?L"Storage":detail==32?L"Accessories":detail==33?L"Network":detail==34?L"Notifications":(media?apps:games)[detail],65,75,1150,80,48);color(.7f,.75f,.85f);if(detail==6&&!media){color(1,.78f,.12f);glyph(14,110,240,2);color(1,1,1);label(plusActive?L"Membership active":L"Free membership",165,210,1000,65,36);label(L"Local simulation - no Sony account or payment",165,285,1000,45,23);color(.9f,.92f,.96f);rect(165,370,420,60,30);color(.05f,.07f,.1f);label(plusActive?L"Activated":L"Activate for free",165,382,420,45,24,true);}else if(detail==20){color(.16f,.32f,.55f);circle(130,230,58);color(1,1,1);glyph(7,130,230,2.5f);label(profile==2?userName:L"massPS5",215,185,900,65,38);color(.65f,.8f,.7f);label(L"Local user",215,245,900,40,22);if(plusActive){color(1,.78f,.12f);glyph(14,420,260,.6f);}const wchar_t* tabs[]={L"Overview",L"Games",L"Friends",L"Shared"};for(int i=0;i<4;i++){color(1,1,1,i==profileTab?1:.55f);label(tabs[i],65+i*170,330,160,45,24);}color(1,1,1);rect(65+tabAnim*170,369,104-32*fmaxf(0,1-fabsf(tabAnim-1)),2,1);color(1,1,1);const wchar_t* info[]={L"About me",L"Game library",L"Friends",L"Media gallery"};label(info[profileTab],65,420,1000,50,30);color(.7f,.75f,.85f);label(profileTab==0?L"Local massPS5 profile":profileTab==1?L"No game activity recorded":profileTab==2?L"No friends added":L"No shared media",65,485,1100,50,24);}
 else if(detail==21){const wchar_t* rows[]={L"Users and Accounts",L"Sound",L"Screen and Video",L"System",L"Storage",L"Accessories",L"Network",L"Notifications"};const int icons[]={7,5,16,10,12,6,3,2};color(.25f,.28f,.34f);rect(65,145+rowAnim*59,1100,54,6);color(.8f,.85f,.92f);outline(65,145+rowAnim*59,1100,54,6);for(int i=0;i<8;i++){float y=145+i*59;color(1,1,1);glyph(icons[i],100,y+27,.8f);label(rows[i],140,y+10,700,45,24);label(i==0?L"Manage":i==1?(soundEnabled?L"On":L"Off"):i==2?(full?L"Fullscreen":L"Windowed"):i==3?L"Information":i==4?L"Disk space":i==5?L"Devices":i==6?L"Status":notifications?L"On":L"Off",850,y+12,280,40,20);}}
 else if(detail==30){SYSTEM_INFO si{};GetNativeSystemInfo(&si);MEMORYSTATUSEX ms{};ms.dwLength=sizeof(ms);GlobalMemoryStatusEx(&ms);wchar_t buf[160];swprintf_s(buf,L"Logical processors: %u     RAM: %.1f GB",si.dwNumberOfProcessors,double(ms.ullTotalPhys)/1073741824.0);label(L"massPS5  |  Windows native interface",65,180,1100,55,28);label(buf,65,245,1100,55,25);}
 else if(detail==31){ULARGE_INTEGER free{},total{},available{};wchar_t path[MAX_PATH];GetModuleFileNameW(nullptr,path,MAX_PATH);path[3]=0;wchar_t buf[160];if(GetDiskFreeSpaceExW(path,&available,&total,&free)&&total.QuadPart){swprintf_s(buf,L"Free: %.1f GB    Total: %.1f GB",double(free.QuadPart)/1073741824.0,double(total.QuadPart)/1073741824.0);label(buf,65,200,1100,55,28);color(.18f,.22f,.3f);rect(65,290,1000,25,8);color(.3f,.65f,1);rect(65,290,1000*(1-float(double(free.QuadPart)/total.QuadPart)),25,8);}else label(L"Disk information unavailable",65,200,1100,55,25);}
 else if(detail==32){label(L"Keyboard and mouse",65,180,1100,55,28);label(L"Enter: Open Windows device settings",65,255,1100,55,24);}
 else if(detail==33){DWORD flags=0;label(InternetGetConnectedState(&flags,0)?L"Windows reports a network connection":L"No network connection detected",65,180,1100,55,28);label(L"Enter: Open Windows network settings",65,255,1100,55,24);}
 else if(detail==34){label(notifications?L"Local notifications: On":L"Local notifications: Off",65,180,1100,55,28);label(L"Enter: Toggle preference",65,255,1100,55,24);}
 else if(detail==22){label(L"Enter a website address or search query",65,180,1100,50,28);color(.12f,.16f,.23f);rect(65,250,1150,70,12);color(1,1,1);outline(65,250,1150,70,12);label(browserInput[0]?browserInput:L"Search or enter URL...",85,270,1110,45,26);label(L"Enter  Open embedded browser",65,355,1100,50,24);label(L"Esc  Back    Backspace  Delete",65,420,1100,50,22);}
 else {const wchar_t* descriptions[]={L"Browse the official PlayStation Store in your browser",L"Open official PlayStation news",L"Original game not installed",L"Original game not installed",L"Open your Videos folder",L"Game not installed",L"Local membership",L"Open official Remote Play website",L"Open your Pictures folder",L"Manage Windows devices",L"Open your local game library folder"};label(media?L"Open the corresponding Windows media folder or settings":descriptions[detail],65,180,1100,60,25);label(L"Enter  Open",65,280,1100,50,24);}label(L"Esc  Back",65,660,1100,40,20);ui->SetTransform(D2D1::Matrix3x2F::Scale(sz.width/1280,sz.height/720));color(.025f,.035f,.06f,powf(1-detailAnim,2));rect(0,0,1280,720);}
 if(panel>.005f){color(0,0,0,.68f*panel);rect(0,0,1280,720);ui->SetTransform(D2D1::Matrix3x2F::Translation(0, (1-panel)*180)*D2D1::Matrix3x2F::Scale(sz.width/1280,sz.height/720));for(int i=0;i<3;i++){color(.13f,.15f,.2f);rect(65+i*265,305,245,250,14);color(1,1,1);label(i==0?L"Official news":i==1?L"Recent activity":L"Welcome",80+i*265,490,220,50,22);}
 color(.045f,.05f,.07f,.98f);rect(0,590,1280,130);
 for(int i=0;i<9;i++){float x=100+i*130;color(1,1,1);if(i==control){color(.27f,.3f,.38f);circle(x,635,28);color(1,1,1);}glyph(i,x,635,1.15f);}
 label(controls[control],0,675,1280,40,20,true);}
 }
 ui->SetTransform(D2D1::Matrix3x2F::Scale(sz.width/1280,sz.height/720));if(fade>0||screenAnim<1){color(0,0,0,fmaxf(fade*fade,powf(1-screenAnim,2)));rect(0,0,1280,720);}
 ui->EndDraw();
}
static bool resize(UINT w,UINT h){
 if(!swap||!w||!h)return false;
 brush.Reset();ui.Reset();context->OMSetRenderTargets(0,nullptr,nullptr);target.Reset();
 if(FAILED(swap->ResizeBuffers(0,w,h,DXGI_FORMAT_UNKNOWN,0)))return false;
 ComPtr<ID3D11Texture2D> buffer;
 if(FAILED(swap->GetBuffer(0,IID_PPV_ARGS(buffer.GetAddressOf())))||FAILED(device->CreateRenderTargetView(buffer.Get(),nullptr,target.GetAddressOf())))return false;
 ComPtr<IDXGISurface> surface;if(FAILED(buffer.As(&surface)))return false;
 auto props=D2D1::RenderTargetProperties(D2D1_RENDER_TARGET_TYPE_DEFAULT,D2D1::PixelFormat(DXGI_FORMAT_B8G8R8A8_UNORM,D2D1_ALPHA_MODE_IGNORE),96,96);
 return SUCCEEDED(factory->CreateDxgiSurfaceRenderTarget(surface.Get(),&props,ui.GetAddressOf()))&&SUCCEEDED(ui->CreateSolidColorBrush(D2D1::ColorF(1,1,1),brush.GetAddressOf()));
}
static LRESULT CALLBACK proc(HWND h,UINT m,WPARAM w,LPARAM l){
 if(m==WM_DESTROY){audio(false);PostQuitMessage(0);return 0;}
 if(m==WM_SIZE&&swap&&w!=SIZE_MINIMIZED){resize(LOWORD(l),HIWORD(l));if(webWindow)MoveWindow(webWindow,0,0,LOWORD(l),HIWORD(l),TRUE);return 0;}
 if(m==WM_CHAR&&page==4){size_t n=wcslen(draftName);if(w==8){if(n)draftName[n-1]=0;}else if(w>=32&&w!=127&&n<63){draftName[n]=(wchar_t)w;draftName[n+1]=0;}nameError=false;return 0;}
 if(m==WM_CHAR&&page==2&&detail==22){size_t n=wcslen(browserInput);if(w==8){if(n)browserInput[n-1]=0;}else if(w>=32&&w!=127&&n<511){browserInput[n]=(wchar_t)w;browserInput[n+1]=0;}return 0;}if(m==WM_KEYDOWN){if(page==2&&detail==22&&w==VK_RETURN){if(browserInput[0]){std::wstring url=browserInput;if(url.rfind(L"https://",0)!=0&&url.rfind(L"http://",0)!=0){if(url.find(L".")!=std::wstring::npos&&url.find(L" ")==std::wstring::npos)url=L"https://"+url;else{wchar_t escaped[4096];DWORD len=4096;if(SUCCEEDED(UrlEscapeW(browserInput,escaped,&len,URL_ESCAPE_SEGMENT_ONLY)))url=std::wstring(L"https://www.google.com/search?q=")+escaped;else return 0;}}openWeb(h,url.c_str());}return 0;}if(game>=0){if(w==VK_ESCAPE){game=-1;detail=-1;}else if(w==VK_RETURN)startGame(game);return 0;}
 if(page==4){if(w==VK_ESCAPE){page=1;profile=0;return 0;}if(w==VK_RETURN){size_t n=wcslen(draftName);while(n&&draftName[n-1]==L' ')draftName[--n]=0;const wchar_t* name=draftName;while(*name==L' ')++name;if(!*name){nameError=true;return 0;}HKEY key;if(RegCreateKeyExW(HKEY_CURRENT_USER,L"Software\\massPS5",0,nullptr,0,KEY_SET_VALUE,nullptr,&key,nullptr)!=ERROR_SUCCESS){nameError=true;return 0;}LONG result=RegSetValueExW(key,L"UserName",0,REG_SZ,reinterpret_cast<const BYTE*>(name),DWORD((wcslen(name)+1)*sizeof(wchar_t)));RegCloseKey(key);if(result!=ERROR_SUCCESS){nameError=true;return 0;}wcscpy_s(userName,64,name);extraUser=true;profile=2;page=1;clickSound(w);return 0;}return 0;}

 if(w==VK_LEFT||w==VK_RIGHT||w==VK_RETURN||w==VK_TAB||w==VK_F2||w==VK_ESCAPE)clickSound(w);
 if(w==VK_F11){if(!full){GetWindowRect(h,&oldWindow);MONITORINFO mi{sizeof(MONITORINFO)};GetMonitorInfoW(MonitorFromWindow(h,MONITOR_DEFAULTTONEAREST),&mi);SetWindowLongPtrW(h,GWL_STYLE,WS_POPUP|WS_VISIBLE);SetWindowPos(h,HWND_TOP,mi.rcMonitor.left,mi.rcMonitor.top,mi.rcMonitor.right-mi.rcMonitor.left,mi.rcMonitor.bottom-mi.rcMonitor.top,SWP_FRAMECHANGED);}else{SetWindowLongPtrW(h,GWL_STYLE,WS_OVERLAPPEDWINDOW|WS_VISIBLE);SetWindowPos(h,nullptr,oldWindow.left,oldWindow.top,oldWindow.right-oldWindow.left,oldWindow.bottom-oldWindow.top,SWP_FRAMECHANGED|SWP_NOZORDER);}full=!full;return 0;}
 if(page==0){page=3;return 0;}if(page==3){if(w==VK_RETURN||w==VK_SPACE)page=1;return 0;}
 if(page==1){if(deleteConfirm){if(w==VK_ESCAPE){deleteConfirm=false;return 0;}if(w==VK_RETURN){HKEY k;LONG rc=RegOpenKeyExW(HKEY_CURRENT_USER,L"Software\\massPS5",0,KEY_SET_VALUE,&k);if(rc==ERROR_SUCCESS){rc=RegDeleteValueW(k,L"UserName");RegCloseKey(k);}if(rc==ERROR_SUCCESS||rc==ERROR_FILE_NOT_FOUND){extraUser=false;wcscpy_s(userName,64,L"massPS5");profile=1;detail=-1;deleteError=false;}else deleteError=true;deleteConfirm=false;}return 0;}if(w==VK_DELETE&&profile==2&&extraUser){deleteConfirm=true;deleteError=false;return 0;}int count=extraUser?3:2;if(w==VK_LEFT)profile=(profile+count-1)%count;if(w==VK_RIGHT)profile=(profile+1)%count;if(w==VK_RETURN){detail=-1;center=false;topFocus=-1;if(profile==0){page=4;draftName[0]=0;nameError=false;SetFocus(h);}else page=2;}if(w==VK_ESCAPE)DestroyWindow(h);return 0;}
 if(w==VK_F2){center=!center;return 0;}
 if(w==VK_ESCAPE){if(center)center=false;else if(detail>=30&&detail<=34){detail=21;}else if(detail>=0){detail=-1;fade=.35f;}else {page=1;topFocus=-1;detail=-1;center=false;}return 0;}
 if(center){if(w==VK_LEFT)control=(control+8)%9;if(w==VK_RIGHT)control=(control+1)%9;if(w==VK_RETURN){if(control==8)DestroyWindow(h);else if(control==7){detail=20;center=false;}else if(control==0)center=false;}return 0;}
 if(detail>=0){if(detail>=30&&detail<=34){if(w==VK_RETURN){if(detail==32)ShellExecuteW(h,L"open",L"ms-settings:connecteddevices",nullptr,nullptr,SW_SHOWNORMAL);if(detail==33)ShellExecuteW(h,L"open",L"ms-settings:network-status",nullptr,nullptr,SW_SHOWNORMAL);if(detail==34){notifications=!notifications;HKEY k;if(RegCreateKeyExW(HKEY_CURRENT_USER,L"Software\\massPS5",0,nullptr,0,KEY_SET_VALUE,nullptr,&k,nullptr)==ERROR_SUCCESS){DWORD v=notifications;RegSetValueExW(k,L"Notifications",0,REG_DWORD,reinterpret_cast<const BYTE*>(&v),sizeof(v));RegCloseKey(k);}}}return 0;}if(detail==20){if(w==VK_LEFT)profileTab=(profileTab+3)%4;if(w==VK_RIGHT)profileTab=(profileTab+1)%4;return 0;}if(detail==21){if(w==VK_UP)settingsRow=(settingsRow+7)%8;if(w==VK_DOWN)settingsRow=(settingsRow+1)%8;if(w==VK_RETURN){if(settingsRow==1){soundEnabled=!soundEnabled;HKEY k;if(RegCreateKeyExW(HKEY_CURRENT_USER,L"Software\\massPS5",0,nullptr,0,KEY_SET_VALUE,nullptr,&k,nullptr)==ERROR_SUCCESS){DWORD v=soundEnabled;RegSetValueExW(k,L"Sound",0,REG_DWORD,reinterpret_cast<const BYTE*>(&v),sizeof(v));RegCloseKey(k);}}if(settingsRow==2)SendMessageW(h,WM_KEYDOWN,VK_F11,0);if(settingsRow==0){detail=-1;page=1;}if(settingsRow>=3)detail=30+settingsRow-3;}return 0;}if(detail==6&&!media&&w==VK_RETURN){plusActive=true;HKEY key;if(RegCreateKeyExW(HKEY_CURRENT_USER,L"Software\\massPS5",0,nullptr,0,KEY_SET_VALUE,nullptr,&key,nullptr)==ERROR_SUCCESS){DWORD value=1;RegSetValueExW(key,L"Plus",0,REG_DWORD,reinterpret_cast<const BYTE*>(&value),sizeof(value));RegCloseKey(key);}}else if(w==VK_RETURN&&detail<20){const wchar_t* dest=nullptr;if(media){const wchar_t* d[]={L"shell:My Video",L"shell:My Music",L"shell:My Video",L"shell:My Pictures",L"shell:Libraries",L"ms-settings:"};dest=d[detail];}else{const wchar_t* d[]={L"https://store.playstation.com/",L"https://blog.playstation.com/",nullptr,nullptr,L"shell:My Video",nullptr,nullptr,L"https://remoteplay.dl.playstation.net/remoteplay/",L"shell:My Pictures",L"ms-settings:connecteddevices",L"shell:Games"};dest=d[detail];}if(dest)ShellExecuteW(h,L"open",dest,nullptr,nullptr,SW_SHOWNORMAL);}return 0;}if(w==VK_UP){if(topFocus<0)topFocus=0;return 0;}if(w==VK_DOWN){topFocus=-1;return 0;}if(topFocus>=0){if(w==VK_LEFT)topFocus=(topFocus+2)%3;if(w==VK_RIGHT)topFocus=(topFocus+1)%3;if(w==VK_RETURN){detail=topFocus==0?22:topFocus==1?21:20;topFocus=-1;}return 0;}if(w==VK_RETURN){if(!media&&(selected==2||selected==3||selected==5)){startGame(selected==2?0:selected==3?1:2);return 0;}detail=selected;fade=.35f;return 0;}if(w==VK_TAB){media=1-media;selected=0;focus=0;topFocus=-1;}if(w==VK_LEFT)selected=(selected+(media?5:10))%(media?6:11);if(w==VK_RIGHT)selected=(selected+1)%(media?6:11);return 0;
 }
 return DefWindowProcW(h,m,w,l);
}
int WINAPI wWinMain(HINSTANCE instance,HINSTANCE,PWSTR,int show){
 CoInitializeEx(nullptr,COINIT_APARTMENTTHREADED);DWORD value=0,bytes=sizeof(value);if(RegGetValueW(HKEY_CURRENT_USER,L"Software\\massPS5",L"Plus",RRF_RT_REG_DWORD,nullptr,&value,&bytes)==ERROR_SUCCESS)plusActive=value!=0;
 DWORD userBytes=sizeof(userName);if(RegGetValueW(HKEY_CURRENT_USER,L"Software\\massPS5",L"UserName",RRF_RT_REG_SZ,nullptr,userName,&userBytes)==ERROR_SUCCESS&&userName[0])extraUser=true;
 DWORD soundValue=1,soundBytes=sizeof(soundValue);if(RegGetValueW(HKEY_CURRENT_USER,L"Software\\massPS5",L"Sound",RRF_RT_REG_DWORD,nullptr,&soundValue,&soundBytes)==ERROR_SUCCESS)soundEnabled=soundValue!=0;
 DWORD nv=1,nb=sizeof(nv);if(RegGetValueW(HKEY_CURRENT_USER,L"Software\\massPS5",L"Notifications",RRF_RT_REG_DWORD,nullptr,&nv,&nb)==ERROR_SUCCESS)notifications=nv!=0;
 WNDCLASSW wc{};wc.hInstance=instance;wc.lpfnWndProc=proc;wc.lpszClassName=L"massPS5";wc.hCursor=LoadCursorW(nullptr,IDC_ARROW);wc.hIcon=LoadIconW(instance,MAKEINTRESOURCEW(101));
 if(!RegisterClassW(&wc))return 1;
 HWND h=CreateWindowW(wc.lpszClassName,L"massPS5 - Interface Preview",WS_OVERLAPPEDWINDOW|WS_CLIPCHILDREN,CW_USEDEFAULT,CW_USEDEFAULT,1280,720,nullptr,nullptr,instance,nullptr);
 if(!h)return 1;SendMessageW(h,WM_SETICON,ICON_SMALL,(LPARAM)LoadIconW(instance,MAKEINTRESOURCEW(101)));
 DXGI_SWAP_CHAIN_DESC sd{};sd.BufferCount=2;sd.BufferDesc.Format=DXGI_FORMAT_B8G8R8A8_UNORM;sd.BufferUsage=DXGI_USAGE_RENDER_TARGET_OUTPUT;sd.OutputWindow=h;sd.SampleDesc.Count=1;sd.Windowed=TRUE;sd.SwapEffect=DXGI_SWAP_EFFECT_DISCARD;
 HRESULT hr=D3D11CreateDeviceAndSwapChain(nullptr,D3D_DRIVER_TYPE_HARDWARE,nullptr,D3D11_CREATE_DEVICE_BGRA_SUPPORT,nullptr,0,D3D11_SDK_VERSION,&sd,swap.GetAddressOf(),device.GetAddressOf(),nullptr,context.GetAddressOf());
 if(FAILED(hr)){MessageBoxW(h,L"Direct3D initialization failed.",L"massPS5",MB_ICONERROR);return 1;}
 if(FAILED(D2D1CreateFactory(D2D1_FACTORY_TYPE_SINGLE_THREADED,factory.GetAddressOf()))||FAILED(DWriteCreateFactory(DWRITE_FACTORY_TYPE_SHARED,__uuidof(IDWriteFactory),reinterpret_cast<IUnknown**>(fonts.GetAddressOf()))))return 1;started=GetTickCount64();
 RECT r{};GetClientRect(h,&r);if(!resize(r.right,r.bottom))return 1;
 ShowWindow(h,show);MSG msg{};
 for(;;){while(PeekMessageW(&msg,nullptr,0,0,PM_REMOVE)){if(msg.message==WM_QUIT)return 0;if(webWindow&&msg.message==WM_KEYDOWN&&msg.wParam==VK_ESCAPE&&(msg.hwnd==webWindow||IsChild(webWindow,msg.hwnd))){DestroyWindow(webWindow);continue;}if(webWindow&&msg.hwnd==webAddress&&msg.message==WM_KEYDOWN&&msg.wParam==VK_RETURN){webNavigate();continue;}TranslateMessage(&msg);DispatchMessageW(&msg);}
 if(webWindow||IsIconic(h)||!target||!ui){Sleep(15);continue;}
 const float color[]={0.025f,0.035f,0.065f,1};context->ClearRenderTargetView(target.Get(),color);
 draw();hr=swap->Present(1,0);if(FAILED(hr))return 1;if(hr==DXGI_STATUS_OCCLUDED)Sleep(50);
 }
}
