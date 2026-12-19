# Rift: A Survey of the Deep Plate

*A guide to Rift, a 41 HP reverberator for VCV Rack 2, from the JingleEngle plugin.*

---

## Prologue

There was a time, not so very long ago, when the only way to give a recording the sound of a large room was to own a large room. Engineers carried microphones into stairwells, basements and tiled washrooms, and the more fortunate studios kept a purpose-built echo chamber somewhere at the back of the building, where a loudspeaker and a microphone faced each other across a bare concrete space and listened, very patiently, to the walls.

In 1957 a German company called Elektromesstechnik shrank that room into a steel sheet. The EMT 140 suspended a thin plate, some two metres long, in a heavy frame, shook it with a transducer, and listened to the ripples with pickups. Vibrations raced across the metal, struck the edges, and returned again and again, each time a little fainter, until the whole sheet was humming with a dense shimmer that sounded, to the human ear, remarkably like space. It weighed roughly a quarter of a tonne. Studios bought them anyway.

Forty years later, in 1997, an engineer named Jon Dattorro published a paper in the *Journal of the Audio Engineering Society* describing how to do the same thing with arithmetic. His design, built in the style of David Griesinger's celebrated work at Lexicon, needed no steel at all: only a handful of delay lines, some carefully chosen numbers, and a computer fast enough to apply them some thirty thousand times a second. The numbers were the secret. Dattorro printed them in his paper, a few dozen constants, and engineers have been building faithful copies ever since.

One of the finest of those copies is **Plateau**, by Dale Johnson of Valley Audio, a reverb that a great many VCV Rack patches would sound poorer without.

Rift is Plateau with the lid taken off.

Every one of those few dozen constants, the numbers that Dattorro chose and that every faithful copy has preserved, is brought out to the panel as a knob, with its own attenuverter and its own CV input. You may leave them exactly where Dattorro put them, in which case Rift is Plateau, to a precision better than one part in a million. Or you may turn them. What happens then is the subject of this survey.

It should be said at the outset that nothing you do with these knobs will damage anything. The territory has been explored in advance, thoroughly and by machine, and every route that led to a crash, a silence or an explosion has been fenced off. Within the fences, you are free to go anywhere. Some of the places are beautiful. A few are very strange indeed.

---

## Contents

