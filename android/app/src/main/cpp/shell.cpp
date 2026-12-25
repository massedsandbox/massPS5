#include <jni.h>
#include <cmath>
#include <cwchar>
#include <ctime>
#include <chrono>
#include <string>
#include <vector>
#include <algorithm>
using ULONGLONG=unsigned long long;
static JNIEnv* env;static jobject view;static jclass cls;static jmethodID mColor,mRect,mCircle,mLabel,mOutline,mLine,mGlyph,mAudio,mClick,mAction;
static bool leftHeld=false,rightHeld=false;
enum {VK_LEFT=21,VK_RIGHT=22};
static int GetAsyncKeyState(int k){return (k==VK_LEFT?leftHeld:rightHeld)?0x8000:0;}
static ULONGLONG GetTickCount(){return std::chrono::duration_cast<std::chrono::milliseconds>(std::chrono::steady_clock::now().time_since_epoch()).count();}
static int page=0, selected=0, media=0, control=0, profile=1;
static bool center=false, full=false;
static int game=-1,score=0; static float gx=640,gy=550,bx=640,by=350,vx=240,vy=-230,gameTime=0; static bool gameOver=false; static int detail=-1; static bool notifications=true; static int appRow=0;
static bool music=false; 
static bool plusActive=false, soundEnabled=true; static int topFocus=-1, settingsRow=0, profileTab=0; static wchar_t userName[64]=L"massPS5"; static bool extraUser=false; static wchar_t draftName[64]={}; static bool nameError=false; static bool deleteConfirm=false,deleteError=false;

static ULONGLONG started=0;
static float focus=0, panel=0, fade=0, hue=0;
static int lastPage=-1,lastSelected=-1,lastMedia=-1,lastDetail=-1; static float detailAnim=1,screenAnim=1,tabAnim=0,rowAnim=0,mediaAnim=0;
static ULONGLONG lastFrame=0;

