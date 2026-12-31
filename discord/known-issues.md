# F1 05 PC: known issues shown in Discord #known-issues

How it works: every line starting with "- " is one issue (indented lines continue it). Anything else,
like these lines, is ignored. Add "(fixed-in: X.Y.Z)" at the end of an issue when a fix lands: until X.Y.Z is
released Discord shows "Fixed in X.Y.Z", after that the issue disappears. Write #channel-name for a channel.
English only, no em or en dashes. Discord is updated by the release workflow.

- On slower PCs, with 20 cars at the start and in the pit lane the frame rate can dip briefly below 50. If you play
  1.3.0, update to 1.4.0: it fixes the frame rate drops 1.3.0 introduced.
- Pausing on the starting grid, with all the cars in view, the pause menu runs at 25 fps. The race is not affected.
- The first race after installing compiles the graphics for your card once; the cache avoids it next time.
- With the software renderer (`gs = cpu`) the pause menu sometimes does not appear (the picture stays on the last
  race frame). It does not happen with the GPU renderer, the default.
- A black screen when entering a race was reported with a profile from an older memory card (GitHub issue #2).
  Creating a new profile fixes it; if it still happens to you, attach `F1-05.log` to that issue.
- The `.exe` is not code-signed (SmartScreen warning).
- AVX2 is not required, but older CPUs (such as Intel Ivy Bridge, 2012) may drop below 50 fps in races: the game then
  runs in slow motion.
- Changing the head in the player creation screen freezes the game; create the player without changing the
  head for now. (fixed-in: 1.0.2)
- PC CONTROLS (1.2.0): changed buttons only work in Quick Race, and in Time Trial the accelerate button can
  also accept in menus. Until the fix, keep the default buttons outside Quick Race, or set them in
  `config\controls.ini` (that applies everywhere, menus included). (fixed-in: 1.2.1)
