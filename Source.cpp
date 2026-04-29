#include <iostream>
#include <string>
#include <exception>
#include <stdexcept>


class bad_length : public std::exception {
public:
    const char* what() const noexcept override {
        return "You entered a word of forbidden length! Goodbye";
    }
};

int check_length(const std::string& str, int forbidden_length) {
    int length = static_cast<int>(str.length());

    if (length == forbidden_length) {
        throw bad_length();

    }
    return length;
}

int main() {
    int forbidden;
    std::cout << "Enter the forbidden length: ";

    if (!(std::cin >> forbidden)) {
        std::cerr << "Invalid input for length." << std::endl;
        return 1;
    }

    while (true) {
        std::string word;
        std::cout << "Enter a word: ";
        std::cin >> word;

        try {
            int len = check_length(word, forbidden);
            std::cout << "The length of the word \"" << word << "\" is " << len << std::endl;
        }
        catch (const std::exception& e) {
            std::cout << e.what() << std::endl;
            break;
        }
    }

    return 0;
}
