# Cricket on Vitruvian

The Haiku Cricket, built against Vitruvian's Haiku API.

    sudo apt install libcurl4-openssl-dev libssl-dev libaspell-dev aspell-en nlohmann-json3-dev
    make -f Makefile.vitruvian
    ./package-vitruvian.sh

Install the package with `sudo apt install ./cricket-irc_*.deb`. It is tied to the exact `vos` version it was built against.

## What differs from Haiku

- No update checker: Ablyss Package Manager does the updating.
- Double-clicking a channel in the channel list uses the event's click count (Vitruvian's BListView never sees a double click).
- DCC port mapping reads the default gateway from `/proc/net/route`.
- `netservices2` is left out. Nothing was sent through it: Gemini translation uses libcurl.
