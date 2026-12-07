#include <exception>
#include <LesiEng/Core/Logger.hpp>
#include <LesiEng/Window/Window.hpp>

int main(void) {
    Logger::SetLevel(Logger::Level::Info);

    try {
        Window window{640, 480, "Lesi-Engine"};
    } catch (const std::exception& e) {
        Logger::Log(e.what(), Logger::Level::Error);
		return EXIT_FAILURE;
	} catch (...) {
        Logger::Log("Unknown exception occurred", Logger::Level::Error);
		return EXIT_FAILURE;
	}

    return EXIT_SUCCESS;
}