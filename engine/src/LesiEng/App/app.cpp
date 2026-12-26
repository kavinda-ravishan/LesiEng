#include <format>
#include <numbers>
#include <algorithm>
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

template<typename T>
constexpr T WrapAngle(T angle) noexcept {
    angle = std::fmod(angle + (T)pi, (T)2.0 * (T)pi);
    angle = (angle < 0) ? angle + (T)2.0 * (T)pi : angle;
    return angle - (T)pi;
}

static void UpdateViewWindow(float& theta, float& phi, float& radius) {
	ImGui::Begin("Update View");

    ImGui::SliderAngle("Theta", &theta, -180.0f, 180.0f);
    ImGui::SliderAngle("Phi", &phi, 1.0f, 179.0f);
    ImGui::SliderFloat("Radius", &radius, 3.0f, 15.0f, "%.2f");

    ImGui::Separator();

    if (ImGui::Button("Reset Camera")) {
        theta = pi_f/2.0f;
        phi = pi_f/4.0f;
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
    _theta = pi_f/2.0f;
    _phi = pi_f/4.0f;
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
    // ==================== Mouse ====================
    {
        Mouse& mouse = _window->GetMouse();

        if(mouse.IsLBPressed()) {
            // Make each pixel correspond to a quarter of a degree.
            const float dx = ToRadians(0.25f * mouse.GetDX());
            const float dy = ToRadians(0.25f * mouse.GetDY());
    
            // Update angles based on input to orbit camera around box.
            _theta = WrapAngle(_theta + dx);
            _phi = std::clamp(_phi + dy, ToRadians(1.0f), pi_f - ToRadians(1.0f));
        }

        if(mouse.IsRBPressed()) {
            // Make each pixel correspond to 0.005 unit in the scene.
            float dx = 0.005f * mouse.GetDX();
            float dy = 0.005f * mouse.GetDY();

            _radius = std::clamp(_radius + (dx - dy), 3.0f, 15.0f);
        }
    }

    // ==================== Keyboard ====================
    {
        Keyboard& keyboard = _window->GetKeyboard();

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
}
