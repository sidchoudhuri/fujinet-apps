# ISS tracker and APOD for the C64 Ultimate

Where the International Space Station is right now, on a world map, and NASA's Astronomy Picture of the Day in C64 multicolour, on a Commodore 64 Ultimate or Ultimate 64 with no FujiNet attached. It uses the Ultimate Command Interface (UCI) network target.

The ISS part is the [#FujiNet ISS tracker for C64](https://github.com/FujiNetWIFI/fujinet-iss-tracker) by Thomas Cherryhomes (map, satellite, position display), with the network side redone for the Ultimate. The picture of the day comes from [fujinet-uci-relay](https://github.com/sidchoudhuri/fujinet-uci-relay), which gets it from NASA and converts it to a C64 multicolour bitmap (160x184, between a title row and a key row; needs relay 1.3.4 or later).

## Use

Turn on the Command Interface (C64 Ultimate: Memory & ROMs > Command Interface; Ultimate 64 / Ultimate-II+: F2 > C64 and Cartridge Settings > Command Interface). At startup, enter the relay's name, for example `fujinet-relay.m0n.de`, or `host:port` for one on your own network. **S** changes it later.

Keys:

```
map       A          picture of the day
picture   < >        day before / after (also , . and the cursor keys)
          T          title, date, credit and explanation
          I          back to the map (also RUN/STOP)
```

The picture shows its title on the top row and the date and keys on the bottom row. The map updates every 10 to 12 seconds. A day whose APOD is a video shows the video's thumbnail; a day with nothing to show goes straight to its text.

## Build

Needs a current cc65 from git, and `c1541` from VICE for the disk image.

```
make          # iss-apod.prg
make disk     # iss-apod.d64
make C64U_DEBUG=1   # the result of every request on row 21, for testing
```

The server setting is saved as a file (`server`) on the drive the program was loaded from.

## License

GPL-3.0, like the ISS tracker. ISS tracker: Thomas Cherryhomes. C64 Ultimate version and APOD: Sid Choudhuri (m0nde).