static float offsetX=0,offsetY=0;
static void color(float r,float g,float b,float a=1){env->CallVoidMethod(view,mColor,r,g,b,a);}
static void rect(float x,float y,float w,float h,float radius=0){env->CallVoidMethod(view,mRect,x+offsetX,y+offsetY,w,h,radius);}
static void circle(float x,float y,float r){env->CallVoidMethod(view,mCircle,x+offsetX,y+offsetY,r);}
static jstring js(const wchar_t* t){std::vector<jchar> v;for(;*t;t++){unsigned u=*t;if(u<=65535)v.push_back(u);else{u-=65536;v.push_back(0xd800+(u>>10));v.push_back(0xdc00+(u&1023));}}return env->NewString(v.data(),v.size());}
static void label(const wchar_t* t,float x,float y,float w,float h,float size,bool middle=false){auto s=js(t);env->CallVoidMethod(view,mLabel,s,x+offsetX,y+offsetY,w,h,size,(jboolean)middle);env->DeleteLocalRef(s);}
static void outline(float x,float y,float w,float h,float radius){env->CallVoidMethod(view,mOutline,x+offsetX,y+offsetY,w,h,radius);}
static void line(float x,float y,float a,float b,float w=2){env->CallVoidMethod(view,mLine,x+offsetX,y+offsetY,a+offsetX,b+offsetY,w);}
static void ring(float x,float y,float r){outline(x-r,y-r,2*r,2*r,r);}
static void glyph(int id,float x,float y,float scale=1){env->CallVoidMethod(view,mGlyph,id,x+offsetX,y+offsetY,scale);}
static void psMark(float x,float y,float k){glyph(99,x,y,k);}
static void audio(bool on){if(on!=music){music=on;env->CallVoidMethod(view,mAudio,(jboolean)on);}}
static void action(int k){env->CallVoidMethod(view,mAction,k);}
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
 wchar_t buf[64];swprintf(buf,sizeof(buf)/sizeof(buf[0]),L"Score: %d",score);color(1,1,1);label(buf,900,40,300,50,26);label(L"Left / Right   Move     Enter   Restart     Esc   Exit",65,665,1150,40,20);if(gameOver){color(0,0,0,.75f);rect(0,220,1280,240);color(1,1,1);label(L"Game over",0,260,1280,70,48,true);label(L"Press Enter to restart",0,350,1280,50,26,true);}
}
static void draw(){
 offsetX=offsetY=0;float t=float(GetTickCount()-started)/1000;
 if(page==0&&t>14.0f)page=3;
 audio(page==2&&soundEnabled);
 ULONGLONG now=GetTickCount();float dt=lastFrame?fminf(.05f,float(now-lastFrame)/1000):.016f;lastFrame=now;if(game>=0){drawGame(dt);return;}
 if(lastPage!=page){fade=.65f;screenAnim=0;lastPage=page;} if(lastDetail!=detail){detailAnim=0;lastDetail=detail;} screenAnim=fminf(1,screenAnim+dt*2.8f);detailAnim=fminf(1,detailAnim+dt*3.2f);tabAnim+=(profileTab-tabAnim)*(1-expf(-dt*16));rowAnim+=(settingsRow-rowAnim)*(1-expf(-dt*18));mediaAnim+=(media-mediaAnim)*(1-expf(-dt*15));
 if(lastSelected!=selected||lastMedia!=media){lastSelected=selected;lastMedia=media;fade=fmaxf(fade,.12f);}
 fade=fmaxf(0,fade-dt*2.8f);
 panel+=(float(center)-panel)*(1-expf(-dt*13));
 hue+=(selected-hue)*(1-expf(-dt*7));
 for(int y=0;y<720;y+=12){float f=y/720.f;color((page==2?.08f:.10f)*(1-f)+.015f*f,(page==2?.12f:.10f)*(1-f)+.02f*f,(page==2?.23f:.14f)*(1-f)+.045f*f);rect(0,y,1280,12);}
 if(page!=2){
 if(page!=0||t<3||t>=7){for(int i=0;i<36;i++){float x=fmodf(i*137.31f+t*(4+i%7),1280);float y=fmodf(i*71.13f+20*sinf(t*.3f+i),720);if(y<0)y+=720;color(.95f,.82f,.61f,.035f+.22f*(1+sinf(i+t))*.5f);circle(x,y,.5f+(i%7)*.45f);}
 for(int i=0;i<0;i++){color(.95f,.78f,.62f,.006f);circle(140,0,35+i*12);}}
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
 for(int i=0;i<(extraUser?3:2);i++){float x=535+i*210-(extraUser?105:0); color(.23f,.25f,.32f);circle(x,350,62);color(1,1,1);if(i==profile)ring(x,350,72);if(i==0){line(x-15,350,x+15,350,3);line(x,335,x,365,3);}else glyph(7,x,350,2.5f);label(i==0?L"Add User":i==1?L"massPS5":userName,x-90,430,180,40,22,true);}
 label(profile==2?L"Enter  Select     Delete  Remove user":L"Enter  Select",0,655,1280,40,18,true);if(deleteConfirm){color(0,0,0,.85f);rect(0,0,1280,720);color(.12f,.15f,.22f);rect(300,220,680,280,18);color(1,1,1);label(L"Delete local user?",300,250,680,65,36,true);label(userName,320,325,640,50,26,true);label(L"Enter  Delete     Esc  Cancel",300,425,680,45,23,true);}if(deleteError){color(1,.4f,.4f);label(L"Could not remove user from local storage.",0,580,1280,45,22,true);}}
 }else{
 color(1,1,1,media?.5f:1);label(L"Games",65,34,120,50,27);color(1,1,1,media?1:.5f);label(L"Media",180,34,120,50,27);color(1,1,1);rect(65+115*mediaAnim,70,78,2,1);
 color(1,1,1);glyph(10,1030,49,.8f);glyph(7,1086,49,.8f);if(topFocus>=0)ring(1030+topFocus*56,49,22);wchar_t clock[16];time_t raw=time(nullptr);tm local{};localtime_r(&raw,&local);wcsftime(clock,16,L"%H:%M",&local);label(clock,1160,36,100,40,23);
 focus+=(selected-focus)*(1-expf(-dt*15));
 for(int i=0;i<(media?6:11);i++){float scale=1+.28f* (1-fminf(1,fabsf(i-focus)));float w=74+48*(scale-1)/.28f,x=32+i*76+48*fminf(1,fmaxf(0,i-focus)),y=90;
 color(i==0?.08f:.045f,i==0?.35f:.065f,i==0?.72f:.095f,.92f);rect(x,y,w,w,9);color(.9f,.94f,1);const int ids[]={11,15,6,13,18,19,14,23,16,6,17};if(!media&&i==6)color(1,.78f,.12f);const int mids[]={0,4,13,12,12,10};glyph((media?mids:ids)[i],x+w/2,y+w/2,w/65);if(i==selected)outline(x-4,y-4,w+8,w+8,15);}
 color(1,1,1);label((media?apps:games)[selected],32+selected*76+130,172,600,40,22);
 for(int i=0;i<0;i++){color(.08f,.32f,.42f,.065f);line(850+i*34,245,440+i*55,720,28);}
 for(int i=0;i<12;i++){color(.55f,.75f,.85f,.12f);circle(700+fmodf(i*137.3f,570),230+fmodf(i*73.2f,470),1+i%2);}
 color(1,1,1);label((media?apps:games)[selected],65,345,1100,90,56);color(.75f,.8f,.9f);label(selected==0?L"Discover":L"Activities",70,430,850,45,24);
 color(.9f,.92f,.96f);rect(70,505,220,52,26);color(.08f,.1f,.15f);label(L"Open",70,516,220,40,23,true);
 color(.8f,.85f,.95f);label(L"Tab  Games / Media     F2  Control Center     Esc  Switch user",65,665,1150,40,18);
 if(detail>=0){color(.025f,.035f,.06f,1);rect(0,0,1280,720);float offset=36*powf(1-detailAnim,3);offsetX=offset;color(1,1,1);label(detail==20?L"Profile":detail==21?L"Settings":detail==22?L"Browser":detail==30?L"System":detail==31?L"Storage":detail==32?L"Accessories":detail==33?L"Network":detail==34?L"Notifications":(media?apps:games)[detail],65,75,1150,80,48);color(.7f,.75f,.85f);if(detail==6&&!media){color(1,.78f,.12f);glyph(14,110,240,2);color(1,1,1);label(plusActive?L"Membership active":L"Free membership",165,210,1000,65,36);label(L"Local simulation - no Sony account or payment",165,285,1000,45,23);color(.9f,.92f,.96f);rect(165,370,420,60,30);color(.05f,.07f,.1f);label(plusActive?L"Activated":L"Activate for free",165,382,420,45,24,true);}else if(detail==20){color(.16f,.32f,.55f);circle(130,230,58);color(1,1,1);glyph(7,130,230,2.5f);label(profile==2?userName:L"massPS5",215,185,900,65,38);color(.65f,.8f,.7f);label(L"Local user",215,245,900,40,22);if(plusActive){color(1,.78f,.12f);glyph(14,420,260,.6f);}const wchar_t* tabs[]={L"Overview",L"Games",L"Friends",L"Shared"};for(int i=0;i<4;i++){color(1,1,1,i==profileTab?1:.55f);label(tabs[i],65+i*170,330,160,45,24);}color(1,1,1);rect(65+tabAnim*170,369,104-32*fmaxf(0,1-fabsf(tabAnim-1)),2,1);color(1,1,1);const wchar_t* info[]={L"About me",L"Game library",L"Friends",L"Media gallery"};label(info[profileTab],65,420,1000,50,30);color(.7f,.75f,.85f);label(profileTab==0?L"Local massPS5 profile":profileTab==1?L"No game activity recorded":profileTab==2?L"No friends added":L"No shared media",65,485,1100,50,24);}
 else if(detail==21){const wchar_t* rows[]={L"Users and Accounts",L"Sound",L"Screen and Video",L"System",L"Storage",L"Accessories",L"Network",L"Notifications"};const int icons[]={7,5,16,10,12,6,3,2};color(.25f,.28f,.34f);rect(65,145+rowAnim*59,1100,54,6);color(.8f,.85f,.92f);outline(65,145+rowAnim*59,1100,54,6);for(int i=0;i<8;i++){float y=145+i*59;color(1,1,1);glyph(icons[i],100,y+27,.8f);label(rows[i],140,y+10,700,45,24);label(i==0?L"Manage":i==1?(soundEnabled?L"On":L"Off"):i==2?(full?L"Fullscreen":L"Windowed"):i==3?L"Information":i==4?L"Disk space":i==5?L"Devices":i==6?L"Status":notifications?L"On":L"Off",850,y+12,280,40,20);}}
 else if(detail==30){label(L"massPS5 | Android native interface",65,180,1100,55,28);label(L"Local device information",65,245,1100,55,25);}
 else if(detail==31){label(L"Android storage",65,200,1100,55,28);label(L"Enter: Open storage settings",65,255,1100,55,24);}
 else if(detail==32){label(L"Touch controller and Bluetooth gamepad",65,180,1100,55,28);label(L"Enter: Open device settings",65,255,1100,55,24);}
 else if(detail==33){label(L"Android network settings",65,180,1100,55,28);label(L"Enter: Open network settings",65,255,1100,55,24);}
 else if(detail==34){label(notifications?L"Local notifications: On":L"Local notifications: Off",65,180,1100,55,28);label(L"Enter: Toggle preference",65,255,1100,55,24);}
 
 else {const wchar_t* descriptions[]={L"Online store unavailable offline",L"Offline edition",L"Original game not installed",L"Original game not installed",L"Open your Videos folder",L"Game not installed",L"Local membership",L"Remote Play unavailable offline",L"Open your Pictures folder",L"Manage Android devices",L"Open your local game library folder"};label(media?L"Open the corresponding Android media folder or settings":descriptions[detail],65,180,1100,60,25);label(L"Enter  Open",65,280,1100,50,24);}label(L"Esc  Back",65,660,1100,40,20);offsetX=offsetY=0;color(.025f,.035f,.06f,powf(1-detailAnim,2));rect(0,0,1280,720);}
 if(panel>.005f){color(0,0,0,.68f*panel);rect(0,0,1280,720);offsetY=(1-panel)*180;for(int i=0;i<3;i++){color(.13f,.15f,.2f);rect(65+i*265,305,245,250,14);color(1,1,1);label(i==0?L"Official news":i==1?L"Recent activity":L"Welcome",80+i*265,490,220,50,22);}
 color(.045f,.05f,.07f,.98f);rect(0,590,1280,130);
 for(int i=0;i<9;i++){float x=100+i*130;color(1,1,1);if(i==control){color(.27f,.3f,.38f);circle(x,635,28);color(1,1,1);}glyph(i,x,635,1.15f);}
 label(controls[control],0,675,1280,40,20,true);}
 }
 offsetX=offsetY=0;if(fade>0||screenAnim<1){color(0,0,0,fmaxf(fade*fade,powf(1-screenAnim,2)));rect(0,0,1280,720);}
 
}

