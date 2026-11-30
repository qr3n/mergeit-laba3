#include "Console.h"

#include <istream>
#include <ostream>

void Console::run(ShopFacade& shop, std::istream& input, std::ostream& output) const {
    output << "Shop and warehouse. Enter help for available commands.\n";
    std::string line;
    while (std::getline(input, line)) {
        try {
            const auto command = parser_.parse(line);
            if (command && command->execute(shop, output) == Command::Result::Exit) {
                return;
            }
        } catch (const std::exception& error) {
            output << "Error: " << error.what() << '\n';
        }
    }
}
