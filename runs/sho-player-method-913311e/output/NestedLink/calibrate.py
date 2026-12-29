"""Compare only invariant non-primary executable contributors across externally signed historical images.
No method-owner acceptance, disassembly, simulation or runtime action.
"""
import sys,json
from pathlib import Path
sys.path.insert(0,str(Path(__file__).resolve().parent))
from linked import INDEX,W40_SEAL,OLD,W40,pinned,unique_json
from physical import Image
from immutable import mapdata
from text_seal import seal

def run():
    data=[];maps=[];parts=[]
    for folder,idxsha in ((OLD,INDEX),(W40,W40_SEAL[1])):
        r=Path('runs')/folder;idx=unique_json(pinned(r/'INDEX.json',idxsha));p=pinned(r/'build/skyrace-offline.exe',idx['link']['sha256']);mp=pinned(r/'build/skyrace-offline.map',idx['integrity']['build/skyrace-offline.map']);im=Image(p,idx['link']['imports']);sy,by,part,_=mapdata(mp);data.append((im,mp,{}));maps.append((sy,by));parts.append(part)
    return {'purpose':'two-layout non-primary host text comparator calibration only','new_authority':False,'records':seal(*data,*maps,*parts,False)}
if __name__=='__main__':print(json.dumps(run(),indent=2,sort_keys=True))
