#include <exception>
#include <LesiEng/Core/logger.hpp>
#include <LesiEng/App/app.hpp>

int main(void) {
    Logger::SetLevel(Logger::Level::Info);

    try {
        App app{640, 480, "Lesi-Engine"};
        app.Go();
    } catch (const std::exception& e) {
        Logger::Log(e.what(), Logger::Level::Error);
		return EXIT_FAILURE;
	} catch (...) {
        Logger::Log("Unknown exception occurred", Logger::Level::Error);
		return EXIT_FAILURE;
	}

    return EXIT_SUCCESS;
}