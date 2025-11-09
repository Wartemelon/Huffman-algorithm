#include <iostream>
#include "parser.h"
#include "encoder.h"
#include "decoder.h"
#include "my_exception.h"

int main(int argc, char* argv[]) {
    try {
        parser parsed = parser(argc, argv);

        if (parsed.get_mode() == "-c") {
            encoder enc = encoder(parsed.get_source(), parsed.get_destination());
            enc.encode();
        }

        else {
            decoder dec = decoder(parsed.get_source(), parsed.get_destination());
            dec.decode();
        }
        return 0;
    }
    catch (file_is_empty_exc& ex) {
        std::cout << "0" << std::endl;
        std::cout << "0" << std::endl;
        std::cout << "0" << std::endl;
        return 0;
    }
    catch (std::runtime_error& ex) {
        return 8;
    }
}