static void key(int k){
 if(soundEnabled)env->CallVoidMethod(view,mClick,k==5?1:k==6?2:0);
 if(game>=0){if(k==6||k==7){game=-1;detail=-1;}else if(k==5)startGame(game);return;}
 if(page==0)return;
 if(page==3){if(k==5||k==7)page=1;return;}
 if(page==1){int n=extraUser?3:2;if(k==1)profile=(profile+n-1)%n;if(k==2)profile=(profile+1)%n;if(k==5){detail=-1;center=false;topFocus=-1;if(profile==0)action(1);else page=2;}if(k==8&&profile==2)action(2);return;}
 if(k==7){center=!center;return;}if(k==6){if(center)center=false;else if(detail>=30)detail=21;else if(detail>=0)detail=-1;else page=1;return;}
 if(center){if(k==1)control=(control+8)%9;if(k==2)control=(control+1)%9;if(k==5){if(control==8)action(3);else if(control==7){detail=20;center=false;}else if(control==0)center=false;else if(control==5){detail=21;settingsRow=1;center=false;}else if(control==2){detail=34;center=false;}}return;}
 if(detail>=0){if(detail>=30){if(k==5){if(detail==34){notifications=!notifications;action(4);}else if(detail==31)action(5);else if(detail==32)action(6);else if(detail==33)action(7);}return;}
 if(detail==20){if(k==1)profileTab=(profileTab+3)%4;if(k==2)profileTab=(profileTab+1)%4;return;}
 if(detail==21){if(k==3)settingsRow=(settingsRow+7)%8;if(k==4)settingsRow=(settingsRow+1)%8;if(k==5){if(settingsRow==0){page=1;detail=-1;}if(settingsRow==1){soundEnabled=!soundEnabled;action(4);}if(settingsRow==2)full=!full;if(settingsRow>=3)detail=30+settingsRow-3;}return;}
 if(k==5){if(detail==6&&!media){plusActive=true;action(4);}else if(detail==22)action(8);else if(media||detail==4||detail==8||detail==9||detail==10)action(9);}return;}
 if(k==3){topFocus=0;return;}if(k==4){topFocus=-1;return;}if(k==9){detail=22;action(8);return;}if(k==10){media=1-media;selected=0;focus=0;topFocus=-1;return;}
 if(topFocus>=0){if(k==1||k==2)topFocus=1-topFocus;if(k==5){detail=topFocus==0?21:20;topFocus=-1;}return;}
 if(k==1)selected=(selected+(media?5:10))%(media?6:11);if(k==2)selected=(selected+1)%(media?6:11);if(k==5){if(!media&&(selected==2||selected==3||selected==5))startGame(selected==2?0:selected==3?1:2);else detail=selected;}
}
extern "C" JNIEXPORT void JNICALL Java_com_massedsandbox_massps5_MainActivity_00024Shell_init(JNIEnv* e,jobject v,jstring name,jboolean plus,jboolean sound,jboolean notif){env=e;view=v;started=GetTickCount();const jchar* chars=e->GetStringChars(name,nullptr);int n=std::min(63,(int)e->GetStringLength(name));for(int i=0;i<n;i++)userName[i]=chars[i];userName[n]=0;e->ReleaseStringChars(name,chars);extraUser=n>0;plusActive=plus;soundEnabled=sound;notifications=notif;cls=(jclass)e->NewGlobalRef(e->GetObjectClass(v));mColor=e->GetMethodID(cls,"color","(FFFF)V");mRect=e->GetMethodID(cls,"rect","(FFFFF)V");mCircle=e->GetMethodID(cls,"circle","(FFF)V");mLabel=e->GetMethodID(cls,"label","(Ljava/lang/String;FFFFFZ)V");mOutline=e->GetMethodID(cls,"outline","(FFFFF)V");mLine=e->GetMethodID(cls,"line","(FFFFF)V");mGlyph=e->GetMethodID(cls,"glyph","(IFFF)V");mAudio=e->GetMethodID(cls,"audio","(Z)V");mClick=e->GetMethodID(cls,"click","(I)V");mAction=e->GetMethodID(cls,"hostAction","(I)V");}
extern "C" JNIEXPORT void JNICALL Java_com_massedsandbox_massps5_MainActivity_00024Shell_frame(JNIEnv* e,jobject v,jboolean l,jboolean r){env=e;view=v;leftHeld=l;rightHeld=r;draw();}
extern "C" JNIEXPORT void JNICALL Java_com_massedsandbox_massps5_MainActivity_00024Shell_press(JNIEnv* e,jobject v,jint k){env=e;view=v;key(k);}
extern "C" JNIEXPORT void JNICALL Java_com_massedsandbox_massps5_MainActivity_00024Shell_user(JNIEnv* e,jobject v,jstring name){env=e;view=v;const jchar* chars=e->GetStringChars(name,nullptr);int n=std::min(63,(int)e->GetStringLength(name));for(int i=0;i<n;i++)userName[i]=chars[i];userName[n]=0;e->ReleaseStringChars(name,chars);extraUser=n>0;profile=extraUser?2:1;}
extern "C" JNIEXPORT jint JNICALL Java_com_massedsandbox_massps5_MainActivity_00024Shell_flags(JNIEnv*,jobject){return (plusActive?1:0)|(soundEnabled?2:0)|(notifications?4:0);}
extern "C" JNIEXPORT void JNICALL Java_com_massedsandbox_massps5_MainActivity_00024Shell_tap(JNIEnv* e,jobject v,jfloat x,jfloat y){env=e;view=v;if(page==3){key(5);return;}if(page==1&&y>270&&y<470){profile=std::max(0,std::min(extraUser?2:1,(int)roundf((x-535+(extraUser?105:0))/210)));key(5);return;}if(page!=2||game>=0)return;if(center&&y>590){control=std::max(0,std::min(8,(int)roundf((x-100)/130)));key(5);return;}if(detail==21&&y>=145&&y<617){settingsRow=(int)((y-145)/59);key(5);return;}if(detail==20&&y>330&&y<380){profileTab=std::max(0,std::min(3,(int)((x-65)/170)));return;}if(detail>=0){if(y>180&&y<550)key(5);return;}if(y<75){if(x<300){if((x>180)!=bool(media))key(10);}else if(x>1000&&x<1060){detail=21;}else if(x>=1060&&x<1130){detail=20;}else if(x>920&&x<1000)key(9);return;}if(y>=90&&y<215){for(int i=0;i<(media?6:11);i++){float sc=1+.28f*(1-fminf(1,fabsf(i-focus)));float w=74+48*(sc-1)/.28f,tx=32+i*76+48*fminf(1,fmaxf(0,i-focus));if(x>=tx&&x<=tx+w){selected=i;key(5);break;}}}else if(x>70&&x<290&&y>505&&y<557)key(5);}
