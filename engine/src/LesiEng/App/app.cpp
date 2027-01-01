#include <format>
#include <algorithm>
#include <GLFW/glfw3.h>
#include <LesiEng/ImGUI/Core/imgui.h>
#include <LesiEng/Core/logger.hpp>
#include <LesiEng/Math/math.hpp>
#include <LesiEng/Utils/game_timer.hpp>
#include <LesiEng/Window/window.hpp>
#include <LesiEng/Graphics/graphics.hpp>
#include <LesiEng/ImGUI/Imgui_layer.hpp>
#include <LesiEng/App/scene.hpp>
#include <LesiEng/App/app.hpp>

#define NUM_FRAMES_IN_FLIGHT 3

static void UpdateViewWindow(float& theta, float& phi, float& radius) {
	ImGui::Begin("Update View");

    ImGui::SliderAngle("Theta", &theta, -180.0f, 180.0f);
    ImGui::SliderAngle("Phi", &phi, 0.1f, 179.9f);
    ImGui::SliderFloat("Radius", &radius, 3.0f, 150.0f, "%.2f");

    ImGui::Separator();

    if (ImGui::Button("Reset Camera")) {
        theta = 1.5f * lesi_math::pi_f;
        phi = 0.2f * lesi_math::pi_f;
        radius = 15.0f;
    }

    ImGui::End();
}

App::App(const int width, const int height, const char* name) {
    Logger::Log("App initializing");

    _window = std::make_shared<Window>(width, height, name);
    _graphics = std::make_shared<Graphics>(width, height, _window, NUM_FRAMES_IN_FLIGHT);
    _imgui_layer = std::make_unique<ImGUILayer>(_window, _graphics, NUM_FRAMES_IN_FLIGHT);
    _timer = std::make_unique<lesi_utils::GameTimer>();
}

App::~App() {
    // Ensure all GPU commands have finished executing before destroying scene resources,
    // preventing the command allocator from referencing resources that have been released.
    _graphics->WaitForGpu();

    Logger::Log("App destroyed");
}

void App::Go() {
    _timer->Reset();

    _graphics->ResetCommandList();
    InitScene();
    _graphics->ExecuteCommandList();
    _graphics->WaitForGpu();

    // Loop until the user closes the window
    while (!_window->WindowShouldClose()) {
        _timer->Tick();

        ProcessEvents();
        ProcessInput();

        if(!_paused) {
            _graphics->BeginFrame();
            
            DrawScene();
                
            if(_imgui_show) {
                _imgui_layer->BeginImGuiFrame();
                
                ImGUILayer::ShowPerformanceWindow();
                UpdateViewWindow(_theta, _phi, _radius);
                
                _imgui_layer->RenderImGui();
            }
            
            _graphics->EndFrame();
        } else {
            Sleep(100);
        }

        _window->Reset();
    }
}

void App::InitScene() {
    _theta = 1.5f * lesi_math::pi_f;
    _phi = 0.2f * lesi_math::pi_f;
    _radius = 15.0f;

    _scene = std::make_unique<Scene>(*_graphics, NUM_FRAMES_IN_FLIGHT);
    _scene->OnResize(_window->GetAspectRatio());
}

void App::DrawScene() {
    if(_window_size_changed) {
        _scene->OnResize(_window->GetAspectRatio());
        _window_size_changed = false;
    }
    if(_pso_state_changed) {
        _scene->BuildPSO(*_graphics, _wireframe);
        _pso_state_changed = false;
    }

    _scene->Update(_theta, _phi, _radius);
    _scene->Bind(*_graphics);
    _scene->Draw(*_graphics);
}

void App::ProcessEvents() {
    // Poll for and process events
    _window->PollEvents();

    if(_window->IsResized()) {
        const auto& window_size_state = _window->GetWindowSizeState();
        _graphics->OnResize(window_size_state.width, window_size_state.height);
        _window_size_changed = true;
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

        if(!_paused) {
            if(mouse.IsLBPressed()) {
                // Make each pixel correspond to a quarter of a degree.
                const float dx = lesi_math::ToRadians(0.25f * mouse.GetDX());
                const float dy = lesi_math::ToRadians(0.25f * mouse.GetDY());
        
                // Update angles based on input to orbit camera around box.
                _theta = lesi_math::WrapAngle(_theta + dx);
                _phi = std::clamp(_phi + dy, lesi_math::ToRadians(0.1f), lesi_math::pi_f - lesi_math::ToRadians(0.1f));
            }

            if(mouse.IsRBPressed()) {
                // Make each pixel correspond to 0.005 unit in the scene.
                const float dx = 0.05f * mouse.GetDX();
                const float dy = 0.05f * mouse.GetDY();
                _radius = std::clamp(_radius + (dx - dy), 3.0f, 150.0f);
            }

            if(0 != mouse.GetScrollDY()) {
                const float dr =  0.05f * mouse.GetScrollDY();
                _radius = std::clamp(_radius + dr, 3.0f, 150.0f);
            }
        }
    }

    // ==================== Keyboard ====================
    {
        Keyboard& keyboard = _window->GetKeyboard();

        // PLAY AND PAUSE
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
    
        if(!_paused) {
            // CHANGE 4X MSAA
            if(keyboard.KeyIsPressedNR(GLFW_KEY_F2)) {
                _graphics->Set4xMsaaState(!_graphics->Get4xMsaaState());
                _pso_state_changed = true;
            }
    
            // SHOW AND HIDE IMGUI WINDOWS
            if(keyboard.KeyIsPressedNR(GLFW_KEY_TAB)) {
                _imgui_show = !_imgui_show;
            }

            // SHOW WIREFRAME
            if(keyboard.IsKeyStateChanged(GLFW_KEY_LEFT_CONTROL)) {
                _wireframe = !_wireframe;
                _pso_state_changed = true;
            }
        }

    }
}
