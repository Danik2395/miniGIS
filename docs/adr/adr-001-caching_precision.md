# ADR №001 Caching precision {#adr_001}

## Status

Accepted

## Context

File with WKT geometries passed to engine, only one geometry is modified.<br>
Diff of saved file must be only in that modified geometry.

## Decision

Precision comes from file.

geng::Point::operator<=> needed for rtree<br>
-> cannot make the precision as a parameter<br>
-> compare module.

Compare needs to know file precision and not depend on high level modules<br>
-> cache thread_local the variable and set it from above.

How to set variable?<br>
-> use RAII for variable (geng::compare::CacheQuantizePrecision)<br>
-> RAII for encapsulating caching (geng::Doc).

### How it works
Serialization system create registry for document,<br>
frontend init document with it in the `AppState`,<br>
when some function needs to be called `AppState::current_doc()` (or `AppState::get_doc(AppState::id_current_doc())` for threads) creates `Doc` that creates `CacheQuantizePrecision` with `Doc::reg().ctx().get<Precision>()`.
`CacheQuantizePrecision` sets internaly linked thread_local variable thas is used by functions in compare module.

Document then used to pass into function.

Cached precision will live till the task end and set back to default afterwards.

## Consequences

- Source of truth not held by compare module. It only compares with some precision
- Precision is available without heavy call to registry
- Thread that works with particular document will perform comparison with its precision and won't be infected by it

## Rejected

Parameter for math functions
- If there were only math predicates precision could be set as a parameter of math functions and forwarded to predicates

- Global access to registry because it invalidates multithreading and creates implicit dependencies
- Middleware dispatcher
- Cache system
