# Differences from the original

- Popup menus, message boxes, file pickers and the WRITE / MIDI-port dialogs use the
  operating system's native controls: on macOS they look like macOS. On Linux they are drawn
  inside the plug-in window (the file picker is the desktop's, or a simple built-in one).
- **The mouse on a knob:** turning one hides the cursor until the button comes up and holds
  it where the turn began, so the pointer never runs into the edge of the screen and stops
  the turn — you can keep dragging as long as you like — and it reappears exactly where it
  was. The original's OPTIONS → *Mouse position is restored after... → Knob turning* became
  *Mouse → Hide cursor when editing*, on by default and shared with the original's
  `restMouseKnob` setting.
- A few small additions to the editor: a right click on a knob opens the list of its values
  (the original has that on a double click; on the knob that gesture now sets the parameter
  back to its initialized value instead, and a double click on the parameter's field in the
  display still opens the list), a knob the display page has
  no parameter for is drawn half faded instead of looking like every other knob, a left click
  on the program number opens the program list (the original needs a right or double click),
  the **VOICES** parameter on the EMU page (see below), and these OPTIONS items: *Output gain*
  (see below), *Polyphony* (see below), *Down arrow -> next program* (the original's hidden
  `swapProgUpDn` setting), *Ask before loading banks/libraries* (on by default, like the
  original), *Support MIDI Program Change* (see below), *Keyboard* (see below),
  *Alternative Tunings* (see below) and *Zoom*
  (see below). OPTIONS is also regrouped: *Output
  gain* leads, then *Polyphony*, and the original's mouse-restore submenu and its separate
  *Right click on display -> scroll page* item are now one *Mouse* submenu.
- **The keyboard:** OPTIONS → *Keyboard → Enable keyboard control* (off by default) lets the
  editor be driven from the keys. The parameter under the focus — marked with a rectangle
  around its knob, and the one the display underlines — takes **Up/Down** (one step),
  **Page Up/Page Down** (ten), **Home/End** (its ends) and **Del** (what INIT would give it);
  **Tab** and **Shift+Tab** move between the knobs the page uses. **Alt+1/2/3**, **Alt+F**,
  **Alt+A**, **Alt+X** and **Alt+U** are the page buttons they stand for, pressed again to
  cycle that page's views as clicking the button does, **Alt+V** cycles the views on its own,
  and **Alt+L**, **Alt+E** and **Alt+M** walk the LFO, envelope and matrix pages. **Ctrl**
  (**Cmd** on macOS) with the left and right arrows steps through the programs, and with up and
  down through the banks; both wrap round, as the on-screen UP/DOWN arrows now do too. The other
  system's command key is left alone — Ctrl+arrows stay Mission Control's on macOS, and
  Windows keeps Win+arrows for snapping. The whole list is in OPTIONS → *Keyboard → Show key
  bindings...*.
  Anything else is left to the host, so its own shortcuts keep working — though *which* keys
  reach a plugin at all is the host's decision, and REAPER for one keeps those bound to its own
  actions unless *Send all keyboard input to plug-in* is on for the instance. A click anywhere
  in the editor takes the keyboard back. *Keyboard → Page memory* (on) remembers where each
  instance was left — its page, view and parameter — in the project, so it opens there again.
  The four LFOs share one view and the four envelopes another, by mouse as well as by key:
  moving to the next LFO keeps the view you were reading.
- **Window size:** the editor can be enlarged from 100% to 300% with OPTIONS → *Zoom* (or
  the window's corner, where the host allows it). It is drawn at the window's resolution
  rather than enlarged: the panel (labels, signal lines, frames, logo) as vector shapes
  measured from the original's picture, the knobs, buttons, LEDs and both displays from
  their state. The size is global (saved in `SQ8L.ini`).
- **DAW automation:** the host can control and automate 90 patch parameters, including
  filter cutoff and resonance, DCA 4 level and pan, oscillator levels and tuning,
  envelope times and levels, LFO rates and depths, and glide time. Automation edits
  the current sound in the edit buffer using the same discrete steps as the editor.
  Moving an exposed control in the editor also sends the change to the host for
  automation recording.
- **MTS-ESP:** OPTIONS → *Alternative Tunings* → *Enable MTS-ESP* makes the plug-in follow an MTS-ESP master's
  tuning, for microtuning and dynamic scales (off by default; the master's scale name then
  appears in the top bar). Each voice is retuned by its own resampling clock rather than by the
  SQ-80's pitch table, which is quantized to about 3 cents: the tuning is exact to a millionth
  of a cent while the oscillators, their relative detune and the sound itself are untouched.
  By default only the master's deviation from equal temperament is applied, so the SQ-80's own
  per-key pitch offsets (−1.5 to +0.5 cents, part of how it sounds) are preserved; *Correct
  SQ-80 per-key pitch offsets* tunes to the master's frequencies exactly instead. Pitch bend
  and glide keep the original's stepping either way. Both switches belong to the instance:
  they are saved with it in your project, not globally, so two instances can differ and a
  project recalls what it was set to.
- **Scala scales and keyboard mappings:** OPTIONS → *Alternative Tunings* → *Load Scala or KBM file* imports a local
  tuning for this instance. Load a scale (`.scl`), then optionally load a keyboard mapping
  (`.kbm`). A new scale starts with consecutive scale degrees on consecutive keys and
  middle C at its standard pitch. A mapping loaded on its own uses 12-tone equal temperament
  as the scale. Enabling MTS-ESP selects the master, and disabling it returns to the loaded
  local tuning. Click the checked filename entry and confirm to reset to the default tuning.
  Projects embed the tuning files, so they can reopen without the original files.
  VST2 chunks that contain local tuning data require this version or later. With the local
  tuning cleared, VST2 uses the original chunk layout again.
- **Program changes:** the original ignores them; OPTIONS → *Support MIDI Program Change*
  makes a program change select a sound. A program change picks that program number, and CC0
  (bank select) picks the bank A-D for the program changes that follow — until a CC0 arrives,
  a program change loads from whichever bank the editor is showing, and a CC0 naming a bank
  that does not exist makes the program change be ignored rather than snap to bank D. Both are
  received on any MIDI channel, like notes. The switch belongs to the instance and is saved
  with it in your project: a new instance responds, while a project saved by the original or
  by an earlier version of this port keeps ignoring program changes, so nothing you already
  have changes sound. Note that a program change replaces the edit buffer, so unsaved edits
  to the current sound are lost — the same as picking another program in the editor, which can
  at least ask first. The SQ-80 had no bank select at all: its 120 sounds were one flat range
  of program numbers (1-40 internal, 41-80 and 81-120 the two cartridge banks), which does not
  reach 512.
- **Output gain:** most soundbanks were written far louder than a modern project wants, so
  OPTIONS → *Output gain* cuts the instance's output by 6, 12, 18 or 24 dB (no cut by
  default). Each step is a halving, which only shifts the exponent of every sample: the sound
  is the same, quieter, with nothing added and no precision lost. The cut belongs to the
  instance and is saved with it in your project, so two instances can differ and a project
  recalls what it was set to; the value you last picked is also remembered globally (in
  `SQ8L.ini`) as the cut a newly created instance starts at. A project always wins over that:
  loading one that was saved with no cut puts the instance at 0 dB.
- **Tempo sync:** every LFO page has a FREE/SYNC switch beside FREQ (RESET and HUMAN are
  labelled RST and HUM now, to make room). With SYNC, FREQ is a note value at the host's
  tempo, from 16 bars (`16X`, X for bars) down to a 1/64 triplet, with dotted (`D`) and
  triplet (`T`) values; frequency modulation steps through the note values, and HUMAN has no
  effect (its knob is faded). With RST=OFF a synced LFO also follows the song position, so
  every voice is in step with the bars; with the transport stopped it keeps running at the
  host's tempo. The envelopes have the same switch on their second page, in place of MODE-:
  with SYNC, T1-T4 are note values, shortest first (0 = `64T` up to 35 = `16X`, T4 keeping its
  `R`), and TK and T1V (in T1 mode) have no effect (their knobs are faded). Both switches are
  stored in the program, and every program made before them is FREE.
- **Polyphony:** 8 voices like the SQ-80 by default, 1 to 64 with the **VOICES** parameter on
  the EMU page, right below VSTEAL. It belongs to the sound, so it is stored in the program
  and travels with it: into banks and libraries, and into the project your host saves. Every
  program that does not have it — anything made by the original SQ8L, any `.8XL` or bank
  file, any imported SysEx dump — plays with the SQ-80's 8 voices, exactly as it always did,
  and the original can still load a bank the port saved. OPTIONS → *Polyphony* overrides the
  parameter for one instance (*Set by program* by default) and is saved with that instance in
  your project, not globally. Changing the voices never interrupts anything: the notes that
  are playing keep playing, and soft voice stealing gets as many slots to fade out in as there
  are voices. With 8 voices the sound is bit-exact; with more, a performance changes only
  where the original would have stolen a voice. The output is not rescaled, so many voices
  sounding together are louder: use *Output gain* above if needed.
- Text (status bar, program name) uses Liberation Sans, a free font metrically compatible
  with Arial. At 100% the upright regular text comes from the hinted 11 px bitmap face
  (generated from the legacy 1.07.5 outlines), cropped to ink with a uniform one-pixel gap
  between letters; that reproduces the original's solid GDI pixels without the uneven side
  bearings. Larger sizes and italic text use the anti-aliased outline font.
- SEND/REQ to a hardware SQ-80/ESQ-1 over MIDI ports are not connected yet (SysEx import and
  export through files work).
- Two original bugs could not be reproduced and were made safe: an integer division by zero
  in the envelope SHAPE code for a few rare level/velocity combinations (the original
  crashed), and an uninitialised byte read in the "AM bug" emulation when oscillator 2 is
  edited while a note plays (the port uses the intended value).
- As in the original, sample rates below 44.1 kHz are not supported.
