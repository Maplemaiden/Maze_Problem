#pragma once

#include <optional>
#include <random>
#include <string>

namespace mizhen {

class Code {
public:
    Code() = default;
    Code(char letter, int digit);

    char letter() const { return letter_; }
    int digit() const { return digit_; }

    static std::optional<Code> fromString(const std::string& s);
    std::string toString() const;

    static Code random(std::mt19937& rng);
    static bool canMerge(const Code& a, const Code& b);
    static Code merge(const Code& a, const Code& b);

    static int letterValue(char letter);
    static char valueToLetter(int mod5Remainder);

    bool operator==(const Code& other) const;
    bool operator!=(const Code& other) const;

private:
    char letter_ = 'A';
    int digit_ = 0;

    static bool isValidLetter(char c);
    static bool isValidDigit(int d);
};

}  // namespace mizhen
