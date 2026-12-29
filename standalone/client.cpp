#include "python.hpp"
#include "game.hpp"
#include "route.hpp"
#include "audio.hpp"
#include "debug_menu.hpp"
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
    bool resized = false, pause = false, help = false;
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
    auto* debug=DebugMenu::current();
    if (debug && debug->message(window,msg,key,arg)) return 1;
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

enum class InputResult { playing, screenshot, quit };

InputResult advance(HWND hwnd, Game& game, Frame& frame, float remaining) {
    auto& debug=*DebugMenu::current();
    if (controls.take(VK_F3)) debug.toggle();
    if (std::exchange(controls.clicked,false) && !debug.visible()) {
        RECT r{};
        GetClientRect(hwnd,&r);
        const float scale=std::min(r.right/1280.f,r.bottom/720.f);
        if (scale>0) {
            const float x=controls.clickX/scale,y=controls.clickY/scale,w=r.right/scale,h=r.bottom/scale;
            auto in=[&](float l,float t,float width,float height){return x>=l && x<l+width && y>=t && y<t+height;};
            if (controls.help) controls.pressed[VK_ESCAPE]=true;
            else if (controls.pause) {
                if (in(w/2+40,h/2+24,165,48)) controls.pressed[VK_F1]=true;
                else controls.pressed[VK_ESCAPE]=true;
            } else if (frame.mode=="menu") {
                if (in(56,h-121,425,66)) controls.pressed[VK_RETURN]=true;
                if (in(w-327,h-109,149,58)) controls.pressed[VK_F1]=true;
                if (in(w-178,h-109,150,58)) controls.pressed[VK_ESCAPE]=true;
            } else if (frame.mode=="results" && in(w/2-248,h/2+126,496,66)) controls.pressed[VK_RETURN]=true;
            else if (frame.mode=="world" && in(w-330,23,304,85)) controls.pressed[x<w-178?'R':'C']=true;
        }
    }
    if (controls.take(VK_ESCAPE)) {
        if (debug.visible()) debug.toggle();
        else if (controls.help) controls.help=false;
        else if (controls.pause) controls.pause=false;
        else if (frame.mode=="menu") return InputResult::quit;
        else controls.pause=true;
    }
    if (controls.take(VK_F1)) controls.help=!controls.help;
    const bool screenshot=controls.take(VK_F12);
    if (debug.typing()) {
        controls.down={};
        controls.pressed={};
    }
    if (!controls.pause && !controls.help && !debug.frozen()) {
        for (unsigned k=0;k<controls.pressed.size();++k) if (controls.pressed[k]) route(game,k);
        const auto& d=controls.down;
        const float turn=static_cast<float>((d['D'] || d[VK_RIGHT])-(d['A'] || d[VK_LEFT]));
        const float forward=static_cast<float>((d['W'] || d[VK_UP])-(d['S'] || d[VK_DOWN]));
        const float pitch=static_cast<float>(d['I']-d['K']);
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
    return screenshot ? InputResult::screenshot : InputResult::playing;
}

void present(Renderer& renderer, Audio& audio, const Frame& frame, std::ostream& log, bool screenshot) {
    audio.update(frame);
    renderer.draw(frame,screenshot ? L"screenshot.bmp" : L"");
    if (screenshot) log << "Captured screenshot.bmp" << std::endl;
}

// Automation uses the same action path, control axes, collision and callbacks
// as manual play. It cannot set entity coordinates, scores, clocks or gates.
class Driver {
    HWND hwnd;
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
    // Only the test process's own hidden window receives these messages.
    void key(unsigned k, bool held) { SendMessageW(hwnd,held ? WM_KEYDOWN : WM_KEYUP,k,0); }
    void tap(unsigned k) { key(k,true); key(k,false); }
    void click(float x,float y) {
        RECT r{};
        GetClientRect(hwnd,&r);
        const float scale=std::min(r.right/1280.f,r.bottom/720.f);
        const auto pixel=[](float p){return static_cast<int>(std::lround(p));};
        SendMessageW(hwnd,WM_LBUTTONUP,0,MAKELPARAM(pixel(x*scale),pixel(y*scale)));
    }
    void input(int frames=1) {
        for (int i=0;i<frames;++i) {
            expect(events(),"closed during window input");
            const auto result=advance(hwnd,game,f,1.f/60.f);
            expect(result!=InputResult::quit,"unexpected quit");
            if (result==InputResult::screenshot) present(renderer,audio,f,log,true);
        }
    }
    void menu() {
        const float start=f.seconds;
        SendMessageW(hwnd,WM_KILLFOCUS,0,0);
        input();
        expect(f.paused,"menu did not pause on focus loss");
        capture("paused");
        click(730,408);
        input();
        expect(f.help && f.paused,"controls button resumed the game");
        tap(VK_ESCAPE); input();
        expect(!f.help && f.paused && f.seconds==start,"back lost paused state");
        tap(VK_ESCAPE); input();
        expect(!f.paused && f.mode=="menu" && f.seconds>start,"menu did not resume");
        click(1030,640); input();
        expect(f.help,"menu controls did not open");
        tap(VK_RETURN); input();
        tap(VK_F1); input();
        expect(!f.help && f.mode=="menu","play leaked through help");
        click(1180,640);
        expect(advance(hwnd,game,f,.01f)==InputResult::quit,"menu quit button ignored");
    }
    void debugFrame() {
        input();
        renderer.draw(f);
    }
    void debugClick(int x,int y) {
        // Client pixels relative to the debug panel's initial top-right dock.
        RECT area{};
        GetClientRect(hwnd,&area);
        const LPARAM pt=MAKELPARAM(area.right-412+x,16+y);
        // A hidden HWND has no physical hover. Drain any pending WM_MOUSELEAVE
        // before the gesture rather than between the synthetic move and press.
        expect(events(),"closed before debug gesture");
        for (UINT msg:{WM_MOUSEMOVE,WM_LBUTTONDOWN,WM_LBUTTONUP}) {
            SendMessageW(hwnd,msg,msg==WM_LBUTTONDOWN ? MK_LBUTTON : 0,pt);
            expect(advance(hwnd,game,f,1.f/60.f)==InputResult::playing,"debug gesture leaked into gameplay");
            renderer.draw(f);
        }
    }
    void diagnostics() {
        auto& panel=*DebugMenu::current();
        tap(VK_F3); debugFrame();
        expect(panel.visible(),"F3 did not open debug menu");
        click(1180,76); // would start Cave if it reached the game HUD
        debugFrame();
        expect(f.mode=="world","debug click leaked to time trials");
        tap(VK_F12); input();
        debugClick(36,150);
        expect(panel.frozen(),"simulation freeze did not engage");
        const float stopped=f.seconds;
        key('W',true); input(5); key('W',false);
        debugClick(136,150);
        debugClick(242,150);
        debugClick(335,193);
        expect(f.seconds==stopped && panel.hideHud() && panel.wireframe(),"render toggles changed simulation time");
        capture("debug-render");
        tap(VK_F3); input();
        expect(!panel.visible() && !panel.hideHud() && !panel.wireframe() && f.seconds>stopped,
               "debug settings persisted after closing");
        tap(VK_F3); debugFrame();
        debugClick(245,193);
        debugClick(115,236);
        expect(panel.typing(),"actor filter not focused");
        for (char letter:std::string_view("vendor")) {
            const unsigned code=letter-'a'+'A';
            key(code,true);
            SendMessageW(hwnd,WM_CHAR,letter,0);
            debugFrame();
            key(code,false);
            debugFrame();
        }
        debugFrame();
        expect(f.mode=="world" && f.vehicle=="avatar" && f.speed==0,"actor search triggered gameplay");
        capture("debug-actors");
        tap(VK_ESCAPE); input();
        expect(!panel.visible() && !f.paused,"Escape did not dismiss only the debug menu");
    }
    void travel() {
        const auto origin=f.player;
        const float heading=f.heading;
        key(VK_UP,true); input(20);
        expect(dist(origin,f.player)>1 && f.speed>0,"up arrow did not move");
        SendMessageW(hwnd,WM_KILLFOCUS,0,0);
        const float clock=f.seconds;
        tap('R'); input(10);
        expect(f.seconds==clock && f.paused,"pause leaked simulation time");
        tap(VK_ESCAPE); input(5);
        expect(f.mode=="world" && !f.paused && f.speed==0,"focus lost a key release");
        diagnostics();
        key(VK_DOWN,true); input(12); key(VK_DOWN,false);
        const float back=dist(origin,f.player);
        key('S',true); input(10); key('S',false);
        expect(back<3 && dist(origin,f.player)<back,"backwards control failed");
        key(VK_LEFT,true); input(8); key(VK_LEFT,false);
        expect(f.heading<heading-.1f,"left arrow ignored");
        key(VK_RIGHT,true); input(8); key(VK_RIGHT,false);
        expect(std::abs(f.heading-heading)<.001f,"right arrow ignored");
        key('A',true); input(8); key('A',false);
        expect(f.heading<heading-.1f,"A ignored");
        key('D',true); input(8); key('D',false);
        expect(std::abs(f.heading-heading)<.001f,"D ignored");
        tap(VK_SPACE); input(14);
        expect(f.player.y>origin.y+.5f,"jump did not leave ground");
        input(45);
        expect(std::abs(f.player.y-origin.y)<.2f,"jump did not land");
        tap('B'); input();
        expect(f.vehicle=="bike","B did not mount");
        key('B',true); key('B',true); input(5); key('B',false);
        expect(f.vehicle=="avatar","B repeat toggled twice");
        tap('B'); input();
        key('W',true); tap(VK_SHIFT); input();
        expect(f.speed>40,"Shift did not boost");
        tap('Q'); input();
        tap('E'); tap('R'); input(32);
        expect(f.mode=="world" && f.vehicle=="plane","transform interrupted by dismount or race");
        key('I',true); input(42); key('I',false);
        const float peak=f.player.y;
        key('K',true); input(32); key('K',false); key('W',false);
        expect(peak>origin.y+5 && f.player.y<peak,"flight pitch did not climb and dive");
        tap('E'); input();
        expect(f.vehicle=="avatar","E failed to dismount from flight");
        tap(VK_HOME); input(4);
        expect(dist(f.player,origin)<.01f && std::abs(f.player.y-origin.y)<.1f,"Home did not restore spawn");
    }
    void forfeits() {
        const int balance=f.gold;
        for (int attempt=0;attempt<3;++attempt) {
            // One continuous session: loading, countdown, then active flight.
            if (!attempt) click(1180,76);
            else if (attempt==1) click(1020,76);
            else tap('R');
            input();
            expect(f.mode=="race" && f.space==(attempt ? "saharr_test_2" : "cave_track"),"wrong time trial");
            if (attempt==1) {
                input(233);
                expect(f.message=="Ready" || f.message=="Set","countdown missing");
                capture("countdown");
                tap(VK_F3); debugFrame();
                debugClick(158,193);
                capture("debug-race");
                tap(VK_F3); input();
            } else if (attempt==2) {
                for (int i=0;i<480 && f.target!=1;++i) input();
                expect(f.target==1 && f.vehicle=="bike","bike not unlocked at starting gate");
                tap('Q'); key('W',true); input(35);
                expect(f.vehicle=="plane" && f.speed>0,"not flying before quit");
                tap('Q'); input(4); // An already pending transform can still finish.
            }
            tap('X'); input();
            const auto stopped=f.player;
            // A late Q used to schedule finishTransform after the scripted
            // Biped dismount, killing the interpreter on the results screen.
            for (int i=0;i<360 && f.mode!="results";++i) {
                if (i==4 || i==106 || i==116) { tap('X'); tap('Q'); tap('C'); }
                input();
            }
            expect(f.mode=="results" && f.message=="GAVE UP" && f.result=="No gold awarded", "bad forfeit summary");
            tap('Q'); tap('B'); input(45); key('W',false);
            expect(f.vehicle=="avatar" && f.gold==balance && dist(stopped,f.player)<.01f,
                   "retired racer moved, changed vehicle or earned gold");
            capture(attempt==0 ? "loading-quit" : attempt==1 ? "abandoned" : "flight-quit");
            if (attempt==2) click(640,516); else tap(VK_RETURN);
            input(); tap(VK_RETURN); input(104);
            expect(f.mode=="world" && f.space=="saharr_test_2" && f.vehicle=="avatar" && f.actors.size()==5 &&
                   f.gates.empty() && f.gold==balance,"forfeit did not restore a clean hub");
            describe(log,f);
        }
    }
    float pilotRoll() const {
        for (const auto& actor : f.actors) {
            if (actor.model==f.vehicle || (f.vehicle=="avatar" && actor.model.starts_with("avatar_run")))
                return actor.roll;
        }
        throw std::runtime_error("Missing rendered pilot");
    }
public:
    Driver(HWND h, Game& g, Renderer& r, Audio& a,std::ostream& l) : hwnd(h),game(g),renderer(r),audio(a),log(l) {}
    void run(const std::wstring& test) {
        const int wait=test==L"--reload" ? 1 : 240;
        for (int i=0;i<wait;++i) step();
        expect(f.mode=="menu" && !f.actors.empty(),"no local pilot");
        capture("menu");
        if (test==L"--menu") { menu(); return; }
        int balance=f.gold;
        if (test==L"--abandon") click(220,636); else tap(VK_RETURN);
        input(330-wait);
        expect(f.mode=="world" && f.gold==balance && f.actors.size()>=5,"world entry did not restore player and NPCs");
        capture("world");
        if (test==L"--reload") return;
        if (test==L"--abandon") { travel(); forfeits(); return; }
        if (test==L"--smoke") {
            tap(VK_F1); input();
            expect(f.help,"F1 did not open the flight manual");
            capture("controls");
            tap(VK_ESCAPE); input();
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
        expect(cave || test==L"--race","unknown session type");
        tap(cave?'C':'R');
        input(234);
        expect(f.mode=="race" && f.gates.size()==3 && f.totalLaps==(cave?1:2),"did not enter race");
        capture(cave?"cave-countdown":"countdown");
        const auto line=ridingLine(cave);
        size_t corner=1;
        int last=-1, stalled=0;
        bool started=false, takeoff=false;
        int afterFinish=0;
        float nearest=1e6f;
        for (int i=0;i<60*300 && f.mode!="results";++i) {
            if (f.target!=last) {
                last=f.target;
                describe(log,f);
                if (last==1) started=true;
            }
            if (f.target<0) {
                if (++afterFinish==109) { tap('Q'); tap('X'); }
                input();
                continue;
            }
            if (!started) { step(); continue; }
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
        input(36); // keep the dialog open beyond the last transform deadline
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
        const auto result=advance(hwnd,game,frame,remaining);
        if (result==InputResult::quit) return;
        const bool screenshot=result==InputResult::screenshot;
        const std::string display=frame.mode+":"+frame.vehicle;
        if (mode!=display || frame.seconds>=nextLog || screenshot) {
            describe(log,frame);
            mode=display;
            nextLog=frame.seconds+5;
        }
        present(renderer,audio,frame,log,screenshot);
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
        if (*args) Driver(hwnd,session,renderer,audio,log).run(args);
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
