// Checks whether a credit card number is valid, using the Luhn algorithm.
// Ported from a Python script by PythonCircle.Com:
// https://www.pythoncircle.com/post/485/python-script-8-validating-credit-card-number-luhns-algorithm/

#include <iostream>
#include <stdexcept>
#include <string>

namespace {

const char* const USAGE = R"(usage:
    credit_card_validator credit_card_number

example:
    credit_card_validator 34678253793
)";

int sumDigits(int number) {
    return number % 10 + number / 10;
}

int toDigit(char character, const std::string& cardNumber) {
    if (character < '0' || character > '9') {
        throw std::invalid_argument("Not a credit card number: '" + cardNumber + "'");
    }
    return character - '0';
}

// Starting from the rightmost digit, double every second digit, and if that gives a number
// over 9, add its two digits together. The number is valid if the sum of all the digits is a
// multiple of 10.
bool isValid(const std::string& cardNumber) {
    int sum = 0;
    for (std::size_t position = 0; position < cardNumber.size(); position++) {
        int digit = toDigit(cardNumber[cardNumber.size() - 1 - position], cardNumber);
        if (position % 2 == 1) {
            digit = sumDigits(digit * 2);
        }
        sum += digit;
    }
    return sum % 10 == 0;
}

}  // namespace

int main(int argc, char* argv[]) {
    if (argc < 2) {
        std::cout << USAGE;
        return 1;
    }
    std::cout << std::boolalpha << isValid(argv[1]) << '\n';
}
