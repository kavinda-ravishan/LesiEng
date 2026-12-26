#include <format>
#include <numbers>
#include <GLFW/glfw3.h>
#include <LesiEng/ImGUI/Core/imgui.h>
#include <LesiEng/Core/logger.hpp>
#include <LesiEng/Utils/color.hpp>
#include <LesiEng/Utils/game_timer.hpp>
#include <LesiEng/Window/window.hpp>
#include <LesiEng/Graphics/graphics.hpp>
#include <LesiEng/ImGUI/Imgui_layer.hpp>
#include <LesiEng/Graphics/Models/box.hpp>
#include <LesiEng/App/app.hpp>

constexpr double pi = std::numbers::pi;
constexpr float pi_f = std::numbers::pi_v<float>;
constexpr long double pi_ld = std::numbers::pi_v<long double>;
template<typename T>
constexpr T ToRadians(T degrees) noexcept {
    return degrees * std::numbers::pi_v<T> / T{180};
}

static void UpdateViewWindow(float& theta, float& phi, float& radius) {
	ImGui::Begin("Update View");

    ImGui::SliderAngle("Theta", &theta, 0.0f, 360.0f);
    ImGui::SliderAngle("Phi", &phi, 1.0f, 179.0f);
    ImGui::SliderFloat("Radius", &radius, 1.0f, 20.0f, "%.2f");

    ImGui::Separator();

    if (ImGui::Button("Reset Camera")) {
        theta = 1.5f * DirectX::XM_PI;
        phi = DirectX::XM_PIDIV4;
        radius = 5.0f;
    }

    ImGui::End();
}

App::App(const int width, const int height, const char* name) {
    Logger::Log("App initializing");

    _window = std::make_shared<Window>(width, height, name);
    _graphics = std::make_shared<Graphics>(width, height, _window);
    _imgui_layer = std::make_unique<ImGUILayer>(_window, _graphics);
    _timer = std::make_unique<GameTimer>();
}

App::~App() {
    Logger::Log("App destroyed");
}

void App::Go() {
    _timer->Reset();

    ColorRGBA background_color{};

    _graphics->ResetCommandLists();
    Init();
    _graphics->ExecuteCommandLists();
    _graphics->WaitForGpu();

    // Loop until the user closes the window
    while (!_window->WindowShouldClose()) {
        _timer->Tick();

        ProcessEvents();
        ProcessInput();

        if(!_paused) {
            {
                const float t = _timer->TotalTime();
                background_color.R() = 0.5f + 0.5f * sinf(t * 1.0f);
                background_color.G() = 0.5f + 0.5f * sinf(t * 1.0f + ToRadians(120.0f));
                background_color.B() = 0.5f + 0.5f * sinf(t * 1.0f + ToRadians(240.0f));
            }
            {
                _graphics->BeginFrame(background_color);
                _imgui_layer->BeginImGuiFrame();
                ImGUILayer::ShowPerformanceWindow();
                UpdateViewWindow(_theta, _phi, _radius);
                Draw();
                _imgui_layer->RenderImGui();
                _graphics->EndFrame();
            }
        } else {
            Sleep(100);
        }

        _window->Reset();
    }
}

void App::Init() {
    _theta = 1.5f * DirectX::XM_PI;
    _phi = DirectX::XM_PIDIV4;
    _radius = 5.0f;

    _box = std::make_unique<Box>(*_graphics);
}

void App::Draw() {
    _box->Update(_window->GetAspectRatio(), _theta, _phi, _radius);
    _box->Bind(*_graphics);
    _box->Draw(*_graphics);
}

void App::ProcessEvents() {
    // Poll for and process events
    _window->PollEvents();

    if(_window->IsResized()) {
        const auto& window_size_state = _window->GetWindowSizeState();
        _graphics->OnResize(window_size_state.width, window_size_state.height);
    }

    if(_window->IsFocusChanged()) {
        if(!_paused && !_window->IsFocused()) {
            _paused = true;
            _paused_by_window_focus = true;
            _timer->Stop();
        } else if(_paused_by_window_focus && _window->IsFocused()) {
            _paused = false;
            _paused_by_window_focus = false;
            _timer->Start();
        }
    }
}

void App::ProcessInput() {
    Keyboard& keyboard = _window->GetKeyboard();
    Mouse& mouse = _window->GetMouse();

    constexpr unsigned int pause_key{GLFW_KEY_SPACE};
    if(keyboard.KeyIsPressedNR(pause_key)) {
        _paused = !_paused;

        if(_paused) {
            _timer->Stop();
        } else {
            _timer->Start();
        }

        Logger::Log(std::format("Paused: {}", _paused));
    }

    constexpr unsigned int msaa_4x_state_change_key{GLFW_KEY_F2};
    if(keyboard.KeyIsPressedNR(msaa_4x_state_change_key)) {
        _graphics->Set4xMsaaState(!_graphics->Get4xMsaaState());
    }
}
