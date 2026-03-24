# XMLParser

[中文](README.zh-CN.md) | English

A small, **standard-library-only** XML parsing experiment: **no third-party dependencies**, aimed at learning, embedded use, or small tools.

Current version: **0.1.0** (see `xmlparser::version_string()`).

## Features (current)

- **SAX-style callbacks**: `SaxHandler` — `on_start_element` / `on_end_element` / `on_text`
- **Parsed subset**: nested elements, quoted attributes, empty elements `<tag/>`, text nodes
- **Errors**: `std::expected<void, ParseError>` with error code and byte offset

**Not supported yet** (planned; see [`doc/PLAN.md`](doc/PLAN.md)): comments, CDATA, processing instructions, DOCTYPE, entities and character references, full namespace rules, etc.

## Requirements

- **CMake** ≥ 3.20
- A **C++23**-capable compiler (`std::expected`, `std::span`, etc.)

## Build

```bash
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build
```

Outputs:

- Static library: `xmlparser` (link name may vary by platform)
- Example binary: `xmlparser_example`

## Usage

1. Add this repo as a submodule, or copy/install `include/`, then **link** `xmlparser` and add `include/` to your target’s include path.
2. Subclass `xmlparser::SaxHandler`, implement the callbacks, and call `xmlparser::parse_sax(std::string_view, SaxHandler&)`.

The `string_view` values in callbacks **refer to the buffer passed into `parse_sax`**; copy them if you need to keep them longer.

See [`example/main.cpp`](example/main.cpp) for a fuller example.

## License

Released under the [MIT License](LICENSE).

## Documentation

- Goals and roadmap: [doc/PLAN.md](doc/PLAN.md)
