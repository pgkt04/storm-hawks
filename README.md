![Storm Hawks Sky Race](resources/offline.png)

| Playable now | Roadmap |
| --- | --- |
| Local pilot creation, gear collection, and shops | Online profiles |
| Explore on foot, by bike, and in flight | Shared world |
| Saharr and Cave time trials (crystals, ghosts) | Live multiplayer races |
| Local preset chat and trades between saved pilots | Live chat and trading |
| Local map editing and playtesting | Sharing custom courses online |

[Full feature list and controls](FEATURES.md)

# How to run

Windows with Python 3.12 and Visual Studio 2022 (Desktop development with C++ and CMake):

```powershell
python -I -B client/build.py --play
```

After building, run `out/client/SkyRace.exe`. Keep `app/` beside it. You only need a Python installation to build.

# Progress / demo

![Town, character creation, inventory and local chat](resources/progress.png)

![Flying over Saharr](resources/flight.png)

![Collecting a crystal in a Saharr time trial](resources/saharr.png)

![Editing the original town in Map Studio](resources/map-studio.png)
