#include "game.hpp"
#include "python.hpp"
#include "audio.hpp"
#include <algorithm>
#include <cmath>
#include <fstream>
#include <string_view>

namespace sky {
namespace {
struct Source { const char* name; size_t offset; };
#include "scripts.inc"
constexpr size_t maxSave = 262144;
constexpr int fileInput = 257;   // CPython 2.5 Include/compile.h
const Source* lookup(std::string_view key) {
    for (const auto& source : scripts) if (key==source.name) return &source;
    return nullptr;
}
std::string readFile(const Path& path) {
    plainFile(path);
    auto size = fs::file_size(path);
    if (size>maxSave || size==0) throw std::runtime_error("Invalid character save size");
    std::string bytes(static_cast<size_t>(size), '\0');
    std::ifstream in(path, std::ios::binary);
    if (!in.read(bytes.data(), bytes.size())) throw std::runtime_error("Could not read private profile");
    return bytes;
}
void saveFile(const char* data, int n) {
    if (n<=0 || n>static_cast<int>(maxSave)) throw std::runtime_error("Invalid save size");
    // A private staging file avoids truncating the live character on an interrupted write.
    constexpr auto file = L"player.dat";
    constexpr auto tmp = L"player.new";
    if (fs::exists(tmp)) { plainFile(tmp); fs::remove(tmp); }
    {
        Handle h(CreateFileW(tmp,GENERIC_WRITE,0,nullptr,CREATE_NEW,FILE_ATTRIBUTE_NORMAL,nullptr));
        check(h.h != INVALID_HANDLE_VALUE,"create private save");
        DWORD written = 0;
        check(WriteFile(h.h,data,n,&written,nullptr) && written==static_cast<DWORD>(n) && FlushFileBuffers(h.h),
              "persist private save");
    }
    check(MoveFileExW(tmp,file,MOVEFILE_REPLACE_EXISTING | MOVEFILE_WRITE_THROUGH) != FALSE, "commit private save");
}
}

struct Game::Impl {
    inline static Impl* running = nullptr;
    Path data;
    Renderer& renderer;
    Audio& audio;
    std::unique_ptr<Level> level;
    std::ofstream log{"python.log",std::ios::trunc};
    Python py;
    Object* (*compile)(const char*, const char*, int) = py.symbol<decltype(compile)>("Py_CompileString");
    Object* (*execute)(const char*, Object*) = py.symbol<decltype(execute)>("PyImport_ExecCodeModule");
    Object* update = nullptr;
    Object* action = nullptr;

