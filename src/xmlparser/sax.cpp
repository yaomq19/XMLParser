#include <xmlparser/sax.hpp>

#include <vector>

namespace xmlparser {
namespace {

[[nodiscard]] constexpr bool is_name_start(char c) noexcept {
  return (c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z') || c == '_';
}

[[nodiscard]] constexpr bool is_name_char(char c) noexcept {
  return is_name_start(c) || (c >= '0' && c <= '9') || c == '-' || c == '.' || c == ':';
}

struct Parser {
  std::string_view s;
  std::size_t i{0};
  SaxHandler& handler;

  [[nodiscard]] ParseError err(ParseErrorCode code) const noexcept {
    return ParseError{.code = code, .offset = i};
  }

  void skip_ws() noexcept {
    while (i < s.size() && (s[i] == ' ' || s[i] == '\t' || s[i] == '\r' || s[i] == '\n')) {
      ++i;
    }
  }

  [[nodiscard]] std::expected<void, ParseError> expect_char(char c,
                                                           ParseErrorCode wrong_code) noexcept {
    if (i >= s.size()) {
      return std::unexpected(err(ParseErrorCode::UnexpectedEndOfInput));
    }
    if (static_cast<char>(s[i]) != c) {
      return std::unexpected(err(wrong_code));
    }
    ++i;
    return {};
  }

  [[nodiscard]] std::expected<std::string_view, ParseError> parse_name() noexcept {
    if (i >= s.size() || !is_name_start(static_cast<char>(s[i]))) {
      return std::unexpected(err(ParseErrorCode::InvalidName));
    }
    const std::size_t start = i;
    ++i;
    while (i < s.size() && is_name_char(static_cast<char>(s[i]))) {
      ++i;
    }
    return s.substr(start, i - start);
  }

  [[nodiscard]] std::expected<std::vector<SaxAttribute>, ParseError> parse_attributes() noexcept {
    std::vector<SaxAttribute> out;
    while (true) {
      skip_ws();
      if (i >= s.size()) {
        return std::unexpected(err(ParseErrorCode::UnexpectedEndOfInput));
      }
      if (s[i] == '/' || s[i] == '>') {
        break;
      }
      const auto name_res = parse_name();
      if (!name_res) {
        return std::unexpected(name_res.error());
      }
      skip_ws();
      if (auto e = expect_char('=', ParseErrorCode::ExpectedEquals); !e) {
        return std::unexpected(e.error());
      }
      skip_ws();
      if (i >= s.size()) {
        return std::unexpected(err(ParseErrorCode::ExpectedQuote));
      }
      const char quote = static_cast<char>(s[i]);
      if (quote != '"' && quote != '\'') {
        return std::unexpected(err(ParseErrorCode::ExpectedQuote));
      }
      ++i;
      const std::size_t val_start = i;
      while (i < s.size() && static_cast<char>(s[i]) != quote) {
        ++i;
      }
      if (i >= s.size()) {
        return std::unexpected(err(ParseErrorCode::UnterminatedAttributeValue));
      }
      const std::string_view value = s.substr(val_start, i - val_start);
      ++i;
      out.push_back(SaxAttribute{.name = *name_res, .value = value});
    }
    return out;
  }

  [[nodiscard]] std::expected<void, ParseError> parse_element_after_lt() noexcept {
    const auto name_res = parse_name();
    if (!name_res) {
      return std::unexpected(name_res.error());
    }
    const std::string_view name = *name_res;

    auto attrs_res = parse_attributes();
    if (!attrs_res) {
      return std::unexpected(attrs_res.error());
    }
    std::vector<SaxAttribute> attrs = std::move(*attrs_res);

    skip_ws();
    if (i >= s.size()) {
      return std::unexpected(err(ParseErrorCode::UnexpectedEndOfInput));
    }
    if (s[i] == '/') {
      ++i;
      if (auto e = expect_char('>', ParseErrorCode::ExpectedTagClose); !e) {
        return e;
      }
      handler.on_start_element(name, std::span<const SaxAttribute>(attrs.data(), attrs.size()));
      return {};
    }
    if (auto e = expect_char('>', ParseErrorCode::ExpectedTagClose); !e) {
      return e;
    }

    handler.on_start_element(name, std::span<const SaxAttribute>(attrs.data(), attrs.size()));

    auto content_res = parse_content(name);
    if (!content_res) {
      return content_res;
    }

    handler.on_end_element(name);
    return {};
  }

  [[nodiscard]] std::expected<void, ParseError> parse_content(std::string_view end_name) noexcept {
    while (true) {
      if (i >= s.size()) {
        return std::unexpected(err(ParseErrorCode::UnexpectedEndOfInput));
      }
      if (s[i] == '<') {
        if (i + 1 < s.size() && s[i + 1] == '/') {
          i += 2;
          const auto close_res = parse_name();
          if (!close_res) {
            return std::unexpected(close_res.error());
          }
          skip_ws();
          if (auto e = expect_char('>', ParseErrorCode::ExpectedTagClose); !e) {
            return e;
          }
          if (*close_res != end_name) {
            return std::unexpected(err(ParseErrorCode::MismatchedEndTag));
          }
          return {};
        }
        if (i + 1 < s.size() && (s[i + 1] == '!' || s[i + 1] == '?')) {
          return std::unexpected(err(ParseErrorCode::UnsupportedConstruct));
        }
        ++i;
        auto el = parse_element_after_lt();
        if (!el) {
          return el;
        }
        continue;
      }

      const std::size_t text_start = i;
      while (i < s.size() && s[i] != '<') {
        if (s[i] == '&') {
          return std::unexpected(err(ParseErrorCode::AmpersandInText));
        }
        ++i;
      }
      if (i > text_start) {
        handler.on_text(s.substr(text_start, i - text_start));
      }
    }
  }
};

}  // namespace

std::expected<void, ParseError> parse_sax(std::string_view input, SaxHandler& handler) {
  Parser p{.s = input, .i = 0, .handler = handler};
  p.skip_ws();
  if (p.i >= p.s.size()) {
    return std::unexpected(ParseError{.code = ParseErrorCode::UnexpectedEndOfInput, .offset = 0});
  }
  if (p.s[p.i] != '<') {
    return std::unexpected(ParseError{.code = ParseErrorCode::ExpectedLessThan, .offset = p.i});
  }
  ++p.i;
  auto doc = p.parse_element_after_lt();
  if (!doc) {
    return doc;
  }
  p.skip_ws();
  if (p.i != p.s.size()) {
    return std::unexpected(ParseError{.code = ParseErrorCode::TrailingContent, .offset = p.i});
  }
  return {};
}

}  // namespace xmlparser
