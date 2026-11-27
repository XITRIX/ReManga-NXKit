#pragma once
#include "model/Models.hpp"
#include <NSAttributedString.h>
#include <cctype>
#include <modules/skunicode/include/SkUnicode.h>
namespace ReManga {
// Source formatter scenario: backend tag names use Latin/Cyrillic case.
// General locale-sensitive Unicode casing remains a dependency gap.
inline std::string capitalizedSentence(const std::string &value) {
  auto text = SkUnicode::convertUtf8ToUtf16(value.data(), int(value.size()));
  for (size_t i = 0; i < text.size(); ++i) {
    auto &c = text[i];
    if (c >= u'A' && c <= u'Z')
      c += u'a' - u'A';
    else if (c >= u'А' && c <= u'Я')
      c += u'а' - u'А';
    else if (c == u'Ё')
      c = u'ё';
    if (i == 0) {
      if (c >= u'a' && c <= u'z')
        c -= u'a' - u'A';
      else if (c >= u'а' && c <= u'я')
        c -= u'а' - u'А';
      else if (c == u'ё')
        c = u'Ё';
    }
  }
  const auto result = SkUnicode::convertUtf16ToUtf8(text);
  return std::string(result.c_str(), result.size());
}
// Minimum portable translation of the source HTML import dependency. Preserves
// body point size, bold spans, hard breaks and paragraph spacing. CSS, tables,
// links, attachments, italic faces and general HTML parsing remain incomplete.
inline NXKit::NSAttributedString
htmlToAttributedString(const std::string &html, NXKit::NXFloat size = 17) {
  using namespace NXKit;
  std::string text;
  std::vector<NSAttributedString::Run> runs;
  int bold = 0;
  auto append = [&](std::string value, bool paragraph = false) {
    if (value.empty())
      return;
    UITextAttributes style;
    style.fontSize = size;
    style.foregroundColor = UIColor::label;
    if (bold)
      style.fontWeight = 700;
    if (paragraph)
      style.paragraphSpacing = size;
    runs.push_back({text.size(), value.size(), style});
    text += value;
  };
  size_t cursor = 0;
  while (cursor < html.size()) {
    const auto open = html.find('<', cursor);
    const auto end = open == std::string::npos ? html.size() : open;
    append(plainText(html.substr(cursor, end - cursor)));
    if (open == std::string::npos)
      break;
    auto close = html.find('>', open);
    if (close == std::string::npos)
      break;
    auto tag = html.substr(open + 1, close - open - 1);
    for (auto &c : tag)
      c = char(std::tolower(static_cast<unsigned char>(c)));
    const auto space = tag.find_first_of(" /\t");
    const auto name = tag.starts_with('/')
                          ? tag.substr(1, tag.find_first_of(" >", 1) - 1)
                          : tag.substr(0, space);
    if (tag == "b" || tag == "strong")
      ++bold;
    else if (tag == "/b" || tag == "/strong")
      bold = std::max(0, bold - 1);
    else if (name == "br")
      append("\n");
    else if (tag == "/p" || tag == "/div" || tag == "/li") {
      if (!text.empty() && text.back() != '\n')
        append("\n", true);
    }
    cursor = close + 1;
  }
  size_t first = 0, last = text.size();
  while (first < last && std::isspace(static_cast<unsigned char>(text[first])))
    ++first;
  while (last > first &&
         std::isspace(static_cast<unsigned char>(text[last - 1])))
    --last;
  NSAttributedString result(text.substr(first, last - first));
  for (const auto &run : runs) {
    const auto start = std::max(first, run.location),
               end = std::min(last, run.location + run.length);
    if (start < end)
      result.addAttributes(run.attributes, start - first, end - start);
  }
  return result;
}
} // namespace ReManga
