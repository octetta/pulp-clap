# Skred/Pulp Scripting Reference

This document lists all available commands for `.skred` files loaded via CLAP plugin state.

## Category: Data

### `*=`

**Summary**: variable-times-equal slot val0 val1

---

### `/=`

**Summary**: variable-divide-equal slot val0 val1

---

### `/D`

**Summary**: resize-data count

---

### `/d`

**Summary**: data-to-wave slot rate mode offset

---

### `=`

**Summary**: variable-set slot value

---

### `=d`

**Summary**: assign a variable from an element of the d array =d var d-index

---

### `?d`

**Summary**: show-skode-data (summary)

---

### `D`

**Summary**: data-size

---

### `W*`

**Summary**: get a wavetable parameter to a variable

---

### `a=`

**Summary**: variable-plus-equal slot val0 val1

---

### `d*`

**Summary**: show an element from d array

---

### `d>r`

**Summary**: data-to-rec

---

### `r>d`

**Summary**: recording-to-data channel

---

### `s=`

**Summary**: variable-sub-equal slot val0 val1

---

### `v*`

**Summary**: get a voice parameter to a variable

---

## Category: Events

### `/ce!`

**Summary**: control-event responder remove/clear

---

### `/ce?`

**Summary**: control-event responder status

---

### `/ceb`

**Summary**: bind parser string to control event type key

---

### `/cer`

**Summary**: control-event responder bool

---

### `/cex`

**Summary**: bind external string slot to control event type key

---

### `?ce`

**Summary**: show control-plane event snapshot

---

### `?ce!`

**Summary**: clear outstanding control-plane events

---

### `ce`

**Summary**: control-plane user event id [value0 [value1 [value2]]]

---

## Category: Files

### `%cat`

**Summary**: print a text file

---

### `%cd`

**Summary**: change directory

---

### `%ls`

**Summary**: list directory [match-type [index|-1] ]

---

### `%pwd`

**Summary**: show vfs working directory

---

### `%z`

**Summary**: mount zip-or-directory asset root

---

### `%zu`

**Summary**: unmount zip asset root

---

### `/l`

**Summary**: skode-load num

---

### `/ls`

**Summary**: skode-load-string filename

---

### `/w`

**Summary**: wave-load num wave channel

---

### `/ws`

**Summary**: wave-load-string wave channel

---

### `GS<`

**Summary**: restore complete repl session zip using parser string filename

---

### `GS>`

**Summary**: save complete repl session zip using parser string filename

---

## Category: Filter

### `J`

**Summary**: filter-mode selector [mode] [character]; if character omitted, keeps current. mode 1=LP, 2=HP, 3=BP, 4=Notch, 5=Allpass. character 0=clean, 1=driven, 2=screamer

---

### `K`

**Summary**: filter-cutoff freq

---

### `Q`

**Summary**: filter resonance

---

### `fd`

**Summary**: filter-adsr depth

---

### `ft`

**Summary**: filter-adsr A D S R

---

## Category: Ksynth

### `/k`

**Summary**: ksynth-load num (verbose)

---

### `/ks`

**Summary**: ksynth-load num (verbose)

---

### `d>k`

**Summary**: data-to-ksynth-variable

---

### `k!`

**Summary**: run ksynth code in string buffer

---

### `k>d`

**Summary**: k results to d?

---

### `k>w`

**Summary**: load latest ksynth result into wave slot rate? mode? offset?

---

### `k?`

**Summary**: k show last results

---

### `ks`

**Summary**: run ksynth code in string buffer

---

### `kw`

**Summary**: wait for last ksynth request [timeout-ms]

---

### `kw>`

**Summary**: compatibility: copy latest ksynth result to data

---

### `w>k`

**Summary**: wavetable-to-ksynth-variable

---

## Category: Macros

### `/m`

**Summary**: remove-ands-macro [name]

---

### `/m!`

**Summary**: clear-ands-macros

---

### `<e`

**Summary**: external-string-to-skode external-index

---

### `<s`

**Summary**: parser-local string slot to parser string

---

### `?m`

**Summary**: show-ands-macros

---

### `e!`

**Summary**: execute-string num

---

### `e>`

**Summary**: skode-string-to-external external-index

---

