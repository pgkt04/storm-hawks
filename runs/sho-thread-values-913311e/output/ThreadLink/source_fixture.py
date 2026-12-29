"""Construct an in-memory review overlay, never write C++, run a compiler or grant a site."""
from pathlib import Path
import json
import sys

here=Path(__file__).resolve().parent;sys.path.insert(0,str(here/'tools/lift/whole'))
import thread_link as t
root=Path(sys.argv[1]).resolve(); old=root/t.RUN[35]; idx=t.index(root,35,t.INDEX35); files=idx['source_snapshot']
base=old/'source/tools/lift'; changes={}
class Overlay:
    def __init__(self,rel=''):self.rel=Path(rel)
    def __truediv__(self,other):return Overlay(self.rel/other)
    def read_bytes(self):return changes[self.rel.as_posix()] if self.rel.as_posix() in changes else (base/self.rel).read_bytes()
    def rglob(self,pattern):return (Overlay(p) for p in ({k.removeprefix('tools/lift/') for k in files if k.startswith('tools/lift/')}|changes.keys()))
    def relative_to(self,where):return self.rel.relative_to(where.rel)
    def is_file(self):return True
    def is_symlink(self):return False
    def is_junction(self):return False
    @property
    def suffix(self):return self.rel.suffix

gen=Overlay()
def add(file,anchor,body):
    path='whole/'+file; a=anchor.encode(); b=body.encode(); before=(gen/path).read_bytes().replace(b'\r\n',b'\n')
    assert before.count(a)==1;changes[path]=before.replace(a,b)
add('main.cpp','machine.mutexes.emplace(machine.ram);','machine.mutexes.emplace(machine.ram);\n        machine.thread_ref.emplace(machine.ram);')
add('program.hpp','#include "mutex_guest.hpp"','#include "mutex_guest.hpp"\n#include "thread_issuer.hpp"')
add('program.hpp','std::optional<mutex_guest::State> mutexes;','std::optional<mutex_guest::State> mutexes;\n    std::optional<thread_value::Issuer> thread_ref;')
add('service.hpp','matrix_product, normal_product','matrix_product, normal_product, current_thread')
add('service.cpp','#include "mutex_create.hpp"','#include "mutex_create.hpp"\n#include "thread_value.hpp"')
add('service.cpp','case Service::thread_id: return {0, false, true};','case Service::thread_id:\n    case Service::current_thread: return {0, false, true};')
add('service.cpp','        mutex_create(m, frame);\n        break;', '        mutex_create(m, frame);\n        break;\n    case Service::current_thread:\n        current_thread(m, frame);\n        break;')
add('mutex_guest.hpp','#pragma once','#pragma once\nnamespace whole::thread_value { class Issuer; }')
add('mutex_guest.hpp','return owner_ == &ram && epoch_ == ram.snapshot_epoch();\n    }','return owner_ == &ram && epoch_ == ram.snapshot_epoch();\n    }\n    friend class thread_value::Issuer; // shares the single established thread ID, never a handle lookup\n    [[nodiscard]] bool accepts_thread(const Ram& ram, u32 id) const noexcept {\n        return ready(ram) && id && (!thread_ || thread_ == id);\n    }')
for name,pin in t.HANDLERS.items():changes['whole/'+name]=t.pinned(here.parent/'ThreadValue/tools/lift/whole'/name,pin)
def run():t.source_projection(gen,old,idx,True)
run();refused=[]
for label,path,data in [('shadow standard header','whole/optional',b''),('new generic import','whole/services.tsv',b'not permitted'),('changed host policy','whole/host_imports.json',b'{}'),('edited handler','whole/thread_value.hpp',b'not the reviewed header'),('second bootstrap','whole/main.cpp',changes['whole/main.cpp']+b'\nmachine.thread_ref.emplace(machine.ram);\n'),('altered direct gateway','whole/service.cpp',changes['whole/service.cpp'].replace(b') ? 5 : 6',b') ? 6 : 5')),('changed reader identity','whole/mutex_guest.hpp',changes['whole/mutex_guest.hpp'].replace(b'|| thread_ == id',b'|| thread_ != id'))]:
    oldval=changes.get(path);changes[path]=data
    try:run()
    except ValueError:refused.append(label)
    else:raise AssertionError('accepted '+label)
    finally:
        if oldval is None:del changes[path]
        else:changes[path]=oldval
print(json.dumps({'source_overlay':'in-memory, accepted','refused':refused},indent=2))
