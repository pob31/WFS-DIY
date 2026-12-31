# Gradient Maps

Gradient maps allow parameters to be modulated automatically based on a source's position on stage. WFS-DIY supports three maps per input: **level** (audio attenuation), **height** (vertical position modulation), and **HF damping**. This document covers what they do and how to use them.

## The concept

A gradient map is an image or gradient painted in a 2D coordinate frame matching the stage. As a source moves through the stage, its x and y coordinates are used to look up a value in the map, and that value is combined with the source's other parameters.

The shapes are drawn directly in the app for ease of use. The user can make rectangles, ellipses and polygons, fill them with a grey level or a greyscale gradient (linear or radial). The shapes can be dragged, scaled and rotated. Their points can be edited individually. A point can be deleted by double clicking on it. New point can be added to existing segments by double clicking on the segment. Gradients can be stretched or contracted and their orientation can be adjusted.

Each input has its own set of maps; they are per-source, not global.

## The three maps or layers

### Level layer

Modulates **audio level** based on position.

White and Black attenuation can be adjusted for the input's layer, from -92 dB (effectively muted) to 0 dB. **Both are 0 dB until somebody sets them: a new layer does nothing.** The usual choice is white = full attenuation and black = none. Greys between the two give the attenuation between the two.

Applied as an additional attenuation on top of the normal distance-based level calculation.

### Height layer

Modulates **effective height** based on position.

White and black can each be set to their respective heights, from -50 to 50 m.

The height value is combined with the source's manual height setting.

### HF damping layer

Modulates **high-frequency attenuation** based on position.

White and black can each be set to their respective HF attenuations, from -24 to 0 dB.

Combined with the source's inherent HF shelf and the output-level HF damping calculation.

## Application examples

### Muting off-stage

An actor on a wireless mic walks off stage into the wings. Rather than a technician having to mute the channel at the right moment, a level map with the stage area black and the wings white handles the transition automatically. Set the layer's white value first (for example -92 dB): a layer nobody has edited has 0 dB for both, and does nothing. A soft gradient at the boundary creates a smooth fade.

### Room-based processing

A theatrical set with multiple rooms (parlor stage-right, kitchen stage-left, hallway upstage) can be modeled by routing the same actor input to several parallel channels, each with different reverb and EQ insert, and using complementary level maps: the parlor channel is black in the parlor area, white elsewhere; the kitchen channel is black in the kitchen area, white elsewhere. The actor's voice automatically switches processing as they move between rooms.

### Matching set height automatically

A musical with a staircase as a set piece: put a black-to-white gradient on the height map along the staircase axis. As the performer moves up the stairs, the source's rendered height matches, without anyone tracking elevation manually.

### Distance illusion

A grayscale gradient from black (downstage) to white (upstage) on the HF damping map exaggerates the perception of distance as a source moves upstage. Sources farther back sound duller, as if the air or walls were attenuating high frequencies. Useful for dramatic "walking into the distance" effects.

### Creative and non-realistic uses

Nothing requires the map to be realistic. A map with sharp bands can cause sources to pulse as they move through; a map with bright spots can create "hot zones" where sources become louder or clearer; complex patterns can produce unpredictable position-dependent effects for sound design.

## Gradient map editor

Maps are drawn in the app, on the Gradient Maps sub-tab of the Inputs tab; image files are not loaded. A shape is a rectangle, an ellipse or a polygon. Each shape has:

* Position (x, y in metres from the stage origin, +y upstage).
* Rotation in degrees, and size in metres (half-width and half-depth).
* Fill value (0 = black, 1 = white).
* Fill type (solid, linear gradient, radial gradient).
* Blur (edge softness, in metres).
* Ordering within a layer.

Multiple shapes on a layer combine; multiple layers can be enabled or disabled independently. This lets you build complex maps from simple pieces without leaving the application.

## Controls

Each layer has:

* **An enable toggle.** A layer that is off, or has no shape in it, changes nothing.
* **White and black** — what the two ends of the grey scale mean, in the layer's own unit.
* **Curve** — where the middle grey falls between them (0 = halfway).

The shapes have buttons for their kind, fill, order (to back, to front) and lock, and the source's own position is shown on the map. Editing a shape can be undone.

## Performance notes

Level maps are inexpensive — they add a small lookup per audio block per input. Enabling maps on all 64 inputs has negligible CPU cost. No reason to be conservative here.

## Combining with other movement features

Maps are evaluated in addition to all other position-affecting features:

* **Tracking** sets the source's position from external data; maps apply based on the tracked position.
* **LFO and Jitter** add periodic or random movement; maps apply based on the instantaneous position including those modulations.
* **Move commands** (one-shot trajectories) also update the position in real time; maps follow.

This means gradient maps can be used alongside tracking: e.g., actor is tracked, level map mutes the mic when they step off-stage.

