/*!
    @brief
    Defines data management classes.
 */
module;
#include <cassert>
#include <map>
#include <cstdint>
#include <utility>
#include <entt/entt.hpp>
export module gengine.doc;
import gengine.compare.doubles;
import gengine.types.precision;

export namespace geng
{
using IdDoc = uint32_t; ///< Unique monotonic identifier. Cannot be obtained from AppState; must be stored on the frontend side.

constexpr geng::IdDoc docIdGuard = 0; ///< Default value for document ids; also set on when current document is closed.

class [[nodiscard]] Doc;

class [[nodiscard]] AppState;
} // namespace geng



export namespace geng
{
/*!
    @brief
    Document is more than just a file.<br>
    Documents as aggregators; they have state, settings, registry.

    Document also is a RAII-wrapper that sets @ref geng::QuantizePrecision for its lifetime.<br>
    Create it only locally in thread - where operation is going to be performed - only for the time of operation.<br>
    Do not save document between frames because of caching precision. @see @ref adr_001

    @note
    Every time new document instance is created by @ref geng::AppState.

    Context variables:
    - geng::QuantizePrecision
    - geng::Camera
    - geng::Viewport
    - geng::Mouse
 */
class Doc
{
    friend class geng::AppState;

    entt::registry& registry;
    geng::compare::CacheQuantizePrecision cached_quantize_precision;

    Doc(entt::registry& reg) :
        registry(reg),
        cached_quantize_precision(reg.ctx().get<geng::QuantizePrecision>())
    {};

public:
    Doc(const Doc&) = delete;
    Doc(Doc&&)      = delete;

    Doc& operator=(const Doc&) = delete;
    Doc& operator=(Doc&&)      = delete;

    /*!
        @brief
        `this auto self` is not used because registry is a reference.<br>
        Only the data owned by the object could have const validator.
     */
    entt::registry& reg()
    {
        return const_cast<entt::registry&>(std::as_const(*this).reg());
    }

    const entt::registry& reg() const
    {
        return registry;
    }
};

/*!
    @brief
    Orchestrates documents. All document ids and their order must be stored in frontend.
 */
class AppState
{
    std::map<geng::IdDoc, entt::registry> documents_registers;

    geng::IdDoc current_doc_id  = docIdGuard; ///< Id of current doc. Or @ref docIdGuard @see AppState::remove_doc().
    geng::IdDoc last_add_doc_id = docIdGuard; ///< Monotonic counter of the next document id.

public:
    AppState() = default;

    AppState(const AppState&) = delete;
    AppState(AppState&&)      = delete;

    AppState& operator=(const AppState&) = delete;
    AppState& operator=(AppState&&)      = delete;

    /*!
        @brief
        Emplace documents to the document pool.<br>
        Does not set document as current.

        @param reg from @ref geng::serial::reg_from_file()
        @return Id of emplaced document.
     */
    [[nodiscard]]
    geng::IdDoc add_doc(entt::registry reg)
    {
        documents_registers.emplace(++last_add_doc_id, std::move(reg));
        return last_add_doc_id;
    }

    /*!
        @pre
        id must refer to existing document already added to the document pool.

        @note
        Invalidates document id.<br>
        If removed document was the current @ref docIdGuard is set.<br>
        New current document must be set by the frontend. Because engine does not know what document would be chosen next.
     */
    void remove_doc(geng::IdDoc id)
    {
        check_document_valid(id);

        documents_registers.erase(id);

        if (id == current_doc_id)
        {
            set_current_doc_docIdGuard();
        }
    }

    void clear_all_doc()
    {
        documents_registers.clear();

        set_current_doc_docIdGuard();
    }

    /*!
        @pre
        id must refer to existing document already added to the document pool.
     */
    void set_current_doc(geng::IdDoc id)
    {
        check_document_valid(id);

        current_doc_id = id;
    }

    [[nodiscard]]
    geng::IdDoc id_current_doc() const noexcept
    {
        return current_doc_id;
    }

    /*!
        @pre
        Current document must be set by the frontend (current_doc_id != docIdGuard).

        For one threaded usage.<br>
        For multithreading use @ref AppState::get_doc().

        Example:
        ```
        void Frontend::on_click(geng::Point p)
        {
            const auto doc = app.current_doc();
            geng::input_the_point(doc, p);
        }
        ```
     */
    geng::Doc get_current_doc()
    {
        return get_doc(current_doc_id);
    }

    /*!
        @brief
        Use to get arbitrary document.<br>
        Also used for passing document to thread.

        @pre
        id must refer to existing document already added to the document pool.

        Pass IdDoc to thread and call get_doc() to correctly initialize precision.

        Example:
        ```
        const geng::IdDoc id = doc.id_current_doc();

        pool.submit([id, this]) { // Abstract thread pool
            const auto doc = app.get_doc(id);
            geng::long_operation(doc);
        });
        ```
     */
    geng::Doc get_doc(geng::IdDoc id)
    {
        check_document_valid(id);

        auto& requested_doc_reg = documents_registers.at(id);
        return geng::Doc(requested_doc_reg);
    }

private:
    void check_document_valid(geng::IdDoc id) const
    {
        assert(!documents_registers.empty() && "AppState: No any document.");
        assert(documents_registers.find(id) != documents_registers.end() && "AppState: No such document.");
    }

    void set_current_doc_docIdGuard() noexcept
    {
        current_doc_id = docIdGuard;
    }
};
} // namespace geng
