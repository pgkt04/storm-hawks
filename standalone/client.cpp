#include "python.hpp"
#include "game.hpp"
#include "route.hpp"
#include "audio.hpp"
#include <algorithm>
#include <array>
#include <chrono>
#include <cmath>
#include <fstream>
#include <numbers>
#include <utility>

namespace sky {
namespace {
struct Controls {
    std::array<bool,256> down{}, pressed{};
    bool resized = false, pause = false, help = false, debug = false;
    bool clicked = false;
    int clickX = 0, clickY = 0;
    void input(unsigned k, bool isDown) {
        if (k>=down.size()) return;
        if (isDown && !down[k]) pressed[k]=true;
        down[k]=isDown;
    }
    bool take(unsigned key) { return std::exchange(pressed[key],false); }
};
Controls controls;
LRESULT CALLBACK windowProc(HWND window, UINT msg, WPARAM key, LPARAM arg) {
    switch(msg) {
    case WM_DESTROY: PostQuitMessage(0); return 0;
    case WM_KEYDOWN: case WM_KEYUP: controls.input(static_cast<unsigned>(key),msg==WM_KEYDOWN); return 0;
    case WM_LBUTTONUP:
        controls.clicked=true;
        controls.clickX=static_cast<short>(LOWORD(arg));
        controls.clickY=static_cast<short>(HIWORD(arg));
        return 0;
    case WM_KILLFOCUS: controls.down={}; controls.pressed={}; controls.clicked=false; controls.pause=true; return 0;
    case WM_SIZE: controls.resized=true; return 0;
    case WM_ERASEBKGND: return 1;
    case WM_GETMINMAXINFO: reinterpret_cast<MINMAXINFO*>(arg)->ptMinTrackSize={720,460}; return 0;
    default: return DefWindowProcW(window,msg,key,arg);
    }
}

HWND makeWindow(HINSTANCE instance) {
    SetProcessDPIAware();
    WNDCLASSW wc{};
    wc.hInstance=instance;
    wc.lpszClassName=L"SkyRace.Offline";
    wc.hCursor=LoadCursorW(nullptr,IDC_ARROW);
    wc.lpfnWndProc=windowProc;
    wc.hIcon=LoadIconW(nullptr,IDI_APPLICATION);
    check(RegisterClassW(&wc)!=0,"register game window");
    RECT area{};
    check(SystemParametersInfoW(SPI_GETWORKAREA,0,&area,0)!=FALSE,"desktop bounds");
    int w=std::min({1440,static_cast<int>(area.right-area.left)-60,static_cast<int>((area.bottom-area.top-100)*16/9)});
    RECT r{0,0,w,w*9/16};
    AdjustWindowRect(&r,WS_OVERLAPPEDWINDOW,FALSE);
    auto hwnd=CreateWindowExW(0,wc.lpszClassName,L"Storm Hawks  |  Sky Race   -   Offline",WS_OVERLAPPEDWINDOW,
                (area.left+area.right-r.right+r.left)/2,(area.top+area.bottom-r.bottom+r.top)/2,
                r.right-r.left,r.bottom-r.top,nullptr,nullptr,instance,nullptr);
    check(hwnd!=nullptr,"create gameplay window");
    return hwnd;
}

bool events() {
    MSG msg;
    while (PeekMessageW(&msg,nullptr,0,0,PM_REMOVE)) {
        if (msg.message==WM_QUIT) return false;
        TranslateMessage(&msg);
        DispatchMessageW(&msg);
    }
    return true;
}

void describe(std::ostream& log, const Frame& f) {
    log << "t=" << f.seconds << " " << f.mode << " " << f.space << " " << f.vehicle << " pilot=" << f.name
        << " gold=" << f.gold << " position=" << f.player.x << "," << f.player.y << "," << f.player.z
        << " yaw=" << f.heading << " speed=" << f.speed << " lap=" << f.laps << "/" << f.totalLaps
        << " target=" << f.target << " actors=" << f.actors.size() << " " << f.message << " " << f.result << std::endl;
}

void route(Game& game, unsigned key) {
    switch (key) {
        case VK_RETURN: game.action("play"); break;
        case 'B': game.action("mount"); break;
        case 'Q': game.action("plane"); break;
        case 'E': game.action("dismount"); break;
        case 'R': game.action("race"); break;
        case 'C': game.action("cave"); break;
        case 'X': game.action("quit_race"); break;
        case VK_HOME: game.action("home"); break;
        case VK_SHIFT: game.action("boost"); break;
        case VK_SPACE: game.action("position"); break;
    }
}

// Automation uses the same action path, control axes, collision and callbacks
// as manual play. It cannot set entity coordinates, scores, clocks or gates.
class Driver {
    Game& game;
    Renderer& renderer;
    Audio& audio;
    std::ostream& log;
    Frame f;
    int tick=0;
    void step(float turn=0, float forward=0, float lift=0, bool jump=false) {
        if (!events()) throw std::runtime_error("Closed during check");
        f=game.update(1.f/60.f,turn,forward,lift,jump);
        if (++tick%60==0) describe(log,f);
    }
    void capture(const char* name) {
        describe(log,f);
        renderer.draw(f,Path(std::string(name)+".bmp"));
        audio.update(f);
    }
    static void expect(bool condition,const char* message) {
        if (!condition) throw std::runtime_error(message);
    }
    static float dist(const Vec3& p, const Vec3& q) {return std::hypot(p.x-q.x,p.z-q.z);}
    float pilotRoll() const {
        for (const auto& actor : f.actors) {
            if (actor.model==f.vehicle || (f.vehicle=="avatar" && actor.model.starts_with("avatar_run")))
                return actor.roll;
        }
        throw std::runtime_error("Missing rendered pilot");
    }
public:
    Driver(Game& g, Renderer& r, Audio& a,std::ostream& l) : game(g),renderer(r),audio(a),log(l) {}
    void run(const std::wstring& test) {
        for (int i=0;i<240;++i) step();
        expect(f.mode=="menu" && !f.actors.empty(),"no local pilot");
        capture("menu");
        if (test==L"--menu") return;
        int balance=f.gold;
        route(game,VK_RETURN);
        for (int i=0;i<90;++i) step();
        expect(f.mode=="world" && f.gold==balance && f.actors.size()>=5,"world entry did not restore player and NPCs");
        capture("world");
        if (test==L"--reload") return;
        if (test==L"--smoke") {
            f.help=true;
            capture("controls");
            f.help=false;
            auto start=f.player;
            const float initialHeading=f.heading;
            for (int i=0;i<30;++i) step(1);
            expect(f.heading>initialHeading+1.f && dist(start,f.player)<.01f && pilotRoll()==0,
                   "stationary right turn changed the pilot's stance");
            capture("turn");
            for (int i=0;i<30;++i) step(-1);
            expect(std::abs(f.heading-initialHeading)<.001f && pilotRoll()==0,"left turn tilted pilot");
            route(game,VK_SPACE);
            for (int i=0;i<56;++i) {
                step(i<12?.4f:i<24?-.4f:0,1,0,i==10);
                expect(pilotRoll()==0,"running turn tilted pilot");
            }
            expect(dist(start,f.player)>1.f,"player did not move");
            route(game,VK_SPACE);
            capture("walk");
            route(game,'B');
            for (int i=0;i<48;++i) step(.35f,1);
            expect(f.vehicle=="bike" && std::abs(pilotRoll())>.01f,"bike did not bank into turn");
            capture("bike");
            route(game,VK_SHIFT);
            step(0,1);
            expect(f.speed>40.f,"free ride boost did not reach the vehicle controller");
            route(game,'Q');
            start=f.player;
            for (int i=0;i<114;++i) step(0,1,i<70?1.f:0.f);
            expect(f.vehicle=="plane" && f.player.y>start.y+3 && dist(start,f.player)>3,"no lift-off");
            capture("flight");
            route(game,'Q');
            for(int j=0;j<48;++j) step(.5f);
            expect(std::abs(pilotRoll())>.01f,"no residual vehicle lean before dismount");
            route(game,'E');
            step();
            expect(f.vehicle=="avatar" && pilotRoll()==0,"vehicle lean persisted after dismount");
            route(game,VK_HOME);
            step();
            capture("home");
            return;
        }
        const bool cave=test==L"--cave";
        expect(cave || test==L"--race" || test==L"--abandon","unknown session type");
        route(game,cave?'C':'R');
        for(int i=0;i<234;++i) step();
        expect(f.mode=="race" && f.gates.size()==3 && f.totalLaps==(cave?1:2),"did not enter race");
        capture(cave?"cave-countdown":"countdown");
        if (test==L"--abandon") {
            route(game,'X');
            for (int i=0;i<180 && f.mode!="results";++i) step();
            expect(f.mode=="results" && f.message=="GAVE UP","not a recorded forfeit");
            capture("abandoned");
            route(game,VK_RETURN);
            for (int i=0;i<105;++i) step();
            expect(f.mode=="world" && f.space=="saharr_test_2","did not return after giving up");
            return;
        }
        const auto line=ridingLine(cave);
        size_t corner=1;
        int last=-1, stalled=0;
        bool started=false, takeoff=false;
        float nearest=1e6f;
        for (int i=0;i<60*300 && f.mode!="results";++i) {
            if (f.target!=last) {
                last=f.target;
                describe(log,f);
                if (last==1) started=true;
            }
            if (!started || f.target<0) { step(); continue; }
            float range=dist(line[corner],f.player);
            const float lead=std::clamp(.48f*f.speed,6.f,21.f);
            if (range<lead) {
                corner=corner+1==line.size()?1:corner+1;
                range=dist(line[corner],f.player);
                nearest=1e6f;
            }
            if (range < nearest-.15f) { nearest=range; stalled=0; }
            if (++stalled>60*4) {
                log << "Stopped making progress toward turn " << corner << std::endl;
                capture(cave?"cave-stall":"stall");
                throw std::runtime_error("Route blocked on the recorded driving line");
            }
            const auto goal=line[corner];
            float bearing=std::atan2(goal.x-f.player.x,goal.z-f.player.z);
            float error=std::remainder(bearing-f.heading,2*std::numbers::pi_v<float>);
            if (!takeoff && std::abs(error)<.12f) { route(game,'Q'); takeoff=true; }
            float lift=std::clamp((goal.y-f.player.y)*.085f,-1.f,1.f);
            float throttle=takeoff && std::abs(error)<.55f ? 1.f : 0.f;
            step(std::abs(error)<.015f?0.f:std::clamp(error*3.f,-1.f,1.f),throttle,lift);
            if (i==180) capture(cave?"cave-race":"race");
            if (cave && i==600) capture("tunnel");
        }
        capture(cave?"cave-result":"result");
        expect(f.mode=="results" && f.message=="FINISH!" && !f.result.empty() && f.gold>balance,
               "finish and reward not observed");
        if (!cave) expect(f.boosts>0 && f.crystals>0,"course pickups not observed");
        int reward=f.gold;
        route(game,VK_RETURN);
        for(int i=0;i<105;++i) step();
        expect(f.mode=="world" && f.space=="saharr_test_2" && f.gold==reward,"hub balance not restored");
        capture("returned");
    }
};

void play(HWND hwnd,Game& game, Renderer& renderer, Audio& audio,std::ostream& log) {
    using Clock=std::chrono::steady_clock;
    ShowWindow(hwnd,SW_SHOW);
    auto now=Clock::now();
    Frame frame=game.update(0.001f,0,0,0,false);
    std::string mode;
    float nextLog=0;
    while (events()) {
        if (IsIconic(hwnd)) { WaitMessage(); now=Clock::now(); continue; }
        if (controls.resized) {
            RECT r{};
            GetClientRect(hwnd,&r);
            renderer.resize(r.right,r.bottom);
            controls.resized=false;
        }
        auto start=Clock::now();
        float remaining=std::clamp(std::chrono::duration<float>(start-now).count(),.0001f,.15f);
        now=start;
        if (std::exchange(controls.clicked,false)) {
            RECT r{};
            GetClientRect(hwnd,&r);
            const float scale=std::min(r.right/1280.f,r.bottom/720.f);
            if (scale>0) {
                const float x=controls.clickX/scale,y=controls.clickY/scale,w=r.right/scale,h=r.bottom/scale;
                auto in=[&](float l,float t,float width,float height){return x>=l && x<l+width && y>=t && y<t+height;};
                if (controls.help || controls.pause) controls.pressed[VK_ESCAPE]=true;
                else if (frame.mode=="menu") {
                    if (in(56,h-121,425,66)) controls.pressed[VK_RETURN]=true;
                    if (in(w-327,h-109,149,58)) controls.pressed[VK_F1]=true;
                    if (in(w-178,h-109,150,58)) controls.pressed[VK_ESCAPE]=true;
                } else if (frame.mode=="results" && in(w/2-248,h/2+126,496,66)) controls.pressed[VK_RETURN]=true;
                else if (frame.mode=="world" && in(w-330,23,304,85)) controls.pressed[x<w-178?'R':'C']=true;
            }
        }
        if (controls.take(VK_ESCAPE)) {
            if (controls.help) controls.help=false;
            else if (controls.pause) controls.pause=false;
            else if (frame.mode=="menu") return;
            else controls.pause=true;
        }
        if (controls.take(VK_F1)) controls.help=!controls.help;
        if (controls.take(VK_F3)) controls.debug=!controls.debug;
        bool screenshot=controls.take(VK_F12);
        if (!controls.pause && !controls.help) {
            for (unsigned k=0;k<controls.pressed.size();++k) if (controls.pressed[k]) route(game,k);
            auto& d=controls.down;
            float turn=static_cast<float>((d['D'] || d[VK_RIGHT])-(d['A'] || d[VK_LEFT]));
            float forward=static_cast<float>((d['W'] || d[VK_UP])-(d['S'] || d[VK_DOWN]));
            float pitch=static_cast<float>(d['I']-d['K']);
            bool jump=controls.pressed[VK_SPACE];
            while (remaining>0) {
                const float dt=std::min(remaining,1.f/50.f);
                frame=game.update(dt,turn,forward,pitch,jump);
                jump=false;
                remaining-=dt;
            }
        }
        controls.pressed={};
        frame.paused=controls.pause;
        frame.help=controls.help;
        frame.debug=controls.debug;
        const std::string display=frame.mode+":"+frame.vehicle;
        if (mode!=display || frame.seconds>=nextLog || screenshot) {
            describe(log,frame);
            mode=display;
            nextLog=frame.seconds+5;
        }
        audio.update(frame);
        renderer.draw(frame,screenshot ? L"screenshot.bmp" : L"");
        if (screenshot) log << "Captured screenshot.bmp" << std::endl;
    }
}
}
}