### `e?`

**Summary**: show-execute-string [num]

---

### `s%`

**Summary**: format parser string with numeric args

---

### `s>`

**Summary**: parser string to parser-local string slot

---

### `s?`

**Summary**: show parser-local string slot [index]

---

## Category: Midi

### `/m?`

**Summary**: show MIDI ports, mask, routes, and binding counts

---

### `/mC`

**Summary**: clear all MIDI note and bend routes

---

### `/mL`

**Summary**: initialize MIDI and list input and output ports

---

### `/mR`

**Summary**: list MIDI note and bend routes

---

### `/mb`

**Summary**: bind parser string Skode template to filtered MIDI event

---

### `/mb?`

**Summary**: list MIDI-to-Skode bindings

---

### `/mbC`

**Summary**: clear all MIDI-to-Skode bindings

---

### `/mbd`

**Summary**: delete filtered MIDI-to-Skode binding

---

### `/mi`

**Summary**: open enumerated MIDI input port index

---

### `/miV`

**Summary**: create virtual MIDI input using parser string name

---

### `/mic`

**Summary**: close active MIDI input

---

### `/mo`

**Summary**: open enumerated MIDI output port index

---

### `/moV`

**Summary**: create virtual MIDI output using parser string name

---

### `/moc`

**Summary**: close active MIDI output

---

### `/mp`

**Summary**: route MIDI channel note and bend input to poly pool

---

### `/mpd`

**Summary**: delete MIDI channel-to-pool route

---

### `/mv`

**Summary**: route MIDI channel note and bend input to voice

---

### `/mvd`

**Summary**: delete MIDI channel-to-voice route

---

### `MO`

**Summary**: send one to three raw MIDI bytes

---

### `d>MO`

**Summary**: send the data array as raw MIDI bytes

---

## Category: Misc

### `?s`

**Summary**: show-skode-string

---

### `k`

**Summary**: adsr-mode bool

---

### `wt`

**Summary**: [name] wave-text-set wave-number

---

## Category: Modulation

### `A`

**Summary**: AM voice depth

---

### `C`

**Summary**: PD-mod voice depth

---

### `DD`

**Summary**: track-delay damping track [damping] [hp]; darkens/thins the feedback repeats

---

### `DF`

**Summary**: track-delay freeze track [0|1]; holds the current loop, stops writing new input

---

### `DG`

**Summary**: track-delay grit track [bits] [native]; bits=0 default(12), 1-16 explicit depth, native=1 bypasses quantization entirely

---

### `DL`

**Summary**: track-delay params track coarse fine feedback mod-freq mod-depth level

---

### `DL?`

**Summary**: show track delay params

---

### `DP`

**Summary**: track-delay pingpong track [0|1]; cross-feeds L/R feedback

---

### `DS`

**Summary**: track-delay tempo-sync track bpm division; 1.0=quarter, 0.5=eighth, 0.75=dotted-eighth

---

### `DT`

**Summary**: track-delay time-ms track ms; sets delay time directly in milliseconds

---

### `F`

**Summary**: FM voice depth

---

### `FB`

**Summary**: FF2 operator feedback amount

---

### `FF`

**Summary**: FM mode

---

### `G`

**Summary**: link-midi voice [voice]

---

### `H`

**Summary**: link-velo voice [voice [voice [voice]]]

---

### `L`

**Summary**: link-trigger-delay seconds

---

### `P`

**Summary**: pan-mod voice depth

---

### `XM`

**Summary**: ring modulation osc amount

---

### `c`

**Summary**: phase-distortion algo distortion

---

### `cd`

**Summary**: phase-distortion envelope depth

---

### `ct`

**Summary**: phase-distortion ADSR A D S R

---

### `ds`

**Summary**: track-delay send amount; active only for routed, centered, unmodulated voices

---

### `g`

**Summary**: glissando speed

---

### `s`

**Summary**: volume-smooth bool

---

## Category: Parser

### `*R`

**Summary**: return arguments as @0 through @9

---

### `?R`

**Summary**: show return registers without consuming them

---

### `clr`

**Summary**: clear parser argument stack

---

### `drop`

**Summary**: drop first parser argument

---

### `dup`

**Summary**: duplicate first parser argument

