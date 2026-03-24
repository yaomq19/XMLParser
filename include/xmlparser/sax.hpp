#pragma once

#include <cstddef>
#include <cstdint>
#include <expected>
#include <span>
#include <string_view>

namespace xmlparser {

/// Name/value views refer to the buffer passed to `parse_sax`; copy if you need to keep them.
struct SaxAttribute {
  std::string_view name;
  std::string_view value;
};

class SaxHandler {
 public:
  virtual ~SaxHandler() = default;

  virtual void on_start_element(std::string_view local_name,
                                std::span<const SaxAttribute> attributes) {}

  virtual void on_end_element(std::string_view local_name) {}

  /// Character data (byte slice); no entity expansion; `&` in text is a parse error.
  virtual void on_text(std::string_view text) {}
};

enum class ParseErrorCode : std::uint8_t {
  UnexpectedEndOfInput,
  ExpectedLessThan,
  InvalidName,
  ExpectedEquals,
  ExpectedQuote,
  UnterminatedAttributeValue,
  ExpectedTagClose,
  MismatchedEndTag,
  AmpersandInText,
  UnsupportedConstruct,
  TrailingContent,
};

struct ParseError {
  ParseErrorCode code{ParseErrorCode::UnexpectedEndOfInput};
  /// Byte offset into the input where the error was detected.
  std::size_t offset{0};
};

/// Minimal subset: ASCII names, quoted attrs, nesting, text (no `&` entities);
/// no comments, CDATA, PI, DOCTYPE, or full namespace rules.
[[nodiscard]] std::expected<void, ParseError> parse_sax(std::string_view input,
                                                        SaxHandler& handler);

}  // namespace xmlparser
