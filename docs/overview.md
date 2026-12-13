# Overview {#mainpage}

## Build

Building is highly dependent on the <a href="https://just.systems/" target="_blank" rel="noopener noreferrer">just</a>.

All test and coverage commands automatically build the `debug` preset first.

| Command                  | Description                                                                            |
|--------------------------|----------------------------------------------------------------------------------------|
| `just debug`             | Build all targets with `debug` preset. Coverage enabled                                |
| `just debug-san`         | Build with `debug-san` preset. ASan + UBSan enabled, coverage disabled                 |
| `just gui`               | Build only the `miniGIS` Qt6 frontend executable. Skips tests for fast iteration       |
| `just test-all`          | Run the entire GoogleTest suites                                                       |
| `just test-list`         | List all registered test cases                                                         |
| `just test <suite>`      | Run tests matching suite name `^.*_<suite>\.`                                          |
| `just testm <module>`    | Run all tests for a specific module `^<module>_`                                       |
| `just testf <full_name>` | Run a single test by its exact `^module_Suite.Case$` name                              |
| `just cov <module>`      | Generate HTML coverage report for `src/<module>/`. Lies in `build/coverage/index.html` |
| `just cov-all`           | Generate HTML coverage report for the entire core                                      |
| `just docs`              | Build Doxygen HTML documentation localy. Lies in `docs/doxygen_out/html/index.html`    |
| `just clean`             | Remove `build/`, `.cache/`                                                             |

### Coverage

It cannot be 100% because of:
- Asserts in the code
- POD type constructors
- Trivial forwarding methods over RAII storage (e.g. `size()`)

Coverage is a helper tool with expected baseline around 90% for the code coverage, less for branches.

---

## Modules

**Submodules (`gengine.module.submodule`):**<br>
Use when submodules can be imported independently.<br>
If all submodules could be imported at the same time, re-export all submodules in the umbrella module - `gengine.module`.

**Partitions (`gengine.module:partition`):**<br>
Use for internal logical splitting when parts are not meant to be imported separately.<br>
Umbrella module then is the only one interface and must re-export all partitions.

@note
Avoid C++ keywords in module names (e.g. use `doubles` instead of `double`, `throwing` instead of `throw`).

### Files

Files are named by the module and submodule/partition they represent: `module-submodule.cppm`.<br>
Every new file must be added to `cmake/core.cmake`.

### Namespaces & Types

**Data types:**<br>
Live directly in `geng` (`geng::Point`, `geng::Doc`).

**Functional modules:**<br>
Named in lowercase without underscores.<br>
Live in a second-level namespace matching the module name: `geng::camera`, `geng::math`.<br>
Abbreviations are allowed if the module name is long (`geng::serialization` -> `geng::serial`).

**Classes & Structs:**<br>
PascalCase: `WKBReader`, `CacheQuantizePrecision`.<br>
Mark all the structs/classes with `[[nodiscard]]`.

### Functional Module

The module with mostly functions in it.<br>
If so types needed - as `std::variant`, `enum`... - then write them in the `export namespace`.

Wrap internal helper namespaces in `/// @cond` ... `/// @endcond` so implementation details do not pollute the generated docs.<br>
There could be more then one API and private namespace if needed.


```cpp
module;
// #include
export module gengine.example;
// import

export namespace geng::example
{
// Function APIs, exported types.
} // namespace geng::example



/// @cond
namespace geng::example
{
// Function implementations, private types.
} // namespace geng::example
/// @endcond
```

### Type Module

Define and document types directly inside a single `export namespace` block.<br>
Doxygen requires full definitions inside exported blocks to index struct/class members properly.

```cpp
module;
// #include
export module gengine.example;
// import

export namespace geng
{
struct [[nodiscard]] Type
{
};
} // namespace geng
```

### Documentation

Exported declarations must be documented as needed.

Prefer expressive function/variable names over inline comments inside private blocks.

**Doxygen issue #11322 workaround:**<br>
`@ref` does not resolve dotted C++20 module names; link to them via HTML anchor until fixed upstream.

```
<b><a href="module__gengine_8example.html">gengine.example</a></b>
```

---

## Testing

**Test naming:**<br>
Strictly `module_Suite.Case`.<br>
This is required for regex filtering in `just testm`/`just test`.<br>
`module` must match the tested module name: `camera`, `math`, `doc`, `converter`...<br>

Death/exception tests must end with `Assert` and `Exception`: `module_Suite.CaseAssert`, `module_Suite.CaseException`.

**Table tests:**<br>
Arrange structs must be named `*Arrange` with a `name` field type of `const char*` or `std::string`.<br>
Test vectors must end with `_table`.

**Fixtures:**<br>
Use `test::base::GeoTestBase` only when `geng::AppState` / `geng::Doc` registry context is required.

**Helpers:**<br>
All suite related helpers, structs etc. must be written in the `test::namespace`.<br>
Only googletest macros are in global.

### Files

Files are named by the testing module and submodule/partition they represent: `test-module_submodule.cppm`.<br>
Every new file must be added to `cmake/tests.cmake`.

### Table-Driven Test

```cpp
module;
#include <vector>
#include <gtest/gtest.h>
export module geotest:example;
import :table;

namespace test::Example
{
struct ExampleArrange
{
    const char* name;
};
} // namespace test::example

TEST(example_Suite, Case)
{
    using test::example::ExampleArrange;

    const auto example_table = std::vector<ExampleArrange>{
        {
            .name = "",
        },
    };

    test::table::run_test_table(example_table, [](const auto& c){
            });
}
```

---

## Git Commits

Follow <a href="https://conventionalcommits.org" target="_blank" rel="noopener noreferrer">Conventional Commits</a>: `type(scope): description`.

`scope` should match the module name: `feat(converter): ...`, `fix(camera): ...`, `test(math): ...`.<br>
Omit scope for project-wide changes.