int WINAPI wWinMain(HINSTANCE instance,HINSTANCE,PWSTR args,int) {
    using namespace sky;
    try { isolatedSession(); }
    catch (...) { return 4; }
    std::ofstream log("client.log");
    try {
        log << "Private AppContainer; network capabilities 0; children denied; checked profile" << std::endl;
        const auto data=binaryDir()/"data";
        HWND hwnd=makeWindow(instance);
        RECT rect{};
        GetClientRect(hwnd,&rect);
        log << "window " << rect.right << 'x' << rect.bottom << std::endl;
        Renderer renderer(hwnd,data,rect.right,rect.bottom);
        std::ifstream keys(data/"actors.txt");
        if (!keys) throw std::runtime_error("Cannot read data/actors.txt; prepare the private data cache");
        std::string key;
        size_t count=0;
        while (keys>>key) {
            if (key.find_first_not_of("abcdefghijklmnopqrstuvwxyz0123456789_")!=std::string::npos || key.size()>64)
                throw std::runtime_error("Invalid actor key");
            renderer.setModel(key,loadScene(data/(key+".scene")));
            ++count;
        }
        if (!count) throw std::runtime_error("No actors prepared");
        Audio audio;
        log << count << " native models; local audio=" << audio.available() << std::endl;
        Game session(data,renderer,audio);
        if (*args) Driver(session,renderer,audio,log).run(args);
        else play(hwnd,session,renderer,audio,log);
        log << "Session complete" << std::endl;
        DestroyWindow(hwnd);
        return 0;
    } catch (const std::exception& e) {
        log << "Stopped: " << e.what() << std::endl;
        if (!*args) MessageBoxA(nullptr,e.what(),"Sky Race - Offline",MB_ICONERROR);
        return 1;
    }
}
