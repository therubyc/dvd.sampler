VST3 instrument for Windows x64 and, for the first time, macOS 11+ (Apple Silicon and Intel).

**New**
- **LIFE** varies every hit on its own. MACHINE adds tiny analog differences, GROOVE adds two-bar accents and slow level drift. New instances start with MACHINE at 40%, 0% turns it off.
- **Choke rules** HAT, TIGHT and TURN.
- **PLAY page:** the sample view stays visible while you turn knobs and shows what they do.
- **macOS version.**

Projects saved with 1.5 open with LIFE at 0% and keep their DNA settings.

**Windows:** close the DAW, extract the ZIP and copy the complete `dvd.sampler.vst3` folder to `C:\Program Files\Common Files\VST3`. The editor requires WebView2 Runtime.

**macOS:** the plugin is ad-hoc signed, not notarized. Close the DAW, unzip the download and run this in the extracted folder:

```sh
D=/Library/Audio/Plug-Ins/VST3
sudo mkdir -p "$D"
sudo rm -rf "$D/dvd.sampler.vst3"
sudo ditto dvd.sampler.vst3 "$D/dvd.sampler.vst3"
sudo xattr -cr "$D/dvd.sampler.vst3"
sudo codesign --force --deep --sign - "$D/dvd.sampler.vst3"
```

Then rescan plug-ins. dvd.machine stays at 1.4.2.
