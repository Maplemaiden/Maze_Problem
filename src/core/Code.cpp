#include "core/Code.h"

#include <sstream>
#include <stdexcept>

namespace mizhen {

Code::Code(char letter, int digit) {
    if (!isValidLetter(letter) || !isValidDigit(digit)) {
        throw std::invalid_argument("invalid code: " + std::string(1, letter) + std::to_string(digit));
    }
    letter_ = letter;
    digit_ = digit;
}

bool Code::isValidLetter(char c) {
    return c >= 'A' && c <= 'E';
}

bool Code::isValidDigit(int d) {
    return d >= 0 && d <= 9;
}

std::optional<Code> Code::fromString(const std::string& s) {
    if (s.size() != 2) return std::nullopt;
    char letter = s[0];
    if (!isValidLetter(letter)) return std::nullopt;
    if (s[1] < '0' || s[1] > '9') return std::nullopt;
    return Code(letter, s[1] - '0');
}

std::string Code::toString() const {
    return std::string(1, letter_) + std::to_string(digit_);
}

Code Code::random(std::mt19937& rng) {
    std::uniform_int_distribution<int> letterDist(0, 4);
    std::uniform_int_distribution<int> digitDist(0, 9);
    char letter = static_cast<char>('A' + letterDist(rng));
    return Code(letter, digitDist(rng));
}

bool Code::canMerge(const Code& a, const Code& b) {
    const bool sameLetter = a.letter_ == b.letter_;
    const bool sameDigit = a.digit_ == b.digit_;
  // 字母数字均不同 → 不可合并
    return sameLetter || sameDigit;
}

Code Code::merge(const Code& a, const Code& b) {
    if (!canMerge(a, b)) {
        throw std::invalid_argument("codes cannot merge: " + a.toString() + " + " + b.toString());
    }

    if (a.letter_ == b.letter_ && a.digit_ == b.digit_) {
        return a;
    }

    if (a.letter_ == b.letter_) {
        return Code(a.letter_, (a.digit_ + b.digit_) % 10);
    }

    const int letterSum = letterValue(a.letter_) + letterValue(b.letter_);
    return Code(valueToLetter(letterSum % 5), a.digit_);
}

int Code::letterValue(char letter) {
    if (!isValidLetter(letter)) {
        throw std::invalid_argument("invalid letter");
    }
    return letter - 'A' + 1;
}

char Code::valueToLetter(int mod5Remainder) {
    int r = mod5Remainder % 5;
    if (r < 0) r += 5;
    static const char kMap[] = {'E', 'A', 'B', 'C', 'D'};
    return kMap[r];
}

bool Code::operator==(const Code& other) const {
    return letter_ == other.letter_ && digit_ == other.digit_;
}

bool Code::operator!=(const Code& other) const {
    return !(*this == other);
}

}  // namespace mizhen
