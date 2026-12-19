#define ENABLE_LESI_ENGINE_RUN 0

#if ENABLE_LESI_ENGINE_RUN == 1
#include <exception>
#include <LesiEng/Core/logger.hpp>
#include <LesiEng/App/app.hpp>

int main(void) {
    Logger::SetLevel(Logger::Level::Info);

    try {
        App app{1280, 720, "Lesi-Engine"};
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
#else
#include <Learn/learn.hpp>
int main() {
    Learn();
    return 0;
}
#endif // ENABLE_LESI_ENGINE_RUN 1
