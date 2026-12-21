# Chimera

An [AutoHotkey](https://www.autohotkey.com/)-inspired input system that works on my machine.

Intended to work with KDE/Wayland.
Consider this a v2 of [Wyvern](https://github.com/Bedrockbreaker/AutoHotKey-Scripts), my original AHK script repo.

---

Uses libevdev to grab devices specified in the config file (default `~/.config/chimera/config.ini`).
Internally modeled after the input systems found in game engines like Unity/Unreal, since that's what I'm familiar with.

Maybe I'll update this README to contain better information about building/using/editing, but for now proceed at your own risk.

## Building

For Debian/Ubuntu:

```sh
sudo apt install \
	build-essential \
	cmake \
	ninja-build \
	git \
	pkg-config \
	autoconf \
	automake \
	libtool \
	libudev-dev \
	libasio-dev \
	libevdev-dev \
	libsigc++-3.0-dev

cmake --preset debug
cmake --build --preset debug
```
