# API {#api_guide}

## Short

The engine work cycle comes down to that steps:
- Load a valid file and register document with it in @ref geng::AppState.
- Pass all the user input and window changes to <b><a href="module__gengine_8input.html">gengine.input</a></b>.
- Request the frame via @ref geng::looprunner::run_frame().
- Render range of @ref geng::RenderUnit by the means of frontend.

## Detailed guideline

### 1 Initialization and document management

All [documents](@ref geng::Doc) are stored and orchestrated by @ref geng::AppState.<br>
Frontend is fully responsible for storing the list of opened documents [ids](@ref geng::IdDoc), <br>
their ordering (e.g. in tabs), choosing the active document.

#### 1.1 Loading the file

The Frontend gets a path to the valid <!-- ссылка на страничку про поддерживаемые форматы --> file and pass it into @ref geng::serial::reg_from_file().<br>
Function parses this file and returns `entt::registry` for it with context variables and all the geometries set.
<!-- здесь ещё про то, что оно будет throw, и как это обрабатывать -->

#### 1.2 Registration

To register new document pass gained `entt::registry` from the previous step into @ref geng::AppState::add_doc().<br>
Adding document does not set it as active automatically. @ref geng::IdDoc is returned and need to be preserved for accessing the document.

```C++
Frontend::open_file(const std::filesystem::path& path)
{
    auto new_file_reg = geng::serial::reg_from_file(path);
    const auto doc_id = app->add_doc(std::move(new_file_reg));
    Frontend::preserve_id(doc_id);
}
```

#### 1.3 Management

- @ref geng::AppState::set_current_doc()<br>
    Call it before @ref geng::AppState::get_current_doc(). Otherwise you are trying to access nonexistent document.
- @ref geng::AppState::remove_doc()<br>
    If removed document was set as current then @ref geng::docIdGuard is set.<br>
    Frontend must set current document itself.
- @ref geng::AppState::clear_all_doc()

### 2 Accessing document

To perform any operation on the document frontend need to request the required document.<br>
As the document not just a file it's a RAII-wrap that needed to be created locally in thread for the time of operation.
Frontend must not save document between frames.

Thus two ways of obtaining document:
- Single threaded approach<br>
    Most of the time current document is needed.<br>
    Use @ref geng::AppState::get_current_doc() for it.
- Multithreaded (general) approach<br>
    Use @ref geng::AppState::get_doc() to get arbitrary document<br>
    or to pass document to thread (to create it thread locally).

It works this way because precision cache held by the document.

@see @ref adr_001

### 3 Input handling

Engine doesn't depend on any GUI library.<br>
Frontend need to intercept events: keyboard and mouse clicks, window size changes...; and translate them into <b><a href="module__gengine_8input.html">gengine.input</a></b> module.

Some of supported events:
- @ref geng::input::update_viewport() - render area change
- @ref geng::input::update_mouse() - mouse_events (both clicks and movement)
- @ref geng::input::pan(), @ref geng::input::zoom_by(), @ref geng::input::rotate_by() - camera movement

### 4 Render

@ref geng::looprunner::run_frame() is the main interface to engine to perform any actions.<br>
Call it on every event or state change (as listed above).

Then render returned sequence of @ref geng::RenderUnit that contains [geometries](@ref geng::Geometry) with appropriate attributes (@ref geng::Style) also set in this structure.
All of the points in this geometries are in screen coordinates and need to be rendered as is.

@see @ref coordinates_model

```C++
    Frontend::update()
    {
        const auto doc = app->get_current_doc();
        const auto render_sequence = geng::looprunner::run_frame(doc);
        Frontend::render(render_sequence);
    }
```
