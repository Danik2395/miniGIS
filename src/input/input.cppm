/*!
    @brief
    The main interface for frontend to send data into the engine.

    Engine is DPI aware, thus all coordinates and sizes in engine are in DIPs.<br>
    Frontend must convert pixels in DIPs before passing any screen referencing data.
 */
export module gengine.input;
export import :hid;
export import :screenmovement;
