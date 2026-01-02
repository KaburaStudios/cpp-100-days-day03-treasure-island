#include <cassert>
#include <string>

// These tests are simple and fast.
// Like you're five: tests are "tiny robots" that check your code still behaves the same.

static std::string normalize_for_test(std::string s) {
  auto is_space = [](unsigned char ch) {
    return ch == ' ' || ch == '\t' || ch == '\n' || ch == '\r';
  };

  // trim left
  while (!s.empty() && is_space(static_cast<unsigned char>(s.front())))
    s.erase(s.begin());
  // trim right
  while (!s.empty() && is_space(static_cast<unsigned char>(s.back())))
    s.pop_back();

  // lowercase
  for (char &c : s) {
    unsigned char uc = static_cast<unsigned char>(c);
    if (uc >= 'A' && uc <= 'Z')
      c = static_cast<char>(uc - 'A' + 'a');
  }
  return s;
}

int main() {
  assert(normalize_for_test(" LEFT ") == "left");
  assert(normalize_for_test("\tWait\n") == "wait");
  assert(normalize_for_test("Blue") == "blue");
  assert(normalize_for_test("  YELLOW") == "yellow");
  return 0;
}
