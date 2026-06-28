# Cartridge

A GameBoy game written in C, for the **RetroArch**/**Gambatte** emulators.

**Nintendont** has 3 mini games:
- Bullet Hell, inspired by *Touhou Project*.
- Flappy Bird, based on the mobile game.
- Coinflipper, poor man's *Balatro*. 


## Team Members

* **Louis Bagnol** 
* **Alban Lembrez** 
* **Frederick Jeffcock**


## Getting Started

### Dependencies

To compile this project, you need the **lcc** (Little C Compiler) toolchain provided by the **GBDK-2020** library.

1. Download **GBDK-2020 (v4.5.0)** from the official releases:  [GBDK-2020 GitHub Releases](https://github.com/gbdk-2020/gbdk-2020/releases/tag/4.5.0) .
2. Extract the archive and add the `gbdk/bin` folder to your system's `PATH` environment variable so your terminal can access `lcc`.

### Clone

```bash
git clone git@github.com:EpitechPGE2-2025/G-ING-401-MPL-4-1-cartridge-1.git
cd G-ING-401-MPL-4-1-cartridge-1
```

### Build

Currently its only supported on **Linux** based devices.


To compile the source code into a standard Game Boy ROM binary, execute:
```bash
make 
```

To compile the game and instantly launch it using **RetroArch** run this command:
```bash
make run
```
Both of these commands build the `Nintendont.bg` binary that you will find at the root of your directory.
