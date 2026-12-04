# ADR №003 Input module as interface for frontend {#adr_003}

## Status

Accepted

## Context

How the frontend would have to send data to the engine and then receive frame to render?

## Decision

Make <b><a href="module__gengine_8input.html">gengine.input</a></b> the only one module the frontend sends data to.<br>
Everything else is calculated when @ref geng::looprunner::run_frame is called.

### How it works

Frontend doesn't know whether something was under the cursor or not, or whether a tool was toggled.<br>
It just sends data and receives render a sequence.

```
void Frontend::window_changed_state(WindowState window_state)
{
    geng::input::update_viewport(window_state.height, window_state.width);
    Frontend::update();
}

void Frontend::on_click(MouseEvent mouse_event)
{
    const auto doc = app.get_current_doc();
    geng::input::update_mouse(doc, mouse_event.pos, mouse_event.buttons);
    Frontend::update();
}

void Frontend::update()
{
    const auto sequence = geng::looprunner::run_frame();
    Frontend::render(sequence);
}
```

## Consequences

- Clean [API](@ref api_guide) for frontend.
- Single module knows and does too much - solved with partitions.

## Rejected

The idea was to give the frontend access to all of gengine modules as is.<br>
And the modules would have their own "only for frontend" functions.

- No sharp API boundary.
- Cannot specify wich function is API and what isn't without lookup.
