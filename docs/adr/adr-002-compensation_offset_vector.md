# ADR №002 Compensating Offset Vector {#adr_002}

## Status

Accepted

## Context

When _zoom_ or _rotate_ transformations are applied offset vector doesn't change and world "slides" from under the camera.<br>
This happens because transformations are applied about the center of the world.

How can transformations be applied relative to the point on the screen?

## Decision

Change offset vector according to the transformations to be applied.

### How it works

Solve the system for `Off_x/y_new`.

```
S_x = s * (W_x * cos(α) - W_y * sin(α)) - Off_x
S_y = s * (W_x * sin(α) + W_y * cos(α)) - Off_y
S_x = s * △s * (W_x * cos(α + △α) - W_y * sin(α + △α)) - Off_x_new
S_y = s * △s * (W_x * sin(α + △α) + W_y * cos(α + △α)) - Off_y_new
```

Or using vector operations.
```
S = zoom(rotate(W)) - Off
```

## Consequences

- _Center_ matrix cannot be placed after _zoom_ and _rotate_ matrices.
- The specified point stays anchored relative to camera.

## Rejected

Do it via @ref geng::camera::screen_to_world().
Because every time a transformation is applied the compensation function would have to access the `entt::registry`.

Code only for zoom:
```
const auto& mouse = doc.reg().ctx().get<geng::Mouse>();
const auto mtx = geng::camera::get_transform_matrix(doc);
const auto p1 = geng::camera::screen_to_world(mtx, mouse.pos);


auto& camera = doc.reg().ctx().get<geng::Camera>();

camera.scale *= scale_delta;


const auto mtx2 = geng::camera::get_transform_matrix(doc);
const auto p2 = geng::camera::screen_to_world(mtx2, mouse.pos);

camera.x_offset += (p1.x - p2.x) * camera.scale;
camera.y_offset += (p1.y - p2.y) * camera.scale;
```