---

### `over`

**Summary**: duplicate second parser argument to front

---

### `rot`

**Summary**: rotate first three parser arguments left

---

### `swap`

**Summary**: swap first two parser arguments

---

### `wait`

**Summary**: blocking msec wait

---

## Category: Polyphony

### `/pg`

**Summary**: define voice group group source width [root-offset]

---

### `/pg!`

**Summary**: refresh free instances using voice group

---

### `/pm`

**Summary**: pool mode pool mode [priority [articulation]]

---

### `/pp`

**Summary**: define pool pool group base count [steal-policy]

---

### `/pp!`

**Summary**: refresh free instances in pool

---

### `/vg`

**Summary**: voice dependency graph voice [format [depth]]

---

### `?pg`

**Summary**: show voice groups

---

### `?pp`

**Summary**: show voice pools and allocations

---

### `pb`

**Summary**: pool pitch bend pool key semitones [cents]

---

### `pn`

**Summary**: pool note-on pool key note velocity [cents]

---

### `pr`

**Summary**: pool note release pool key [release-velocity]

---

## Category: Recording

### `/r`

**Summary**: sample-to-wave slot mode channel

---

### `/r?`

**Summary**: multitrack file recording status

---

### `/rg`

**Summary**: start multitrack file recording

---

### `/rs`

**Summary**: stop multitrack file recording

---

### `<r`

**Summary**: record duration source voice

---

### `>r`

**Summary**: normalize recording to string-named WAV file

---

### `^r`

**Summary**: record duration source voice ... markdown/html doesn't like <

---

## Category: Routing

### `?r`

**Summary**: show track routing

---

### `r`

**Summary**: route voice to track, 0=master only, 1..4=track/delay bus

---

### `rt`

**Summary**: track-name track

---

### `rv`

**Summary**: track-volume track dB

---

## Category: Runtime

### `-restart`

**Summary**: restart the audio engine [voices=v] [frames=f] [port=p]

---

### `-upwave`

**Summary**: stream wave data via START DATA CANCEL COMMIT

---

### `-wave`

**Summary**: dump wave slot as compressed base64

---

### `/a?`

**Summary**: show audio device and performance status

---

### `/ai`

**Summary**: select audio input index (-1 default, -2 off)

---

### `/als`

**Summary**: refresh and list audio input and output devices

---

### `/ao`

**Summary**: select audio output index (-1 default)

---

### `/f`

**Summary**: flag-mode num

---

### `/ff`

**Summary**: foreign C function slot arg...

---

### `/h`

**Summary**: show command help

---

### `/m_`

**Summary**: benchmark voice

---

### `/md`

**Summary**: midi-debug-mode bool

---

### `/q`

**Summary**: quit

---

### `/s`

**Summary**: system-show num

---

### `/t`

**Summary**: trace-mode num

---

### `/th!`

**Summary**: reset skred performance counters and peak load tracking

---

### `/th?`

**Summary**: skred service/thread health

---

### `/v`

**Summary**: verbose-mode num

---

### `I`

**Summary**: log-event bool

---

### `log`

**Summary**: log-enable bool

---

### `udp`

**Summary**: show-udp

---

## Category: Scope

### `/s?`

**Summary**: shared-memory scope status

---

### `/sg`

**Summary**: start shared-memory scope publication

---

### `/ss`

**Summary**: stop shared-memory scope publication

---

## Category: Sequencer

### `%`

**Summary**: pattern-modulus num

---

### `<x`

**Summary**: (pattern) step-string-to-skode step-number

---

### `>x`

**Summary**: goto-step #

---

### `?o`

**Summary**: show compiled opcode queue or pattern

---

### `?q`

**Summary**: show scheduled opcode queue

---

### `DO?`

**Summary**: conditional-string-if-gt-zero number [tag]

---

### `M`

**Summary**: tempo bpm

---

### `R`

**Summary**: repeat-string count delay [tag]

---

### `R!`

**Summary**: remove-events tag

---

### `R!!`

**Summary**: remove all queued events

---

### `RR`

**Summary**: repeat-string-tempo count delay [tag]

---

### `Y`

**Summary**: clear-pattern which

---

### `Z`

**Summary**: all-pattern-play-mode bool

