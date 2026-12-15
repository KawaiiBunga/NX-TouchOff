# NX TouchOff

## What is it

A sysmodule for Atmosphère that turns the Switch touch screen off and back on whenever you want, with no reboot. It's handy for a screen that's broken or gets phantom touches. You flip it on and off from the Ultrahand overlay (or any overlay that toggles sysmodules). While it's on, nothing on the console sees touch input: not games, not the HOME menu, not overlays.

It needs firmware 22.0.0 or newer. I've tested it on 23.5.0.

## How it works

Firmware 22.0.0 added a system call (`hid:sys` command 1327, `SetTouchStateSuppressed`) that tells the input service to ignore the touch screen. touch-off uses that call. Nothing gets patched.

It comes as two sysmodules:

- **core** (`4200000000074C00`) starts at boot and stays hidden from Ultrahand. Every 100 ms it checks if the toggle is running. If it is, touch gets suppressed. If not, touch is left alone.
- **Touch Screen Off** (`4200000000074C01`) is the toggle you see in Ultrahand. All it does is stay running.

Why two? Ultrahand stops a sysmodule by killing it. A killed process can't undo anything, so if one module did the whole job, turning it off could leave touch dead until a reboot. With the split, the core notices the toggle is gone and turns touch back on.

## Install and use

1. Build it (see below) or [download the latest release](https://github.com/KawaiiBunga/NX-TouchOff/releases).
2. Copy what's inside `sd/` to the root of your SD card, merging with the `atmosphere` folder already there.
3. Reboot once.
4. Open Ultrahand and switch **Touch Screen Off** on. Touch stops right away. Switch it off and touch comes back.

To keep touch off after a reboot, set **Touch Screen Off** to auto-start in Ultrahand. You can also create an empty file at `atmosphere/contents/4200000000074C01/flags/boot2.flag` yourself.

While touch is off, you'll need buttons to use overlays.

## How to build

You need [devkitPro](https://devkitpro.org/wiki/Getting_Started) with the devkitA64 toolchain and libnx installed.

```
bash build.sh
```

The output goes to `sd/`. The script looks for devkitPro at `E:/tools/devkitPro`. If yours is somewhere else, set `DEVKITPRO` first, for example `DEVKITPRO=/opt/devkitpro bash build.sh`.

If you edit `core.json` or `toggle.json`, keep `min_kernel_version` and at least one entry in `service_access` in both. Atmosphère won't start a sysmodule missing either one, and it fails without showing any error.

## Support My Work

If you find my projects useful, consider supporting me on Ko-fi! Your support helps me continue creating and maintaining cool and useful things.

[![Support me on Ko-fi](https://cdn.prod.website-files.com/5c14e387dab576fe667689cf/670f5a02fcf48af59c591185_support_me_on_kofi_dark.avif)](https://ko-fi.com/kawaiibunga)
