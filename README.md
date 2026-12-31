# Storm Hawks: Sky Race

![Storm Hawks Sky Race](resources/offline.png)

| Playable now | Roadmap |
| --- | --- |
| Human, Merb and Wallop pilots, gear collection, and shops | Online profiles |
| Explore on foot, by bike, and in flight | Shared world |
| Race against computer rivals | Live multiplayer races |
| Saharr and Cave time trials (crystals, ghosts) | |
| Local preset chat and trades between saved pilots | Live chat and trading |
| Local map editing and playtesting | Sharing custom courses online |

Choose **Customize** to change a pilot’s class, species, or appearance. **Face** zooms in for a closer look. If you have gear equipped, **Show gear** and **Show base** switch the preview. Editing the base outfit leaves your gear intact. Merb and Wallop are new playable adaptations of the supplied art.

# How to run

## macOS

On Apple silicon, use macOS 14 or later, Xcode Command Line Tools, and CMake 3.20 or later.

```sh
./client/build.sh --play
```

After the first build, open `out/client/SkyRace.app` in Finder. The app keeps your pilots and maps in its sandbox, outside the build folder.

On a MacBook, hold Option and drag for the middle mouse button. In Map Studio, use Command+I for Insert and Fn+Delete for forward delete. Hold Fn for the function keys if they control brightness or volume.

Run `./client/build.sh --check` for local tests and offline playthroughs with temporary pilots.

## Windows

Requires Visual Studio 2022 (**Desktop development with C++**), CMake, and Windows PowerShell.

```powershell
.\client\build.ps1 -Play
```

For subsequent launches, run `out/client/SkyRace.exe` directly. Keep `app/` beside it.

# Progress / demo

![Character creation](resources/character.png)

![Flying over Saharr](resources/flight.png)

![Collecting a crystal in a Saharr time trial](resources/saharr.png)

![Editing the original town in Map Studio](resources/map-studio.png)

![Earlier offline build](resources/progress.png)