1. [How a Room Is Built from Numbers](#1-how-a-room-is-built-from-numbers)
2. [The Lay of the Land](#2-the-lay-of-the-land)
3. [First Contact](#3-first-contact)
4. [The Plateau Controls](#4-the-plateau-controls)
5. [The Bends: Principles](#5-the-bends-principles)
6. [The Deep Tier](#6-the-deep-tier)
7. [The Middle Tier](#7-the-middle-tier)
8. [The Shallow Tier](#8-the-shallow-tier)
9. [The Bend Utilities](#9-the-bend-utilities-amount-stock-random-slew)
10. [Safeguards](#10-safeguards)
11. [The Right-Click Menu](#11-the-right-click-menu)
12. [Expeditions: Some Things to Try](#12-expeditions-some-things-to-try)
13. [On Thrift](#13-on-thrift)
14. [When Things Seem Wrong](#14-when-things-seem-wrong)
15. [A Short Reference Card](#15-a-short-reference-card)

---

## 1. How a Room Is Built from Numbers

To understand what the bend knobs do, it helps to know, in outline, what is happening inside the machine. The outline is simpler than one might fear.

**A delay line** is a memory with a fixed length. Sound goes in at one end and comes out of the other a little later, unchanged. A delay line of 4,453 samples, at the 29,761 samples per second for which Dattorro designed his reverb, holds about 150 milliseconds of sound: the time it takes a sound wave to cross some fifty metres of air.

**An allpass filter** is a short delay line with a twist: part of what comes out is fed back to the input, and part of what goes in is passed straight through, with the two arranged so cunningly that every frequency emerges at exactly the volume it entered. Nothing is made louder or quieter. What changes is *time*: a single click goes in and a smeared, rapidly decaying cluster of clicks comes out. Allpass filters are the reverb designer's fog machine. Their character is set by a single number, the *coefficient*, which controls how much is fed back. Near zero, the fog is thin. Near one, it is thick, and lingers.

Dattorro's reverberator uses these two components in three stages.

**First, the input diffusers.** Four small allpass filters in a row take the incoming sound and smear it, so that a sharp drum hit arrives at the next stage already softened into a cloud. This is the difference between a sound entering a hall and a sound entering a hallway.

**Second, the tank.** This is the heart of the matter, and its shape gives the design its name among engineers: the *figure eight*. There are two halves, left and right. Each half is a chain of four elements: an allpass filter, a long delay line, a second allpass filter and a second long delay line, with filters and gain stages in between. What comes out of the end of the left chain feeds the start of the right chain, and what comes out of the end of the right chain feeds the start of the left. Sound circulates around this loop forever, crossing from side to side, each lap a little quieter than the last, while slowly wandering LFOs stretch and shrink the first allpass in each half so that the echoes never fall into a regular pattern. The eight lengths and two coefficients in this loop, all chosen by Dattorro with great care, determine nearly everything about the reverb's character.

**Third, the output taps.** The listener does not hear the end of the loop. Instead, seven *taps* read the circulating sound at chosen points along the delay lines, some adding and some subtracting, and their sum becomes the output. If the tank is the plate, the taps are the pickups, and moving them is very much like moving the pickups on a steel plate: the same vibration, heard from somewhere else.

That is the whole machine. Everything else (the filters that darken the tail, the knob that sets the size, the button that freezes it) is a refinement of those three stages. And every one of the numbers just mentioned, the lengths, the coefficients, the tap positions, the LFO speeds, is now yours to change.

---

## 2. The Lay of the Land

Rift's panel is 41 HP wide and divides cleanly into two territories.

**The left 12 HP is Plateau.** Every control Plateau has is here, with the same range, the same default and the same response, laid out in the same order. A Plateau user can sit down at Rift and find everything where their hands expect it.

- Along the top: the stereo **IN** jacks, the **PRE-DLY** knob with its CV jack, and the stereo **OUT** jacks. A small yellow lamp beside the OUT title shows when the output limiter is working.
- Below, in pairs and threes, each with a knob, an attenuverter and a CV jack: **DRY** and **WET**; **IN LO CUT** and **IN HI CUT**; **SIZE**, **DIFFUSION** and **DECAY**; **VERB LO CUT** and **VERB HI CUT**; and the modulation trio **SPEED**, **SHAPE** and **DEPTH**.
- Along the bottom: **HOLD** (a button, a gate jack, and a small yellow latch button beside it), **CLEAR** (a button and a trigger jack), **TUNED** and **DIFF** (two green latching buttons).

**The right 29 HP is the rift itself:** a grid of nine columns and four rows. Thirty-three of its thirty-six cells hold one bend each. Every bend cell contains the same three things: a knob above, an attenuverter at lower left, and a CV jack at lower right. The last three cells, at the bottom right, hold the controls that act on all the bends together: **AMOUNT**, **STOCK** and **RANDOM**, and **SLEW**. Each bend knob also carries a small red **lock** button at its upper right, and a **LOCKS** strip along the bottom of the grid acts on all the locks at once.

The bends are not arranged alphabetically, or by where they sit in the circuit. They are arranged **by how much they change the sound**, from most to least, reading left to right and top to bottom like a page of text. This order was not guessed. Each bend was swept across its range against a battery of test signals, and the change in the sound's spectrum was measured and averaged. The knob in the top left corner, GLOBAL, changed the sound more than twice as much as any other. The knob in the last bend cell, IN AP2, changed it least.

The size of each knob tells you which of three tiers it belongs to:

| Knob size | Tier | Bends | What to expect |
|---|---|---|---|
| Large | **Deep** | The first five | Each one, on its own, can turn the reverb into something else entirely |
| Medium | **Middle** | The next twelve | Strong colour changes; the reverb stays recognisably a reverb |
| Small | **Shallow** | The last sixteen | Texture and detail, best heard on a long tail or in combination |

Each tier also has its own border colour, so the frontiers can be seen at a glance: **teal** for the deep tier, **orange** for the middle tier and **lavender** for the shallow tier. The three utility cells at the end are bordered in copper.

---

## 3. First Contact

Before setting out across new territory, it is wise to know the way home. Here is a five-minute introduction.

1. Add Rift to a patch. Patch a sound into **IN L** (a single cable to either input feeds both sides) and patch **OUT L** and **OUT R** to your mixer or audio interface. Something with clear attacks, a plucked sequence or a drum loop, makes the changes easiest to hear.
2. Listen. With every bend at its stock position, this is Plateau. Turn up **DECAY** and **SIZE** until you have a long, lush tail; it is much easier to hear what the bends are doing to a big space than to a small one.
3. Now take hold of the top-left knob, **GLOBAL**, and turn it slowly anticlockwise. The hall shrinks around you. Its walls draw in, its echoes quicken, and somewhere around a quarter of the way it stops sounding like a room and starts sounding like a metal object being struck. Turn it back.
4. Press the blue **RANDOM** button. Every one of the thirty-three bends jumps to a new, randomly chosen position, gliding there over the **SLEW** time. Press it a few more times. Each press is a new world.
5. When you have had enough of exploring, press the red **STOCK** button, and you are home: Plateau, exactly.

Two further habits are worth acquiring early. **Double-click** any bend knob to send that one knob back to its stock value. And **hover** over any bend knob to see its full name, its rank among the thirty-three, and the value Dattorro originally gave it.

---

## 4. The Plateau Controls

These behave exactly as they do in Plateau, and anyone who knows Plateau may skip this chapter. For everyone else, here they are in panel order.

**IN L / IN R.** The stereo input. With only one jack patched, that signal feeds both sides.

**PRE-DLY** delays the onset of the reverb by up to 500 milliseconds, so that the dry sound is heard cleanly before the space answers it. Its CV jack works on an exponential scale; its sensitivity is set in the right-click menu.

**OUT L / OUT R.** The stereo output: the dry signal mixed with the reverb. The yellow lamp beside the OUT title glows while the output limiter is reducing the level (see [Safeguards](#10-safeguards)).

**DRY** sets the level of the untouched input in the output, from silent to full. It starts at full. For a send-and-return setup, where the mixer provides the dry signal, turn it to zero.

**WET** sets the level of the reverb itself. It starts at half.

**IN LO CUT** and **IN HI CUT** filter the sound *before* it enters the reverb. Both start fully clockwise, which means wide open: nothing is cut. Turning **IN LO CUT** anticlockwise thins the bass going in; turning **IN HI CUT** anticlockwise darkens the treble going in. Since the reverb can only reverberate what it receives, these are the cleanest way to stop a kick drum from turning into a rumble.

**SIZE** scales every length in the tank together, from a cupboard to a cathedral. It starts at half. Moving it while sound is in the tank bends the pitch of the tail, which is either a fault or a feature depending on your taste.

**DIFFUSION** sets how thickly the tank smears its echoes, by scaling the two allpass coefficients inside the loop (the bends TK G1 and TK G2). At low values those allpasses pass the sound almost untouched, and the tail becomes a pattern of distinct, audible echoes; at high values the echoes blend into a smooth wash. It starts at full.

**DECAY** sets how long the tail lasts, from a brief bloom to a near-infinite sustain. It starts at about the middle.

**VERB LO CUT** and **VERB HI CUT** filter the sound *inside* the tank, on every lap of the loop. Because the filtering is repeated, its effect accumulates: a gentle high cut inside the tank produces a tail that grows steadily darker as it fades, which is just what real rooms do, since air and soft furnishings absorb the high frequencies first. Both start fully clockwise, wide open.

**SPEED**, **SHAPE** and **DEPTH** control the four LFOs that gently stretch and shrink the tank's first allpass filters. **SPEED** sets how fast they move, **SHAPE** sets the waveform they follow, and **DEPTH** sets how far. A little modulation is what keeps a digital reverb from ringing like a metal pipe; a lot of it produces a seasick chorus. DEPTH starts with just a touch; SPEED starts at its slowest.

**HOLD** freezes the reverb. While it is held, the loop stops losing energy and its damping filters step aside, so the tail hangs in the air indefinitely. Press and hold the button, or send a gate to the jack beside it. The small **yellow latch button** changes HOLD from momentary to toggled, so that one press freezes and the next press releases.

**CLEAR** empties the tank. It fades the reverb out over a few milliseconds, wipes the tank clean, and fades back in, so that the clearing itself does not click. Press the button or send a trigger to its jack.

**TUNED** (green) changes the meaning of SIZE. Instead of a room size, SIZE now picks a much smaller tank length across a five-octave range, short enough for the tank to resonate at an audible pitch. The reverb becomes a resonator: feed it noise or drums and it sings. This mode can ring loudly; the output limiter will keep it in bounds.

**DIFF** (green) switches the input diffusers in or out. It starts on. With it off, the incoming sound enters the tank without its initial smearing, and the early part of the reverb becomes grainier and more distinct.

**The CV inputs.** Every knob in the Plateau section that has a CV jack also has an attenuverter, which starts at zero. Turn the attenuverter up to let the CV in, or below the centre to invert it. At full, 10 volts sweeps the knob through its whole range.

---

## 5. The Bends: Principles

Before we descend into the individual tiers, a few principles hold for all thirty-three bends.

**Stock is the reference point.** Every bend starts at Dattorro's original value. Most knobs therefore start in a position that is not at the centre of their travel: the ranges were set by what proved safe and interesting, not by symmetry. The hover tooltip always shows the stock value.

**Three kinds of number.** Bends come in three flavours, and their tooltips show their values accordingly:

- **Multipliers** (shown as ×). Lengths, tap positions, LFO rates and GLOBAL are multipliers on the stock value. ×1 is stock; ×2 doubles it; ×0.5 halves it. Internally these knobs move in octaves, so equal turns give equal *ratios*, which is how the ear judges time and pitch.
- **Coefficients** (plain numbers). The four allpass coefficients are shown as the raw value, from just under −1 to just under +1. Their stock values are not zero.
- **Special cases.** TWIST is an angle in degrees; LOOP and SPLIT are plain numbers around 1; DC CUT is a frequency in hertz.

**Each bend has its own CV.** The attenuverter at the lower left of every cell starts at zero. Turn it up and the voltage at the jack beside it moves the knob: **at full, ±10 V sweeps the knob through its entire range**, centred on wherever the knob is set. Modulation can never push a bend past its tested limits, however hard it is driven.

**Every bend glides.** Bend knobs and their CVs do not take effect instantly; they glide to their new value over the time set by the **SLEW** knob. This is not mere smoothness for its own sake. Changing the length of a delay line abruptly makes its output jump, and a jump is a click. With a little slew, the length changes continuously instead, and what you hear is the natural pitch bend of a moving delay, the same effect as a tape machine slowing down.

**AMOUNT sits over everything.** The AMOUNT knob fades all the bends together between stock Plateau (0 %) and wherever you have set them (100 %). It is the master control for the whole rift. See [Chapter 9](#9-the-bend-utilities-amount-stock-random-slew).

---

## 6. The Deep Tier

*Large knobs. Ranks 1 to 5. Any one of these, alone, can change the reverb's identity.*

### 1. GLOBAL: the reference rate

Range ×⅛ to ×1.41. Stock ×1 (Dattorro's 29,761 Hz).

Every length in Dattorro's design is specified as a number of samples at a reference rate of 29,761 per second, and every implementation converts those numbers to its own sample rate by proportion. GLOBAL alters that proportion. In effect, it scales *every* length in the machine at once, the input diffusers, the tank, the output taps and the reach of the LFOs, while leaving the relationships between them intact.

The result is something no single control in an ordinary reverb can do: the whole structure shrinks or grows as a single object, like a model of a cathedral being reduced to the size of a matchbox. Turned down to ×½, the hall becomes a room. At ×¼ it becomes a box. Towards ×⅛ the echoes come so fast that they fuse into pitch, and the reverb rings like struck metal. Turned the other way, the space grows a little beyond Dattorro's own; the range stops at ×1.41 because the tests found the tank beginning to run away beyond it.

Turning GLOBAL with a long slew produces a slow, continuous warp of the whole space, rather like the Doppler shift of a vast object passing by. It is the single most dramatic control on the panel, by a wide margin: the measurements put its effect at more than twice that of the second-ranked knob.

### 2. LOOP: the loop gain

Range 0.5 to 1.08. Stock 1.0.

The figure-eight loop does not lose energy by itself; it is DECAY that makes each lap quieter. LOOP is an extra multiplier on that loss. Below 1, every lap loses more than DECAY intends, and the tail shortens and thins, the room becoming deader. At 1, the loop behaves as Plateau's does.

Above 1, the loop *gains* energy on every lap, and the reverb becomes an oscillator. A single sound sent in will grow, lap by lap, until it meets a soft *rail*, a gentle limit inside the loop, where it settles into a sustained, slowly evolving drone. LOOP is the only control on Rift whose purpose includes self-oscillation, and for that reason the runaway guard (see [Safeguards](#10-safeguards)) stands aside whenever LOOP is above 1. Use HOLD's opposite, **CLEAR**, to silence the drone, or bring LOOP back below 1 and let it fade.

### 3. L DL1 and 4. R DL1: the first tank delays

Range ×1/16 to ×4. Stock 4,453 samples (left) and 4,217 samples (right).

These are the longest single elements in the tank, the first long delay in each half of the figure eight. Together they set most of the time a sound takes to make one lap. Shortening them tightens the space and pushes the tank towards ringing at a pitch; lengthening them stretches it into a slow, cavernous echo in which individual repeats can begin to be heard.

The real interest lies in turning them *apart*. Dattorro made the two sides deliberately unequal, so that the left and right halves would never fall into step. Exaggerate the difference and the stereo image widens and twists; make them equal and the left and right begin to echo each other in lockstep, which narrows the image and adds a faint metallic resonance.

### 5. TK G2: the second tank allpass coefficient

Range −0.99 to +0.9. Stock +0.7.

This sets the strength of the second allpass filter in each half of the tank: how thick the fog is at the middle of each half-loop. (The DIFFUSION knob scales it, so its effect is strongest with DIFFUSION at full, as it starts.) Towards zero, the tail becomes sparse and grainy, a hall of hard surfaces. Towards the top of its range it becomes dense and smooth.

Below zero, the filter's character inverts: the smearing it applies flips sign, and the tail takes on a hollow, phasey colour that no ordinary reverb setting produces. The top of the range stops at +0.9 rather than approaching 1 because the tests found this coefficient, in combination with others, could push the tank into runaway.

---

## 7. The Middle Tier

*Medium knobs. Ranks 6 to 17. Strong colours; the reverb remains a reverb.*

### The remaining tank lengths: R AP2, L DL2, R DL2, L AP2, R AP1, L AP1

Ranks 6, 7, 8, 10, 11 and 12. Range ×1/16 to ×4 each.

These are the six other elements of the figure eight: the second long delay in each half (**L DL2**, **R DL2**) and the three allpass filters' lengths (**AP1** and **AP2** on each side). Stock values in samples: L AP1 672, L AP2 1,800, L DL2 3,720; R AP1 908, R AP2 2,656, R DL2 3,163.

The delays behave much as their deep-tier companions do, setting the timing of the loop. The allpass lengths are subtler: they set the *grain* of the smearing in each part of the loop. Long allpass lengths give coarse, audible flutters, like a room with a few large reflective surfaces; short ones give a fine, almost silky texture. Shortening an allpass a long way turns it into a small resonator, and several of them together can lend the tail a faint chord.

A useful technique is to choose one side and leave the other alone. Bending only the left half of the loop makes the reverb's two channels age differently, which produces stereo movement that grows as the tail decays.

### 9. TWIST: the loop rotation

Range −180° to +180°. Stock 0°.

At the crossing point of the figure eight, the end of each half feeds the start of the other. TWIST rotates that crossing, as if the two signals were the two coordinates of a point and the point were turned through an angle. At 0°, left feeds right and right feeds left, exactly as Dattorro designed. At 90°, the feeds are exchanged, and one of them is inverted. At 180° both are inverted. The intermediate angles blend the two.

Because the rotation is applied on every lap, its effects accumulate. Small angles give the tail a slow stereo swirl; larger ones make the energy spin between the channels, and certain angles produce distinctly pitched or comb-like colours as the circulating sound partially cancels itself. A rotation, unlike most of the bends, cannot add energy to the loop: it only moves it around.

### 13. TK G1: the first tank allpass coefficient

Range −0.99 to +0.99. Stock −0.7.

The coefficient of the first allpass in each half, the one the LFOs move. Dattorro set it negative; bringing it towards zero thins the early density of the loop, and taking it positive changes the colour of the diffusion in the same way TK G2's inversion does, though more gently.

### 14. IN G2: the second input diffusion coefficient

Range −0.99 to +0.99. Stock +0.625.

The strength of the last two input diffusers. It shapes how smeared a sound is when it arrives at the tank. Turned down, attacks stay sharp and the reverb's onset becomes a distinct cluster of early echoes. Turned up, the onset blurs into a soft swell. Negative values give the onset a hollow, slightly synthetic quality. (These two input coefficients are fixed in Plateau; the DIFFUSION knob on the left acts on the tank instead, and the DIFF button switches the input diffusers in or out altogether.)

### 15. TAP2 and 17. TAP3: the leading output taps

Range ×1/16 to ×4. Stock 2,974 and 1,913 samples.

Two of the seven listening points along the tank (the others are in the shallow tier). Moving a tap does not change the reverb itself, only *where it is heard from*. Pulling a tap towards the start of its delay line brings earlier, brighter, more distinct reflections into the output; pushing it further along brings in later, more diffused ones. These two had the strongest effect of the seven in the measurements, because they carry much of the reverb's early body.

Note that, as in Plateau, the taps do not follow the SIZE knob. This curious mismatch is part of Plateau's character, and Rift preserves it.

### 16. EXCUR: the LFO excursion

Range ×1/16 to ×2. Stock ×1 (16 samples per unit of DEPTH).

How far, at most, the four LFOs can stretch the tank's first allpass filters. EXCUR multiplies the reach of the DEPTH knob. Turned down, even full DEPTH produces only a faint shimmer. Turned up, modulation becomes pronounced: a chorus, a seasick wobble, a tape on a failing motor. The range stops at ×2 because larger excursions, combined with fast LFOs, were found to let the tank run away.

---

## 8. The Shallow Tier

*Small knobs. Ranks 18 to 33. Texture and detail.*

These sixteen bends change the sound least on their own, and they are best explored on a long, sustained tail, or several at a time. None of them should be dismissed on that account. Small changes compound; a handful of shallow bends turned together can transform a reverb as surely as a single deep one.

### The input diffuser lengths: IN AP3, IN AP4, IN AP1, IN AP2

Ranks 18, 27, 31 and 33. Range ×1/16 to ×8. Stock 379, 277, 141 and 107 samples (at the reference rate).

The lengths of the four small allpass filters that soften the sound before it reaches the tank. Lengthening them stretches the onset into a slow, grainy smear, rather like a sound heard through a long corridor before it enters the hall. Shortening them makes the onset brighter and tighter. These have a wider range than the tank lengths, up to ×8, because the input stage proved far more tolerant.

### The remaining output taps: TAP5, TAP6, TAP1, TAP4, TAP7

Ranks 19, 21, 23, 25 and 28. Range ×1/16 to ×4. Stock 1,990, 187, 266, 1,996 and 1,066 samples.

The other five listening points. Of particular interest are **TAP6** and **TAP1**, which Dattorro placed very early in their delay lines, at 187 and 266 samples: they carry the reverb's first, freshest reflections. Stretching them later softens the onset; pulling them earlier still makes it sharper. Moving several taps by different amounts scatters the listening points along the tank, and the output begins to sound less like one large space and more like several smaller ones heard at once.

### The LFO rates: LFO3, LFO1, LFO4, LFO2

Ranks 20, 22, 24 and 26. Stock 0.12, 0.10, 0.18 and 0.15 (relative rates).

Plateau's modulation uses four LFOs, each with its own rate, and SPEED scales them all together. These bends change each one individually. **LFO1** and **LFO3** reach from ×1/16 up to ×64: fast enough to turn gentle modulation into a shimmering, metallic vibrato. **LFO2** and **LFO4** reach only to ×1.41, because faster settings for those two were found, in the tests, to destabilise the tank.

Setting the four rates to simple ratios of one another (all equal, or doubling from one to the next) makes the modulation regular and audible as a pattern. Dattorro chose unrelated values precisely to prevent this; whether you wish to prevent it is entirely your affair.

### 29. DC CUT: the output DC blocker

Range 1 Hz to 1,024 Hz. Stock 20 Hz.

A filter at the very end of the chain that removes any offset or sub-audible rumble from the reverb's output. At stock it is invisible. Raised, it becomes a steep, simple low cut on the reverb alone, thinning the tail without touching the dry signal. Lowered, it lets the deepest frequencies through, which may be wanted for drones and is otherwise best left alone.

### 30. IN G1: the first input diffusion coefficient

Range −0.99 to +0.99. Stock +0.75.

The companion to IN G2, acting on the first two input diffusers. Its effect is similar but milder.

### 32. SPLIT: the decay split

Range 0 to 2. Stock 1.

On every lap of the figure eight, the DECAY setting removes a certain amount of energy, and Dattorro removes it in two equal portions: half part-way round each half-loop, half at the crossing. SPLIT moves the balance between those two places while keeping the total the same. At 0, all the decay is applied at the crossing; at 2, all of it part-way round. The tail's length barely changes, but its *texture* does, subtly: the internal balance between the two halves of the loop shifts, which can make the tail slightly smoother or slightly more grainy as it fades. It is the most delicate of all the bends, and the measurements agree.

---

## 9. The Bend Utilities: AMOUNT, STOCK, RANDOM, SLEW, LOCKS

The last three cells of the grid, and the strip beneath it, control the bends as a body.

### AMOUNT

A knob from 0 % to 100 %, starting at 100 %, with a CV input. It fades **all thirty-three bends together** between stock Plateau (0 %) and their current settings (100 %). At 50 %, every bend sits exactly halfway between Dattorro's value and yours.

This is the most musical control on the panel. A carefully built bend can be introduced gradually over a phrase, or brought in only on certain notes. The CV input adds 0 to 10 V on top of the knob, so the usual arrangement is to set the knob to zero and let an envelope or LFO open the rift.

### STOCK

A red button, with a trigger jack to its right. It sends **every bend back to its stock value** at once, gliding there over the SLEW time. The trigger jack does the same on a rising edge above about 1 V, so a sequencer can return the reverb to Plateau at the end of a phrase. The button lights while a trigger is high.

STOCK affects only the bends. The Plateau controls, the bends' attenuverters and the SLEW knob are left as they are.

### RANDOM

A blue button, with a trigger jack to its right. It gives **every bend a new random value** within its tested range, gliding there over the SLEW time. The trigger jack does the same on a rising edge above about 1 V, which makes it possible to re-bend the reverb in time with a clock, so that every bar, or every fourth beat, the space itself changes.

Like STOCK, RANDOM touches only the bend knobs. Since every value it picks lies within the tested ranges, nothing it does can harm the patch, although with thirty-three bends moving at once it will occasionally choose something very loud, very small or very odd. That is rather the point.

### SLEW

A knob from 1 ms to 2 s, starting at 50 ms, with its own attenuverter and CV input. It sets **one glide time for all the bend knobs and their CVs**, so that changes to the bends take effect smoothly rather than at once.

The default of 50 ms is chosen to prevent clicks while still feeling immediate under the hand. In the tests, a bend knob turned at normal speed with no slew produced spikes of more than three hundred times the normal high-frequency level; with 30 to 100 ms of slew, none of them clicked at all. Longer slews turn every change into a slow morph: a RANDOM trigger with two seconds of slew becomes a slow migration from one space to the next, the delay lines bending in pitch as they stretch.

At full, ±10 V at the SLEW CV jack sweeps the whole range, so a voltage can tighten or loosen the glide as the music requires.

The small **red lamp** to the right of the SLEW title is the **GUARD** lamp, described in the next chapter.

### Locks

Every explorer, sooner or later, finds a place worth keeping. A tail with exactly the right shimmer, a resonance tuned just so, and then one press of RANDOM too many, and it is gone.

The locks are for that moment. At the upper right of every bend knob sits a small button. Click it and it lights a bright red: that knob is now **locked**, and RANDOM will pass it by. Its button, its trigger and the menu's *Randomize bends only* all leave it exactly where it is, and so does Rack's own Randomize (Ctrl+R). Click again and the light goes dark; the knob is free once more. A locked knob still turns by hand, still answers its CV, and still returns home when you press STOCK, which resets every bend, locked or not. The locks are saved with the patch.

The **LOCKS** strip along the bottom of the grid acts on all thirty-three locks together. Each of its three buttons has a trigger jack beside it, answering a rising edge above about 1 V:

- **INVERT** turns every lock over: the locked knobs are freed, and the free ones locked. Lock the handful you want to change, press INVERT, and RANDOM now changes only those.
- **RESET** unlocks every knob.
- **RANDOM** locks a random half of the knobs, a fresh choice each time. Patched to a slow clock alongside the main RANDOM trigger, it makes each new world keep a different part of the last one.

The buttons light while they are pressed or triggered.

---

## 10. Safeguards

It is one thing to build a machine with thirty-three new controls. It is quite another to promise that no combination of them will bring the machine down. Rift makes that promise, and the following pages explain how it is kept.

Changing Dattorro's constants carelessly can fail in several distinct ways. A delay length can exceed the memory set aside for it. An output tap can be told to read beyond the end of its line, which in a release build of Plateau's code would mean reading memory that belongs to something else, and Rack would crash. An allpass coefficient of exactly 1 divides, in effect, by zero. And certain combinations of perfectly reasonable settings can make the loop amplify itself without limit, so that a reverb tail grows, over a few seconds, to the largest number the computer can represent and then to *infinity*, at which point every module downstream falls silent.

Each of these was found the systematic way. Every bend was pushed far beyond any range it now has, in seven deliberately harsh situations, and many thousands of fully random combinations were played through the reverb and examined. The ranges you see on the panel are what remained when every dangerous region had been removed. Then the fences were added:

- **Every delay line has a fixed 2.5-second memory**, allocated when the sample rate is set, and every length and tap is clamped inside it. Nothing is ever allocated while audio is running.
- **Allpass coefficients are hard-limited to ±0.995**, and the knob ranges stop well short of that.
- **Anything that is not a number is removed.** Should the tank ever produce an infinite or undefined value, it is cleared at once, and the output is checked again before it leaves the module. In some ten thousand test renders, this never actually happened; it is there because the cost of being wrong would be so high.
- **Bend CV cannot exceed the tested ranges**, however large the voltage.

### The runaway guard

Some combinations of bends make the reverb gather energy by itself, even with LOOP below 1: short lines with fast LFOs, for example, or coefficients close to their limits. These do not crash anything, but a tail that grows instead of fading is not usually what one wants from a reverb.

The **runaway guard** watches the energy circulating in the loop after the input falls quiet. If it keeps climbing, the guard gently reduces the loop gain until the tail decays again, and remembers the safe level for those settings. While it is working, the red **GUARD** lamp beside the SLEW title lights up.

The guard is careful to stay out of the way. It never acts on stock settings: in four hundred randomly generated Plateau patches, it engaged on none. And it stands aside entirely while **HOLD** is active, or while **LOOP** is above 1, because in both cases sustain is exactly what was asked for. (In those cases, a soft rail inside the loop keeps the level bounded instead.) It can be switched off in the right-click menu by those who prefer their runaways untamed.

### The output limiter

The final safeguard sits at the output, after the dry and wet signals are mixed. About one in fifty fully random settings rings loudly enough, while sound is going in, to exceed a sensible output level; Plateau's own TUNED mode can do the same with no bends at all. The **output limiter**, which is on by default, takes care of these.

It does not simply cut off the peaks, which would sound harsh. Instead it follows the level of both channels together and, as the signal comes within 6 dB of the ceiling, turns the volume down gradually, holding loud material about 3 dB below the ceiling. It reacts within about a millisecond and lets the level back up over about a quarter of a second. Should a very sudden transient slip past it, a gentle saturator just below the ceiling rounds it off, so that nothing ever passes the ceiling at all.

Because it has no lookahead, it adds no delay, and below its threshold it does nothing whatever: Rift still matches Plateau sample for sample. The **yellow lamp** beside the OUT title glows while it is working, brighter the more it is turning things down. The ceiling (5, 8 or 10 volts; 8 by default) and an off switch are in the right-click menu.

---

## 11. The Right-Click Menu

Right-click on an empty part of the panel and, below Rack's usual entries, you will find:

**Panel theme.** *JingleEngle (default)* or *jaynothin's practical theme*, a design by Jay that darkens the panel behind each group of controls so the labels and knobs stand out more clearly against the photograph. The choice is remembered with each Rift in the patch.

**Bends.**
- *Reset all bends to stock Plateau*: the same as the STOCK button.
- *Randomize bends only (within safe limits)*: the same as the RANDOM button.
- *Invert locks*, *Reset locks (unlock all)*, *Randomize locks*: the same as the three LOCKS buttons.
- *Runaway guard*: on by default. See [Safeguards](#the-runaway-guard).

**Output.**
- *Output limiter*: on by default.
- *Limiter ceiling*: 5 V, 8 V or 10 V. 8 V by default.

**Patches from older versions.** Rift was once a plugin of its own. If a patch made with that separate plugin shows Rift as missing, *Fix a patch made with the separate Rift or Fractolian plugins…* writes a corrected copy beside the original. *Make a copy for the separate plugins* does the reverse.

**Plateau options.** These are Plateau's own:
- *Pre-delay CV sensitivity*: normal or half.
- *Input sensitivity*: 0 dB or −18 dB.
- *Output saturation*: a soft clipper on the output, off by default. With the limiter on, it is seldom needed; with the limiter off, it is the gentler alternative to the hard ±10 V clamp.

Rack's own **Randomize** command (Ctrl+R) randomizes every control on the module, the Plateau controls included. To randomize only the bends, use the RANDOM button or the menu item above.

---

## 12. Expeditions: Some Things to Try

A survey is not complete without some suggested routes. Each of these starts from a lush stock setting (DECAY and SIZE well up, a little modulation) and a sound with clear attacks.

**The shrinking cathedral.** Set SLEW to about one second. Patch a very slow LFO, a minute or so per cycle, to GLOBAL's CV jack, with the attenuverter about a third of the way up. The whole space breathes in and out, its pitch sagging and rising with it like a vast instrument being slowly retuned.

**A different room every bar.** Patch a clock, one pulse per bar, into the RANDOM trigger jack. Set SLEW to 200 to 400 ms and AMOUNT to about 40 %, so that each new world stays within sight of Plateau. Every bar, the reverb glides somewhere new.

**The singing tank.** Turn LOOP to about 1.03 and DECAY fairly high, and send in a single short sound. The tank will take it and grow it into a sustained, slowly evolving tone that settles against the soft rail. Shorten L DL1 and R DL1 to tune it higher; turn TWIST to make it spin. Press CLEAR to silence it.

**The metal box.** Turn GLOBAL down to around ×¼ and DIFFUSION down a little. The reverb becomes a small, bright, ringing enclosure: excellent on percussion. Try TK G2 below zero for a hollow, tin-can colour.

**Bending on impact.** Set AMOUNT to zero, build a strange setting on the bends, and patch an envelope follower (or an envelope triggered with your notes) into AMOUNT's CV. Quiet passages are pure Plateau; loud ones open the rift.

**The slow spin.** Set TWIST to about 20°, and leave everything else at stock. The tail drifts between the speakers as it fades. Modulate TWIST slowly for a reverb that wanders.

**Return to base.** Whatever you have built, a trigger to the STOCK jack at the end of a phrase brings the reverb home over the SLEW time. Combined with the RANDOM trigger on another clock, this makes a sequencer for spaces: out to somewhere strange, back to Plateau, out again.

**Moving the pickups.** Leave the tank alone and bend only the seven TAP knobs, by different amounts. The reverb is the same plate; you are simply listening to it from new places. Small moves give subtle changes of colour; large ones break the single space into several.

---

## 13. On Thrift

It may come as a surprise that, at its stock settings, Rift uses *less* processing time than Plateau. In tests on the development machine, a stock Rift took about 71 nanoseconds per sample against Plateau's 120. The reason is housekeeping: Rift recalculates its internal values only when something actually changes, where Plateau recalculates some of them on every sample.

Moving bends cost more. With every one of the thirty-three bends under constant CV modulation at once, Rift's cost rose to around 400 nanoseconds per sample, still a small fraction of a modern processor's capacity. Each Rift uses about 8 MB of memory at 48 kHz, nearly all of it the delay lines' generous safety margins.

If CPU is a concern:

1. **Modulate only the bends you need.** A bend that is still costs almost nothing; one under continuous CV costs a little more.
2. **Let the slew settle.** While any bend is gliding, Rift does more work. Once everything has arrived, it returns to its thrifty state.
3. **Remember that the guard and the limiter are cheap.** There is no saving to be had by switching them off.

---

## 14. When Things Seem Wrong

**I hear no reverb.** Check that WET is up and DRY is where you want it, that the input is patched to IN L, and that HOLD is not latched on (its yellow latch button and white button both dark). If the reverb sounds frozen or does not respond, try CLEAR.

**There are two Rifts in the module browser, and one lacks the trigger jacks.** An old copy of the separate Rift plugin is still installed. Quit Rack, open your Rack user folder (**Help > Open user folder**), go into the plugins folder, and delete the old `Rift` folder (and any `Fractolian` or `JingleEngleFractal` folder), leaving `JingleEngle` in place. Then fix any old patches from the right-click menu.

**A knob clicks when I turn it.** Raise SLEW. Delay lengths and tap positions click if they jump; 30 to 100 ms of slew removes the click entirely.

**The tail grows instead of fading.** Either LOOP is above 1, in which case this is what LOOP is for, or a combination of bends has made the loop gather energy, in which case the runaway guard should be pulling it down (watch the red GUARD lamp). If the guard is switched off in the menu, switch it on.

**The output seems quieter than it should be, and the yellow lamp is lit.** The limiter is working. Something is ringing loudly; turn down WET or the bends responsible, or raise the limiter ceiling in the menu.

**The reverb sounds metallic or pitched.** Some bends do exactly that: short tank lengths, low GLOBAL, TUNED mode, little modulation. Turn up DEPTH or EXCUR to break up the ringing, or lengthen the tank.

**I want Plateau back exactly.** Press STOCK, or set AMOUNT to 0 %. With every bend at stock, the difference from Plateau is more than 125 dB below the signal: a millionth of its level, far below anything that could be heard.

---

## 15. A Short Reference Card

**Plateau section**

| Control | Range | Starts at | Notes |
|---|---|---|---|
| PRE-DLY | 0 to 500 ms | 0 | CV sensitivity in the menu |
| DRY | 0 to 100 % | 100 % | |
| WET | 0 to 100 % | 50 % | |
| IN LO CUT / IN HI CUT | | Wide open | Filter the sound entering the reverb |
| SIZE | 0 to 100 % | 50 % | In TUNED mode, a pitch across five octaves |
| DIFFUSION | 0 to 100 % | 100 % | Density of the tank's smearing (scales TK G1 and TK G2) |
| DECAY | | About 50 % | Length of the tail |
| VERB LO CUT / VERB HI CUT | | Wide open | Filter inside the loop, every lap |
| SPEED / SHAPE / DEPTH | | Slowest / centre / a touch | The four tank LFOs |
| HOLD | button + gate + latch | off | Freezes the tail; yellow latch makes it toggle |
| CLEAR | button + trigger | | Fades out, empties the tank, fades back in |
| TUNED | on / off | off | Turns the reverb into a resonator |
| DIFF | on / off | on | Input diffusers in or out |
| Attenuverters | −100 % to +100 % | 0 | At full, 10 V sweeps the whole knob |

**Bends, in rank order**

| # | Knob | What it is | Stock | Range |
|---|---|---|---|---|
| 1 | GLOBAL | Global time: scales every length together | ×1 (29,761 Hz) | ×⅛ to ×1.41 |
| 2 | LOOP | Loop gain; above 1 self-oscillates | 1.0 | 0.5 to 1.08 |
| 3 | L DL1 | Tank left delay 1 | 4,453 smp | ×1/16 to ×4 |
| 4 | R DL1 | Tank right delay 1 | 4,217 smp | ×1/16 to ×4 |
| 5 | TK G2 | Tank allpass 2 coefficient | +0.7 | −0.99 to +0.9 |
| 6 | R AP2 | Tank right allpass 2 length | 2,656 smp | ×1/16 to ×4 |
| 7 | L DL2 | Tank left delay 2 | 3,720 smp | ×1/16 to ×4 |
| 8 | R DL2 | Tank right delay 2 | 3,163 smp | ×1/16 to ×4 |
| 9 | TWIST | Rotation of the loop's crossing | 0° | −180° to +180° |
| 10 | L AP2 | Tank left allpass 2 length | 1,800 smp | ×1/16 to ×4 |
| 11 | R AP1 | Tank right allpass 1 length | 908 smp | ×1/16 to ×4 |
| 12 | L AP1 | Tank left allpass 1 length | 672 smp | ×1/16 to ×4 |
| 13 | TK G1 | Tank allpass 1 coefficient | −0.7 | −0.99 to +0.99 |
| 14 | IN G2 | Input diffusion 2 coefficient | +0.625 | −0.99 to +0.99 |
| 15 | TAP2 | Output tap 2 | 2,974 smp | ×1/16 to ×4 |
| 16 | EXCUR | LFO excursion | ×1 | ×1/16 to ×2 |
| 17 | TAP3 | Output tap 3 | 1,913 smp | ×1/16 to ×4 |
| 18 | IN AP3 | Input diffuser 3 length | 379 smp | ×1/16 to ×8 |
| 19 | TAP5 | Output tap 5 | 1,990 smp | ×1/16 to ×4 |
| 20 | LFO3 | LFO 3 rate | ×1 | ×1/16 to ×64 |
| 21 | TAP6 | Output tap 6 | 187 smp | ×1/16 to ×4 |
| 22 | LFO1 | LFO 1 rate | ×1 | ×1/16 to ×64 |
| 23 | TAP1 | Output tap 1 | 266 smp | ×1/16 to ×4 |
| 24 | LFO4 | LFO 4 rate | ×1 | ×1/16 to ×1.41 |
| 25 | TAP4 | Output tap 4 | 1,996 smp | ×1/16 to ×4 |
| 26 | LFO2 | LFO 2 rate | ×1 | ×1/16 to ×1.41 |
| 27 | IN AP4 | Input diffuser 4 length | 277 smp | ×1/16 to ×8 |
| 28 | TAP7 | Output tap 7 | 1,066 smp | ×1/16 to ×4 |
| 29 | DC CUT | Output DC blocker | 20 Hz | 1 to 1,024 Hz |
| 30 | IN G1 | Input diffusion 1 coefficient | +0.75 | −0.99 to +0.99 |
| 31 | IN AP1 | Input diffuser 1 length | 141 smp | ×1/16 to ×8 |
| 32 | SPLIT | Where in the loop the decay is applied | 1 | 0 to 2 |
| 33 | IN AP2 | Input diffuser 2 length | 107 smp | ×1/16 to ×8 |

Lengths are in samples at Dattorro's reference rate of 29,761 Hz. Every bend has an attenuverter and CV input: at full, ±10 V sweeps its whole range.

**Bend utilities and lamps**

| Control | Range | Starts at | Notes |
|---|---|---|---|
| AMOUNT | 0 to 100 % | 100 % | Fades all bends between stock and set; CV adds 0 to 10 V |
| STOCK (red) | button + trigger | | All bends back to stock |
| RANDOM (blue) | button + trigger | | All bends to random safe values |
| SLEW | 1 ms to 2 s | 50 ms | Glide time for all bends; has CV and attenuverter |
| Lock (red, upper right of each bend) | on / off | off | Locked knobs are skipped by RANDOM and Ctrl+R; saved with the patch |
| LOCKS: INVERT / RESET / RANDOM | buttons + triggers | | Flip every lock / unlock all / lock a random half |
| GUARD lamp (red, by SLEW) | | | Runaway guard is holding the loop down |
| LIMIT lamp (yellow, by OUT) | | | Output limiter is reducing the level |

**Right-click menu:** Reset all bends · Randomize bends only · Invert locks · Reset locks · Randomize locks · Runaway guard (**on**) · Output limiter (**on**) · Limiter ceiling (5 / **8** / 10 V) · Patches from older versions · Pre-delay CV sensitivity · Input sensitivity · Output saturation (**off**). Defaults in bold.

For the engineering detail behind all of this (the test methods, the measured impact of every bend, and the precise list of Plateau behaviours Rift reproduces), see the [technical notes](notes.md) and the [test report](testing.md).

---

## Epilogue

Dattorro's numbers were never sacred. They were the result of patient experiment by a skilled engineer looking for a reverb that sounded natural, and they succeeded so well that, for a quarter of a century, hardly anyone has thought to change them. But "natural" is only one of the places a reverberator can take you, and it is not necessarily the most interesting.

The steel plate in its frame could only ever sound like a steel plate. The arithmetic that replaced it has no such obligation. Turn GLOBAL down and it becomes a bell. Turn LOOP up and it becomes a voice. Twist the loop and it becomes something that has, as far as anyone knows, no counterpart anywhere in the physical world: a space whose walls rotate.

The fences are up. The ground has been surveyed. What lies inside them is yours to discover. There is a great deal of it, and most of it, it is safe to say, nobody has heard before.

---

*Rift is a fork of Plateau from ValleyRackFree by Dale Johnson / Valley Audio Soft, after Jon Dattorro's "Effect Design, Part 1: Reverberator and Other Filters" (J. Audio Eng. Soc., 1997). Licensed under GPL-3.0-or-later.*
