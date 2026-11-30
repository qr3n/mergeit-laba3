#include "Console.h"
#include "ShopFacade.h"

#include <iostream>

int main() {
    ShopFacade shop;
    const Console console;
    console.run(shop, std::cin, std::cout);
}
