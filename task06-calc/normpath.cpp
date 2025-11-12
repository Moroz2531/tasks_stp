#include <algorithm>
#include <stdexcept>
#include <string_view>
#include <vector>

static std::vector<std::string_view> split_path(std::string_view s) {
  std::vector<std::string_view> tokens;
  size_t pos = 0, end_pos;

  while ((pos = s.find('/', pos)) != std::string_view::npos) {
    end_pos = s.find('/', pos + 1);
    tokens.push_back(s.substr(pos + 1, end_pos - pos - 1));
    pos = end_pos;
  }
  return tokens;
}

std::string normpath(std::string_view path) {
  if (path.empty() || path[0] != '/')
    throw std::invalid_argument("invalid argument, not an absolute path");

  if (path.find(' ') != std::string_view::npos)
    throw std::domain_error("domain_error, spaces are not allowed");

  std::vector<std::string_view> tokens = split_path(path);

  auto it = std::remove_if(tokens.begin(), tokens.end(), [](const auto& s) {
    return (s.empty() || s == ".");
  });
  tokens.erase(it, tokens.end());

  std::vector<std::string_view> norm_tokens;
  norm_tokens.reserve(tokens.size());

  for (const auto& it : tokens) {
    if (it == "..") {
      if (norm_tokens.empty())
        throw std::runtime_error("runtime_error, cannot normalize path");
      norm_tokens.pop_back();
    } else
      norm_tokens.push_back(it);
  }
  std::string norm_path;

  for (const auto& it : norm_tokens)
    norm_path += "/" + std::string(it);
  return norm_path.empty() ? "/" : norm_path;
}