    using Handler = Object* (Impl::*)(Object*);
    template<Handler method>
    static Object* callback(Object*, Object* args) {
        try { return (running->*method)(args); }
        catch (const std::exception& e) {
            running->py.setError(*running->py.runtimeError,e.what());
            return nullptr;
        }
    }
    Object* contains(Object* args) {
        const char* key = nullptr;
        if (!py.parse(args,"s",&key)) return nullptr;
        return py.build("i", lookup(key) != nullptr);
    }
    Object* load(Object* args) {
        const char* key = nullptr;
        if (!py.parse(args,"s",&key)) return nullptr;
        const Source* src = lookup(key);
        if (!src || !std::strcmp(key,"bootstrap")) throw std::runtime_error("Not an approved runtime module");
        auto code = compile(sources+src->offset,key,fileInput);
        if (!code) return nullptr;
        auto module = execute(key,code);
        py.dec(code);
        if (module) log << "[module] " << key << std::endl;
        return module;
    }
    Object* writeLog(Object* args) {
        const char* text = nullptr;
        int size = 0;
        if (!py.parse(args,"s#",&text,&size)) return nullptr;
        if (size<0 || size>65536 || !log.write(text,size).flush()) throw std::runtime_error("Cannot write script log");
        return py.build("");
    }
    Object* readSave(Object* args) {
        const char* key = nullptr;
        if (!py.parse(args,"s",&key)) return nullptr;
        if (!std::strcmp(key,"offline.txt")) return py.build("s","saharr_test_2");
        if (std::strcmp(key,"player.dat")) throw std::runtime_error("Not a profile stream");
        std::string bytes = readFile(L"player.dat");
        return py.build("s#",bytes.data(),static_cast<int>(bytes.size()));
    }
    Object* writeSave(Object* args) {
        const char *key = nullptr, *bytes = nullptr;
        int count = 0;
        if (!py.parse(args,"ss#",&key,&bytes,&count)) return nullptr;
        if (std::strcmp(key,"player.dat")) throw std::runtime_error("Not a profile stream");
        saveFile(bytes,count);
        return py.build("");
    }
    Object* direction(Object*) {
        return py.build("(ddd)", initialDirection[0], initialDirection[1], initialDirection[2]);
    }
    Object* sound(Object* args) {
        const char* name = nullptr;
        int on = 0;
        if (!py.parse(args,"si",&name,&on)) return nullptr;
        if (on) audio.play(name); else audio.stop(name);
        return py.build("");
    }
    Object* volume(Object* args) {
        float gain;
        if (!py.parse(args,"f",&gain)) return nullptr;
        audio.setVolume(gain);
        return py.build("");
    }
    Object* scene(Object* args) {
        const char* name = nullptr;
        if (!py.parse(args,"s",&name)) return nullptr;
        if (strcmp(name,"saharr_test_2") && strcmp(name,"cave_track")) throw std::runtime_error("Unsupported local map");
        if (!level || level->name!=name) {
            auto next = std::make_unique<Level>(data,name);
            renderer.setScene(next->scene);
            log << "[native] mapped " << name << ": " << next->scene.instances.size() << " placements\n" << std::flush;
            level = std::move(next);
        }
        return py.build("");
    }
    Object* floor(Object* args) {
        Vec3 position;
        float below,above,y;
        if (!py.parse(args,"fffff",&position.x,&position.y,&position.z,&below,&above)) return nullptr;
        if (!level) throw std::runtime_error("Missing map");
        if (!level->collision.floor(position,below,above,y)) return py.build("");
        return py.build("d", static_cast<double>(y));
    }
    Object* move(Object* args) {
        Vec3 from,to;
        float radius,height;
        if (!py.parse(args,"ffffffff",&from.x,&from.y,&from.z,&to.x,&to.y,&to.z,&radius,&height)) return nullptr;
        if (!level) throw std::runtime_error("Missing map");
        auto v=level->collision.move(from,to,radius,height);
        return py.build("(ddd)",v.x,v.y,v.z);
    }
    void failed(const char* message) {
        if (py.error()) py.printError();
        throw std::runtime_error(std::string(message)+". See python.log");
    }
    Object* required(Object* r) {
        if (!r) failed("Missing interpreter value");
        return r;
    }
    Impl(const Path& root, Renderer& render, Audio& a) : data(root), renderer(render), audio(a) {
        running = this;
        if (!log) throw std::runtime_error("Cannot open private Python log");
        if (!fs::exists(L"player.dat")) {
            std::string seed = readFile(data/"initial.dat");
            saveFile(seed.data(),static_cast<int>(seed.size()));
        }
        log << "[native] " << py.version() << "\n" << std::flush;
        static Method methods[] = {
            {"contains", callback<&Impl::contains>, positional, nullptr},
            {"load", callback<&Impl::load>, positional, nullptr},
            {"log", callback<&Impl::writeLog>, positional, nullptr},
            {"read_save", callback<&Impl::readSave>, positional, nullptr},
            {"write_save", callback<&Impl::writeSave>, positional, nullptr},
            {"scene", callback<&Impl::scene>, positional, nullptr},
            {"direction", callback<&Impl::direction>, positional, nullptr},
            {"move", callback<&Impl::move>, positional, nullptr},
            {"floor", callback<&Impl::floor>, positional, nullptr},
            {"sound", callback<&Impl::sound>, positional, nullptr},
            {"volume", callback<&Impl::volume>, positional, nullptr}, {}};
        required(py.module("skyhost",methods,nullptr,nullptr,1013));
        const auto entry=lookup("bootstrap");
        if (!entry || py.run(sources+entry->offset)!=0) failed("Script initialization failed");
        Object* bridge=required(py.get("compat"));
        update=required(py.attr(bridge,"update"));
        action=required(py.attr(bridge,"action"));
        if (!level) throw std::runtime_error("Personality did not map a space");
        if (fs::current_path().filename()=="test-profile" && py.run("import actors, actor_check\nactor_check.run(actors)\n"))
            failed("Actor control failed");
    }
    ~Impl() {
        if (update) py.dec(update);
        if (action) py.dec(action);
    }
    float scalar(Object* value) {
        const auto n = static_cast<float>(py.number(required(value)));
        if (py.error() || !std::isfinite(n)) failed("Invalid numeric field");
        return n;
    }
    Vec3 vector(Object* value) {
        required(value);
        return {scalar(py.at(value,0)),scalar(py.at(value,1)),scalar(py.at(value,2))};
    }
    std::string text(Object* value) {
        auto p = py.text(required(value));
        if (!p) failed("Expected text");
        return p;
    }
    Frame extract(Object* row) {
        auto field=[&](const char* key){return required(py.item(row,key));};
        auto whole=[&](const char* key){return py.integer(field(key));};
        Frame f;
        f.player = vector(field("player"));
        f.mode=text(field("mode")); f.space=text(field("space")); f.name=text(field("name"));
        f.vehicle=text(field("vehicle")); f.message=text(field("message"));
        f.result=text(field("result")); f.notice=text(field("notice"));
        f.seconds=scalar(field("seconds")); f.speed=scalar(field("speed"));
        f.heading=scalar(field("heading")); f.elapsed=scalar(field("elapsed"));
        f.gold=whole("gold"); f.laps=whole("laps"); f.totalLaps=whole("totalLaps");
        f.boosts=whole("boosts"); f.crystals=whole("crystals"); f.target=whole("target");
        auto gates=field("gates");
        for (int j=0,n=py.length(gates); j<n; ++j) f.gates.push_back(vector(py.index(gates,j)));
        if (f.target>=0 && f.target<static_cast<int>(f.gates.size())) f.next=f.gates[f.target];
        auto actors=field("actors");
        for (int j=0,n=py.length(actors); j<n; ++j) {
            auto item = required(py.index(actors,j));
            f.actors.push_back({text(py.at(item,0)),vector(py.at(item,1)),scalar(py.at(item,2)),
                                scalar(py.at(item,3)),scalar(py.at(item,4))});
        }
        if (py.error()) failed("Invalid entity state");
        if (f.mode=="menu") {
            f.camera={f.player.x-0.85f,1.35f,f.player.z-3.1f};
            f.focus={f.player.x-0.85f,0.99f,f.player.z};
        } else {
            const bool mounted = f.vehicle!="avatar";
            const float behind=mounted ? 8.7f : 5.1f;
            const float distance=behind*std::cos(scalar(field("pitch"))*0.6f);
            f.focus={f.player.x,f.player.y+(mounted ? 1.55f : 1.25f),f.player.z};
            Vec3 offset{-distance*std::sin(f.heading), (mounted ? 2.75f : 1.5f)-behind*std::sin(scalar(field("pitch"))*.6f),
                        -distance*std::cos(f.heading)};
            f.camera={f.focus.x+offset.x,f.focus.y+offset.y,f.focus.z+offset.z};
            float range;
            if (level->collision.ray(f.focus,f.camera,range)) {
                auto factor=std::max(.10f, (range-.18f)/std::hypot(offset.x,offset.y,offset.z));
                f.camera={f.focus.x+factor*offset.x,f.focus.y+factor*offset.y,f.focus.z+factor*offset.z};
            }
        }
        return f;
    }
};
Game::Game(const Path& data,Renderer& renderer,Audio& audio) : impl(std::make_unique<Impl>(data,renderer,audio)) {}
Game::~Game() = default;
void Game::action(const char* key) {
    auto& s=*impl;
    s.py.dec(s.required(s.py.call(s.action,"(s)",key)));
}
Frame Game::update(float dt,float turn,float forward,float pitch,bool jump) {
    auto& s=*impl;
    auto row=s.required(s.py.call(s.update,"(ddddi)",dt,turn,forward,pitch,static_cast<int>(jump)));
    struct Release { Python& p; Object* v; ~Release(){p.dec(v);} } release{s.py,row};
    return s.extract(row);
}
const Collision& Game::collision() const { return impl->level->collision; }
}