---

### `Z?`

**Summary**: show all patterns

---

### `eR`

**Summary**: repeat-external-macro macro count seconds [tag]

---

### `eRR`

**Summary**: repeat-external-macro-tempo macro count beats [tag]

---

### `x`

**Summary**: set-step-string step

---

### `xa`

**Summary**: append step

---

### `xg`

**Summary**: goto-step #

---

### `y`

**Summary**: select-pattern which

---

### `yc`

**Summary**: pattern control-plane event publication bool

---

### `ym`

**Summary**: pattern-mute 0/1

---

### `ys?`

**Summary**: pattern dump for skrepl grid state

---

### `yt`

**Summary**: {note} pattern-text

---

### `z`

**Summary**: one-pattern-play-mode bool

---

### `z?`

**Summary**: one-pattern-play-mode bool

---

### `z??`

**Summary**: show all patterns

---

### `zg`

**Summary**: goto-pattern-step step

---

### `zq`

**Summary**: queue-pattern-start-stop mode

---

## Category: Voice

### `>`

**Summary**: copy-voice dest-voice

---

### `?`

**Summary**: show-voice

---

### `??`

**Summary**: show-active-voices

---

### `GS`

**Summary**: show global synth status

---

### `N`

**Summary**: detune-midi key cents

---

### `S`

**Summary**: voice-reset voice

---

### `T`

**Summary**: trigger

---

### `V`

**Summary**: main-volume loudness

---

### `\`

**Summary**: verbose-show-voice

---

### `___l`

**Summary**: delayed velocity amount (doesn't propogate)

---

### `a`

**Summary**: amp loudness

`a` set voice loudness (amplitude) in dB

---

### `ab`

**Summary**: amp bend (-1..1)

---

### `abp`

**Summary**: amp bend range (dB) [offset]

---

### `f`

**Summary**: freq hz

---

### `fb`

**Summary**: freq bend (-1..1)

---

### `fbp`

**Summary**: freq bend range (semitones) [offset]

---

### `l`

**Summary**: velocity amount

---

### `m`

**Summary**: mute-audio bool

---

### `n`

**Summary**: midi-freq note-number (cents)

---

### `p`

**Summary**: pan value

---

### `t`

**Summary**: adsr-set attack decay sustain release

---

### `v`

**Summary**: voice-select voice

---

### `v?`

**Summary**: show-voice

---

### `v??`

**Summary**: show-active-voices

---

### `vc`

**Summary**: voice control-plane event publication bool

---

### `vt`

**Summary**: [name] voice-text-set

---

## Category: Wave

### `/`

**Summary**: default-wave voice

---

### `/wex`

**Summary**: wave-expand wave

---

### `B`

**Summary**: wave-loop bool

---

### `BC`

**Summary**: bounded one-shot loop count

---

### `VL`

**Summary**: voice-loop-points start end; no args resets from wave

---

### `VS`

**Summary**: voice-set-points start end; no args resets from wave

---

### `VW`

**Summary**: voice-wave-show [voice] [width height]

---

### `W`

**Summary**: wave-show which-wave

---

### `WL`

**Summary**: wave-loop-points wave start end

---

### `b`

**Summary**: wave-direction mode

---

### `h`

**Summary**: sample-hold ratio [ratio] [mode]; if mode omitted, keeps current. ratio 0.0-1.0+, mode 0=hard, 1=smoothed, 2=jittered

---

### `q`

**Summary**: bit-crush bit-depth [bits] [curve]; if curve omitted, keeps current. curve 0=linear, 1=companded, 2=dithered

---

### `w`

**Summary**: wave-select which-wave interpolate? mode-override?

---

### `w!`

**Summary**: wave-lock

---

### `w*`

**Summary**: wave-nudge-reset

---

### `w<`

**Summary**: wave-nudge-len

---

### `w<>`

**Summary**: wave-auto-trim

---

### `w>`

**Summary**: wave-nudge-start

---

### `w>d`

**Summary**: wave-to-data

---

### `w>r`

**Summary**: wave-to-rec

---

### `w>w`

**Summary**: write wavetable to string-named WAV file

---

## Category: Wave-Specto

### `WS`

**Summary**: wave-show which-wave

---

