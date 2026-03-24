#include <cstdio>
#include <string_view>

#include <xmlparser/sax.hpp>
#include <xmlparser/xmlparser.hpp>

namespace {

class PrintSaxHandler final : public xmlparser::SaxHandler {
 public:
  void on_start_element(std::string_view local_name,
                        std::span<const xmlparser::SaxAttribute> attributes) override {
    std::printf("start <%.*s", static_cast<int>(local_name.size()), local_name.data());
    for (const xmlparser::SaxAttribute& a : attributes) {
      std::printf(" %.*s=\"%.*s\"", static_cast<int>(a.name.size()), a.name.data(),
                  static_cast<int>(a.value.size()), a.value.data());
    }
    std::printf(">\n");
  }

  void on_end_element(std::string_view local_name) override {
    std::printf("end </%.*s>\n", static_cast<int>(local_name.size()), local_name.data());
  }

  void on_text(std::string_view text) override {
    std::printf("text \"%.*s\"\n", static_cast<int>(text.size()), text.data());
  }
};

}  // namespace

int main() {
  std::printf("xmlparser %s\n", xmlparser::version_string());

  static constexpr std::string_view kXml =
      R"(<root x="1" y='2'><child/>hello <nested><inner/></nested></root>)";

  PrintSaxHandler handler;
  const auto result = xmlparser::parse_sax(kXml, handler);
  if (!result) {
    const xmlparser::ParseError& e = result.error();
    std::printf("parse_sax failed: code=%u offset=%zu\n",
                static_cast<unsigned>(e.code), e.offset);
    return 1;
  }

  return 0;
}
