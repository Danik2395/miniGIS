# Coordinates Model {#coordinates_model}

## Types of models

Normalized coordinates - that is coordinates had been translated from _client_ oriented to _world_ oriented.

### client

Classic desctop coordinates from upper left corner.<br>

### world

Cartesian coordinates system projected on plain.<br>
All of operations with coordinates in the engine are in projected values. All the math is planar.<br>
All geometries are stored in this system.

### screen

Normalized coordinates that are translated to the bottom left corner of the screen.<br>
It is need to visually correct representation of world coordinates on display.

## Anchoring point

![Coordinates systems before and after transformations](coordinates_diagram.svg)

When zoom or rotate transformations are applied _offset_ vector doesn't change and world "slides" from under the camera.<br>
For the point stays at the same place at the display _offset_ changes according to the transformations.

_Screen anchor_ is added to _offset_ and _world anchor_ as created.<br>
Deltas of transformations - that frontend had send - are applied to that vector, and _new world anchor_ is created.<br>
It's a vector where anchor point would appear after translating by @ref geng::camera::world_to_screen().

_Screen anchor_ is substracted from _new world anchor_ and _new offset_ is created.<br>
Then set this _new offset_ vector instead existing _offset_ to compensate transformations and keep requested point anchored.

## Models boundary

### client to screen

- @ref geng::input::update_mouse()

### screen to client

- @ref geng::looprunner::run_frame()
