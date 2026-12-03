# 5-card-stud

Client implementations for the 5CS Server. You can read more about how the server works by viewing the readme at: https://github.com/FujiNetWIFI/servers/tree/main/fujinet-game-system/5cardstud/server

## Platforms

#### Cross Platform
The `cross-platform` folder contains a shared C project that supports the following platforms. Please add new platforms to this project:
* Adam
* Apple II
* Coco (32KB+)
* C64
* C64 Ultimate (no FujiNet needed, see below)
* Ms-Dos

#### Atari
The `atari` folder contains a FastBasic project that supports Atari, and was the original implimentation before moving to the above C cross platform.

#### Archived
Previous iterations have been pushed into `archived`

## Testing in Emulators

#### FujiNet-PC
FujiNet-PC is available on the following platforms to test the game on emulators with no special changes.
* Atari
* Apple II
* Coco

#### C64

Open misc.h and follow the instructions above the `USE_EMULATOR` define

## C64 Ultimate (no FujiNet)

The C64 build can also run on a Commodore 64 Ultimate (or an Ultimate 64 / Ultimate-II+) with no FujiNet attached. It uses the Ultimate Command Interface (UCI) network target for its HTTP requests, so the Ultimate's own network connection is used.

Build it with:

```
make TARGETS=c64 C64U=1
```

(The C64 build needs a current cc65 from git; cc65 2.19 stops on a `drawCards` declaration in `gamelogic.h`.)

- **Command Interface:** turn it on in the Ultimate menu (C64 Ultimate: Memory & ROMs > Command Interface; Ultimate 64 / Ultimate-II+: F2 > C64 and Cartridge Settings > Command Interface). At startup the game checks for it, and for a network connection, and tells you if either is missing.
- **Server:** the Ultimate has no TLS, so the game talks plain HTTP to a server or relay you set at startup (`host` or `host:port`, up to 80 characters). Press **S** on the startup screen to change it. It can be:
  - [fujinet-uci-relay](https://github.com/sidchoudhuri/fujinet-uci-relay), which fetches it over HTTPS from the public server (play against everyone), on your own computer or hosted (Heroku, a NAS), or
  - your own copy of the [5 Card Stud server](https://github.com/FujiNetWIFI/servers/tree/main/fujinet-game-system/5cardstud/server) (`PORT=8080 go run .`).

  The game sends the URL in the path first (`/r/https/host/path`), which every relay takes, Heroku included; a game server answers that with 404, so the game then sends the full URL in the request line, as to a web proxy, and keeps doing so until the server is changed.
- **App keys and the server setting** are kept as files on the drive the game was loaded from (`fcs-server` and `*.key`), so run it from a writable disk or folder.

For testing, `make TARGETS=c64 C64U=1 C64U_DEBUG=1` adds a line on the status bar after every request (form, how it ended, HTTP status, bytes read, the Ultimate's status text).

The changes are in `src/c64/c64u.c` and behind `#ifdef C64U` in `src/c64/network.c` and `src/c64/appkey.c`; the normal C64 build is unchanged.
